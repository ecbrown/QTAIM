/*
 * QTAIM.c — Stack 1 Core: Contexts, Parallel Pool, Solid Harmonics (s..i),
 *           Analytic Density/Kinetic Jets, Critical Points,
 *           4D Spacetime Sylvester Inertia, Punctured-Maxwell Fields, & Basins
 *
 * Consults CONVENTIONS.md (qtaim.conventions.v1) and implements include/QTAIM.h.
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

/* -------------------------------------------------------------------------
 * 1. Version, Conventions Metadata, & Reentrant Parallel Executor Pool
 * ------------------------------------------------------------------------- */

int32_t qtaim_version_major(void) { return QTAIM_VERSION_MAJOR; }
int32_t qtaim_version_minor(void) { return QTAIM_VERSION_MINOR; }
int32_t qtaim_version_patch(void) { return QTAIM_VERSION_PATCH; }

int32_t qtaim_has_openmp(void)
{
#ifdef _OPENMP
    return 1;
#else
    return 0;
#endif
}

int32_t qtaim_shell_ncomp(int32_t l, int32_t cart)
{
    if (l < 0 || l > QTAIM_MAX_ANGULAR_MOMENTUM) {
        return -1;
    }
    if (cart == 0) {
        return 2 * l + 1;
    }
    if (cart == 1) {
        return ((l + 1) * (l + 2)) / 2;
    }
    return -1;
}

/* The processor count the system reports, for a context that asks for n_threads <= 0; 4 where none is reported. */
static int32_t qtaim_available_processors(void)
{
#ifdef _OPENMP
    int n_omp = omp_get_num_procs();
    if (n_omp > 0) {
        return (int32_t)n_omp;
    }
#endif
#if defined(_WIN32)
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    if (info.dwNumberOfProcessors > 0) {
        return (int32_t)info.dwNumberOfProcessors;
    }
#elif defined(_SC_NPROCESSORS_ONLN)
    long n_sys = sysconf(_SC_NPROCESSORS_ONLN);
    if (n_sys > 0) {
        return (int32_t)(n_sys > INT32_MAX ? INT32_MAX : n_sys);
    }
#endif
    return 4;
}

/* The workers of the OS-thread backend (below): started with a context and stopped with it */
struct qtaim_pool;
static struct qtaim_pool *qtaim_pool_create(int32_t n_workers);
static void qtaim_pool_destroy(struct qtaim_pool *pool);

qtaim_ctx *qtaim_ctx_create(int32_t backend, int32_t n_threads)
{
    if (backend < QTAIM_EXEC_SERIAL || backend > QTAIM_EXEC_CUSTOM) {
        return NULL;
    }
    qtaim_ctx *ctx = (qtaim_ctx *)calloc(1, sizeof(qtaim_ctx));
    if (!ctx) {
        return NULL;
    }
    int32_t nt = (n_threads <= 0) ? qtaim_available_processors() : n_threads;
#ifndef _OPENMP
    if (backend == QTAIM_EXEC_OPENMP) {
        backend = QTAIM_EXEC_OSTHREAD;
    }
#endif
    if (nt == 1 && backend != QTAIM_EXEC_CUSTOM) {
        backend = QTAIM_EXEC_SERIAL;
    }
    ctx->backend = backend;
    ctx->n_threads = nt;
    ctx->custom_exec = NULL;
    ctx->custom_pool = NULL;
    ctx->pool = (backend == QTAIM_EXEC_OSTHREAD && nt > 1) ? qtaim_pool_create(nt - 1) : NULL;
    qtaim_ctx_set_scratch_allocator(ctx, NULL);
    return ctx;
}

QTAIM_INTERNAL void qtaim_ctx_set_scratch_allocator(qtaim_ctx *ctx, void *(*alloc)(size_t))
{
    if (ctx) ctx->scratch_alloc = alloc;
}

int32_t qtaim_ctx_set_custom_executor(qtaim_ctx *ctx, qtaim_executor_fn exec_fn, void *user_pool)
{
    if (!ctx || !exec_fn) {
        return QTAIM_ERR_ARG;
    }
    ctx->backend = QTAIM_EXEC_CUSTOM;
    ctx->custom_exec = exec_fn;
    ctx->custom_pool = user_pool;
    return QTAIM_OK;
}

int32_t qtaim_ctx_set_basin_kinetic(qtaim_ctx *ctx, qtaim_kinetic_eval_fn eval, void *user, qtaim_int n_scratch)
{
    if (!ctx || n_scratch < 0) return QTAIM_ERR_ARG;
    ctx->kinetic_eval = eval;
    ctx->kinetic_user = eval ? user : NULL;
    ctx->kinetic_n_scratch = eval ? n_scratch : 0;
    return QTAIM_OK;
}

int32_t qtaim_ctx_set_basin_guide(qtaim_ctx *ctx, const qtaim_density_source *guide)
{
    if (!ctx) return QTAIM_ERR_ARG;
    if (!guide) {
        memset(&ctx->guide, 0, sizeof(ctx->guide));
        ctx->has_guide = 0;
        return QTAIM_OK;
    }
    if (!guide->eval || guide->n_scratch < 0) return QTAIM_ERR_ARG;
    ctx->guide = *guide;
    ctx->has_guide = 1;
    return QTAIM_OK;
}

int32_t qtaim_ctx_backend(const qtaim_ctx *ctx)
{
    return ctx ? ctx->backend : QTAIM_ERR_ARG;
}

int32_t qtaim_ctx_num_threads(const qtaim_ctx *ctx)
{
    return ctx ? ctx->n_threads : QTAIM_ERR_ARG;
}

void qtaim_ctx_destroy(qtaim_ctx *ctx)
{
    if (ctx) qtaim_pool_destroy(ctx->pool);
    free(ctx);
}

/* The items of one parallel loop, claimed in order from a counter under a lock, in guided chunks: about half an equal
 * share of what is left, never fewer than min_grain items. Early chunks are large, which keeps neighbouring items
 * together and claims few; the last are small, so threads finish together on uneven work and on fast and slow cores.
 * Which thread runs an item varies from run to run, but every worker writes its results per item, so they do not. */
typedef struct qtaim_osqueue {
    qtaim_int      next;
    qtaim_int      n_items;
    qtaim_int      min_grain;
    int32_t        nt;
    qtaim_range_fn fn;
    void          *arg;
#if defined(_WIN32)
    CRITICAL_SECTION lock;
#else
    pthread_mutex_t  lock;
#endif
} qtaim_osqueue;

typedef struct qtaim_ostask {
    qtaim_osqueue *q;
    int32_t        tid;
} qtaim_ostask;

/* The end of a guided chunk that starts at b: about half an equal share of the n_items - b left, at least min_grain. */
static qtaim_int qtaim_guided_end(qtaim_int b, qtaim_int n_items, int32_t nt, qtaim_int min_grain)
{
    qtaim_int left = n_items - b;
    qtaim_int c = left / (2 * (qtaim_int)nt);
    if (c < min_grain) c = min_grain;
    return (left > c) ? b + c : n_items;
}

/* The smallest chunk: one item, or more when the items are many and cheap. */
static qtaim_int qtaim_min_grain(qtaim_int n_items, int32_t nt)
{
    qtaim_int g = n_items / ((qtaim_int)nt * 64);
    return g > 0 ? g : 1;
}

static void qtaim_osqueue_run(qtaim_osqueue *q, int32_t tid)
{
    for (;;) {
#if defined(_WIN32)
        EnterCriticalSection(&q->lock);
#else
        pthread_mutex_lock(&q->lock);
#endif
        qtaim_int b = q->next, e = b;
        if (b < q->n_items) {
            e = qtaim_guided_end(b, q->n_items, q->nt, q->min_grain);
            q->next = e;
        }
#if defined(_WIN32)
        LeaveCriticalSection(&q->lock);
#else
        pthread_mutex_unlock(&q->lock);
#endif
        if (b >= q->n_items) return;
        q->fn(b, e, tid, q->arg);
    }
}

#if defined(_WIN32)
static unsigned __stdcall qtaim_win32_worker(void *p)
{
    qtaim_ostask *t = (qtaim_ostask *)p;
    qtaim_osqueue_run(t->q, t->tid);
    return 0;
}
#else
static void *qtaim_posix_worker(void *p)
{
    qtaim_ostask *t = (qtaim_ostask *)p;
    qtaim_osqueue_run(t->q, t->tid);
    return NULL;
}
#endif

/* The workers of the OS-thread backend. A context starts n_threads - 1 of them once and keeps them until it is
 * destroyed: a parallel loop wakes them, works on the queue itself as thread 0, and waits until all have finished it.
 * A loop asked for while the pool is busy runs on the calling thread when that thread is inside the pool's own loop
 * (a nested loop, which OpenMP also runs on one thread), and on threads of its own otherwise (another thread of the
 * host). */
typedef struct qtaim_pool_arg {
    struct qtaim_pool *pool;
    int32_t            tid;
} qtaim_pool_arg;

typedef struct qtaim_pool {
#if defined(_WIN32)
    CRITICAL_SECTION   lock;
    CONDITION_VARIABLE start, done;
    HANDLE            *threads;
    unsigned          *ids;
    DWORD              owner;
#else
    pthread_mutex_t    lock;
    pthread_cond_t     start, done;
    pthread_t         *threads;
    pthread_t          owner;
#endif
    qtaim_pool_arg    *args;
    int32_t            n_workers; /* started */
    int32_t            running;   /* workers still in the current loop */
    int32_t            busy;      /* a loop is in progress */
    int32_t            shutdown;
    unsigned long      loop;      /* the loops dispatched so far */
    qtaim_osqueue     *q;
} qtaim_pool;

static void qtaim_pool_lock(qtaim_pool *pool)
{
#if defined(_WIN32)
    EnterCriticalSection(&pool->lock);
#else
    pthread_mutex_lock(&pool->lock);
#endif
}

static void qtaim_pool_unlock(qtaim_pool *pool)
{
#if defined(_WIN32)
    LeaveCriticalSection(&pool->lock);
#else
    pthread_mutex_unlock(&pool->lock);
#endif
}

#if defined(_WIN32)
static unsigned __stdcall qtaim_pool_worker(void *p)
#else
static void *qtaim_pool_worker(void *p)
#endif
{
    qtaim_pool_arg *a = (qtaim_pool_arg *)p;
    qtaim_pool *pool = a->pool;
    unsigned long seen = 0;
    qtaim_pool_lock(pool);
    for (;;) {
        while (!pool->shutdown && pool->loop == seen) {
#if defined(_WIN32)
            SleepConditionVariableCS(&pool->start, &pool->lock, INFINITE);
#else
            pthread_cond_wait(&pool->start, &pool->lock);
#endif
        }
        if (pool->shutdown) break;
        seen = pool->loop;
        qtaim_osqueue *q = pool->q;
        qtaim_pool_unlock(pool);
        if (a->tid < q->nt) qtaim_osqueue_run(q, a->tid); /* the threads of a loop with fewer items than workers rest */
        qtaim_pool_lock(pool);
        if (--pool->running == 0) {
#if defined(_WIN32)
            WakeConditionVariable(&pool->done);
#else
            pthread_cond_signal(&pool->done);
#endif
        }
    }
    qtaim_pool_unlock(pool);
#if defined(_WIN32)
    return 0;
#else
    return NULL;
#endif
}

static void qtaim_pool_destroy(qtaim_pool *pool)
{
    if (!pool) return;
    qtaim_pool_lock(pool);
    pool->shutdown = 1;
#if defined(_WIN32)
    WakeAllConditionVariable(&pool->start);
#else
    pthread_cond_broadcast(&pool->start);
#endif
    qtaim_pool_unlock(pool);
    for (int32_t t = 0; t < pool->n_workers; ++t) {
#if defined(_WIN32)
        WaitForSingleObject(pool->threads[t], INFINITE);
        CloseHandle(pool->threads[t]);
#else
        pthread_join(pool->threads[t], NULL);
#endif
    }
#if defined(_WIN32)
    DeleteCriticalSection(&pool->lock);
    free(pool->ids);
#else
    pthread_cond_destroy(&pool->done);
    pthread_cond_destroy(&pool->start);
    pthread_mutex_destroy(&pool->lock);
#endif
    free(pool->threads);
    free(pool->args);
    free(pool);
}

/* NULL when no worker could be started: the context then starts its threads for every loop, as before 1.11.1 */
static qtaim_pool *qtaim_pool_create(int32_t n_workers)
{
    qtaim_pool *pool = (qtaim_pool *)calloc(1, sizeof(qtaim_pool));
    if (!pool) return NULL;
    pool->args = (qtaim_pool_arg *)calloc((size_t)n_workers, sizeof(qtaim_pool_arg));
#if defined(_WIN32)
    pool->threads = (HANDLE *)calloc((size_t)n_workers, sizeof(HANDLE));
    pool->ids = (unsigned *)calloc((size_t)n_workers, sizeof(unsigned));
    if (!pool->args || !pool->threads || !pool->ids) {
        free(pool->ids);
#else
    pool->threads = (pthread_t *)calloc((size_t)n_workers, sizeof(pthread_t));
    if (!pool->args || !pool->threads) {
#endif
        free(pool->threads);
        free(pool->args);
        free(pool);
        return NULL;
    }
#if defined(_WIN32)
    InitializeCriticalSection(&pool->lock);
    InitializeConditionVariable(&pool->start);
    InitializeConditionVariable(&pool->done);
#else
    if (pthread_mutex_init(&pool->lock, NULL) != 0) {
        free(pool->threads);
        free(pool->args);
        free(pool);
        return NULL;
    }
    pthread_cond_init(&pool->start, NULL);
    pthread_cond_init(&pool->done, NULL);
#endif
    for (int32_t t = 0; t < n_workers; ++t) {
        qtaim_pool_arg *a = &pool->args[pool->n_workers];
        a->pool = pool;
        a->tid = pool->n_workers + 1;
#if defined(_WIN32)
        uintptr_t h = _beginthreadex(NULL, 0, qtaim_pool_worker, a, 0, &pool->ids[pool->n_workers]);
        if (h == 0) break;
        pool->threads[pool->n_workers++] = (HANDLE)h;
#else
        if (pthread_create(&pool->threads[pool->n_workers], NULL, qtaim_pool_worker, a) != 0) break;
        ++pool->n_workers;
#endif
    }
    if (pool->n_workers == 0) {
        qtaim_pool_destroy(pool);
        return NULL;
    }
    return pool;
}

/* With the lock held and the pool busy: is the calling thread inside the pool's own loop? */
static int qtaim_pool_inside(const qtaim_pool *pool)
{
#if defined(_WIN32)
    const DWORD self = GetCurrentThreadId();
    if (self == pool->owner) return 1;
    for (int32_t t = 0; t < pool->n_workers; ++t) {
        if ((DWORD)pool->ids[t] == self) return 1;
    }
#else
    const pthread_t self = pthread_self();
    if (pthread_equal(self, pool->owner)) return 1;
    for (int32_t t = 0; t < pool->n_workers; ++t) {
        if (pthread_equal(pool->threads[t], self)) return 1;
    }
#endif
    return 0;
}

/* Runs one loop on the pool: 0 when done, 1 when the loop is nested (the caller runs it alone), 2 when the pool serves
 * another thread (the caller starts threads of its own) */
static int qtaim_pool_run(qtaim_pool *pool, qtaim_osqueue *q)
{
    qtaim_pool_lock(pool);
    if (pool->busy) {
        const int inside = qtaim_pool_inside(pool);
        qtaim_pool_unlock(pool);
        return inside ? 1 : 2;
    }
    pool->busy = 1;
#if defined(_WIN32)
    pool->owner = GetCurrentThreadId();
#else
    pool->owner = pthread_self();
#endif
    pool->q = q;
    pool->running = pool->n_workers;
    ++pool->loop;
#if defined(_WIN32)
    WakeAllConditionVariable(&pool->start);
#else
    pthread_cond_broadcast(&pool->start);
#endif
    qtaim_pool_unlock(pool);
    qtaim_osqueue_run(q, 0);
    qtaim_pool_lock(pool);
    while (pool->running > 0) {
#if defined(_WIN32)
        SleepConditionVariableCS(&pool->done, &pool->lock, INFINITE);
#else
        pthread_cond_wait(&pool->done, &pool->lock);
#endif
    }
    pool->busy = 0;
    pool->q = NULL;
    qtaim_pool_unlock(pool);
    return 0;
}

QTAIM_INTERNAL void qtaim_parallel_for(const qtaim_ctx *ctx, qtaim_int n_items, qtaim_range_fn fn, void *arg)
{
    if (n_items <= 0) {
        return;
    }
    int32_t backend = ctx ? ctx->backend : QTAIM_EXEC_SERIAL;
    int32_t nt = ctx ? ctx->n_threads : 1;
    if (nt <= 1 || n_items == 1) {
        fn(0, n_items, 0, arg);
        return;
    }
    if (nt > n_items) {
        nt = (int32_t)n_items;
    }

    if (backend == QTAIM_EXEC_CUSTOM && ctx && ctx->custom_exec) {
        ctx->custom_exec(n_items, nt, fn, arg, ctx->custom_pool);
        return;
    }

#ifdef _OPENMP
    if (backend == QTAIM_EXEC_OPENMP) {
        /* the guided claims of the OS-thread queue, under a named critical section (OpenMP 2.0, so MSVC builds it) */
        qtaim_int next = 0, min_grain = qtaim_min_grain(n_items, nt);
#pragma omp parallel num_threads(nt)
        {
            int32_t tid = (int32_t)omp_get_thread_num();
            for (;;) {
                qtaim_int b, e;
#pragma omp critical(qtaim_chunk_queue)
                {
                    b = next;
                    e = (b < n_items) ? qtaim_guided_end(b, n_items, nt, min_grain) : b;
                    next = e;
                }
                if (b >= n_items) break;
                fn(b, e, tid, arg);
            }
        }
        return;
    }
#endif

    if (backend == QTAIM_EXEC_OSTHREAD) {
        qtaim_osqueue q;
        q.next = 0;
        q.n_items = n_items;
        q.min_grain = qtaim_min_grain(n_items, nt);
        q.nt = nt;
        q.fn = fn;
        q.arg = arg;
        if (ctx && ctx->pool) {
#if defined(_WIN32)
            InitializeCriticalSection(&q.lock);
            const int r = qtaim_pool_run(ctx->pool, &q);
            DeleteCriticalSection(&q.lock);
#else
            int r = 2;
            if (pthread_mutex_init(&q.lock, NULL) == 0) {
                r = qtaim_pool_run(ctx->pool, &q);
                pthread_mutex_destroy(&q.lock);
            }
#endif
            if (r == 0) return;
            if (r == 1) { /* nested in the pool's own loop: on this thread, as OpenMP runs a nested region */
                fn(0, n_items, 0, arg);
                return;
            }
        }
        qtaim_ostask *tasks = (qtaim_ostask *)calloc((size_t)nt, sizeof(qtaim_ostask));
        if (!tasks) {
            fn(0, n_items, 0, arg);
            return;
        }
        for (int32_t t = 0; t < nt; ++t) {
            tasks[t].q = &q;
            tasks[t].tid = t;
        }
#if defined(_WIN32)
        InitializeCriticalSection(&q.lock);
        HANDLE *handles = (HANDLE *)calloc((size_t)(nt - 1), sizeof(HANDLE));
        int32_t spawned = 0;
        if (handles) {
            for (int32_t t = 1; t < nt; ++t) {
                uintptr_t h = _beginthreadex(NULL, 0, qtaim_win32_worker, &tasks[t], 0, NULL);
                if (h != 0) handles[spawned++] = (HANDLE)h;
            }
        }
        qtaim_win32_worker(&tasks[0]); /* the calling thread works too, and finishes the queue if no thread started */
        /* one handle at a time: WaitForMultipleObjects takes at most 64 */
        for (int32_t j = 0; j < spawned; ++j) {
            WaitForSingleObject(handles[j], INFINITE);
            CloseHandle(handles[j]);
        }
        free(handles);
        DeleteCriticalSection(&q.lock);
#else
        if (pthread_mutex_init(&q.lock, NULL) != 0) {
            free(tasks);
            fn(0, n_items, 0, arg);
            return;
        }
        pthread_t *th = (pthread_t *)calloc((size_t)(nt - 1), sizeof(pthread_t));
        int32_t spawned = 0;
        if (th) {
            for (int32_t t = 1; t < nt; ++t) {
                if (pthread_create(&th[spawned], NULL, qtaim_posix_worker, &tasks[t]) == 0) ++spawned;
            }
        }
        qtaim_posix_worker(&tasks[0]); /* the calling thread works too, and finishes the queue if no thread started */
        for (int32_t j = 0; j < spawned; ++j) {
            pthread_join(th[j], NULL);
        }
        free(th);
        pthread_mutex_destroy(&q.lock);
#endif
        free(tasks);
        return;
    }

    fn(0, n_items, 0, arg);
}

/* -------------------------------------------------------------------------
 * 2. Boys Batch & McMurchie-Davidson Recurrences up to i-Shells (l <= 6)
 * ------------------------------------------------------------------------- */

int32_t qtaim_boys_batch(int32_t m_max, qtaim_int n_pts, const double *T_arr, double *F_out)
{
    if (m_max < 0 || m_max > 16 || n_pts < 0 || (!T_arr && n_pts > 0) || (!F_out && n_pts > 0)) {
        return QTAIM_ERR_ARG;
    }
    for (qtaim_int i = 0; i < n_pts; ++i) {
        qtaim_boys_vec(m_max, T_arr[i], F_out + i * (qtaim_int)(m_max + 1));
    }
    return QTAIM_OK;
}

QTAIM_INTERNAL void qtaim_hermite_seeded_R(
    int L_top, double X_PC, double Y_PC, double Z_PC, const double *seed_n, double *R0_out)
{
    if (L_top < 0 || L_top > QTAIM_MAX_LPAIR + 1 || !seed_n || !R0_out) return;
    double Rz[QTAIM_MAX_LPAIR + 2][QTAIM_MAX_LPAIR + 2];
    for (int n = 0; n <= L_top; ++n) {
        Rz[n][0] = seed_n[n];
    }
    for (int v = 0; v < L_top; ++v) {
        for (int n = 0; n <= L_top - v - 1; ++n) {
            Rz[n][v + 1] = Z_PC * Rz[n + 1][v] + ((v > 0) ? ((double)v * Rz[n + 1][v - 1]) : 0.0);
        }
    }

    double Ryz[QTAIM_MAX_LPAIR + 2][QTAIM_MAX_LPAIR + 2][QTAIM_MAX_LPAIR + 2];
    for (int v = 0; v <= L_top; ++v) {
        for (int n = 0; n <= L_top - v; ++n) {
            Ryz[n][0][v] = Rz[n][v];
        }
    }
    for (int u = 0; u < L_top; ++u) {
        for (int v = 0; v <= L_top - u - 1; ++v) {
            for (int n = 0; n <= L_top - u - v - 1; ++n) {
                Ryz[n][u + 1][v] = Y_PC * Ryz[n + 1][u][v]
                                   + ((u > 0) ? ((double)u * Ryz[n + 1][u - 1][v]) : 0.0);
            }
        }
    }

    double Rx[QTAIM_MAX_LPAIR + 2][QTAIM_MAX_LPAIR + 2];
    for (int u = 0; u <= L_top; ++u) {
        for (int v = 0; v <= L_top - u; ++v) {
            int rem_max = L_top - u - v;
            for (int n = 0; n <= rem_max; ++n) {
                Rx[n][0] = Ryz[n][u][v];
            }
            for (int t = 0; t < rem_max; ++t) {
                for (int n = 0; n <= rem_max - t - 1; ++n) {
                    Rx[n][t + 1] = X_PC * Rx[n + 1][t]
                                   + ((t > 0) ? ((double)t * Rx[n + 1][t - 1]) : 0.0);
                }
            }
            for (int t = 0; t <= rem_max; ++t) {
                R0_out[qtaim_tuv_idx(t, u, v)] = Rx[0][t];
            }
        }
    }
}

QTAIM_INTERNAL void qtaim_hermite_coulomb_R0(
    int L_top, double p, double X_PC, double Y_PC, double Z_PC, double *R0_out)
{
    double F[QTAIM_MAX_LPAIR + 3];
    double seed[QTAIM_MAX_LPAIR + 3];
    double R2 = X_PC * X_PC + Y_PC * Y_PC + Z_PC * Z_PC;
    qtaim_boys_vec(L_top, p * R2, F);
    double pref = QTAIM_TWO_PI / p;
    double m2p = 1.0;
    for (int n = 0; n <= L_top; ++n) {
        seed[n] = pref * m2p * F[n];
        m2p *= (-2.0 * p);
    }
    qtaim_hermite_seeded_R(L_top, X_PC, Y_PC, Z_PC, seed, R0_out);
}

QTAIM_INTERNAL void qtaim_md_1d_gen(
    int la, int lb, double p, double PA, double PB, double kab, double E[7][7][14])
{
    memset(E, 0, sizeof(double) * 7 * 7 * 14);
    if (la < 0 || lb < 0 || la > 6 || lb > 6) return; /* the table's extent; the constructors keep inside it */
    E[0][0][0] = kab;
    double inv_2p = 0.5 / p;
    for (int i = 0; i < la; ++i) {
        for (int t = 0; t <= i + 1; ++t) {
            double val = PA * E[i][0][t] + (double)(t + 1) * E[i][0][t + 1];
            if (t > 0) val += inv_2p * E[i][0][t - 1];
            E[i + 1][0][t] = val;
        }
    }
    for (int i = 0; i <= la; ++i) {
        for (int j = 0; j < lb; ++j) {
            for (int t = 0; t <= i + j + 1; ++t) {
                double val = PB * E[i][j][t] + (double)(t + 1) * E[i][j][t + 1];
                if (t > 0) val += inv_2p * E[i][j][t - 1];
                E[i][j + 1][t] = val;
            }
        }
    }
}

/* -------------------------------------------------------------------------
 * 3. General Solid-Harmonic / Cartesian Polynomial Builder (l = 0..6, s..i)
 * ------------------------------------------------------------------------- */

typedef struct qtaim_sh_poly {
    int32_t n_terms;
    double  c[28];
    int32_t lx[28];
    int32_t ly[28];
    int32_t lz[28];
} qtaim_sh_poly;

static double qtaim_fact_int(int n)
{
    double f = 1.0;
    for (int k = 2; k <= n; ++k) f *= (double)k;
    return f;
}

static double qtaim_binom_int(int n, int k)
{
    if (k < 0 || k > n) return 0.0;
    return qtaim_fact_int(n) / (qtaim_fact_int(k) * qtaim_fact_int(n - k));
}

/* Exact unit-self-overlap Maxwell-Hobson / Schlegel-Frisch real solid harmonics for l = 0..6 */
static int qtaim_build_shell_polys(int32_t l, int32_t cart, qtaim_sh_poly *out_polys)
{
    double df_l = qtaim_dfact_odd(2 * l - 1);
    if (cart == 1) {
        int idx = 0;
        for (int ix = l; ix >= 0; --ix) {
            for (int iy = l - ix; iy >= 0; --iy) {
                int iz = l - ix - iy;
                double denom = qtaim_dfact_odd(2 * ix - 1)
                             * qtaim_dfact_odd(2 * iy - 1)
                             * qtaim_dfact_odd(2 * iz - 1);
                out_polys[idx].n_terms = 1;
                out_polys[idx].c[0] = sqrt(df_l / denom);
                out_polys[idx].lx[0] = ix;
                out_polys[idx].ly[0] = iy;
                out_polys[idx].lz[0] = iz;
                ++idx;
            }
        }
        return idx;
    }

    if (l == 1) {
        /* Standard QC / PySCF p-shell order: (x, y, z) */
        out_polys[0] = (qtaim_sh_poly){1, {1.0}, {1}, {0}, {0}};
        out_polys[1] = (qtaim_sh_poly){1, {1.0}, {0}, {1}, {0}};
        out_polys[2] = (qtaim_sh_poly){1, {1.0}, {0}, {0}, {1}};
        return 3;
    }

    /* General m = -l .. +l real solid harmonics normalized analytically by Gaussian self-overlap */
    int n_out = 0;
    for (int m = -l; m <= l; ++m) {
        int ma = (m < 0) ? -m : m;
        qtaim_sh_poly poly;
        memset(&poly, 0, sizeof(poly));

        for (int k = 0; k <= (l - ma) / 2; ++k) {
            int z_pow0 = l - ma - 2 * k;
            double c_leg = (((k & 1) != 0) ? -1.0 : 1.0)
                         * qtaim_fact_int(2 * l - 2 * k)
                         / (pow(2.0, (double)l) * qtaim_fact_int(k)
                            * qtaim_fact_int(l - k) * qtaim_fact_int(z_pow0));
            /* Expand r^(2k) = (x^2 + y^2 + z^2)^k */
            for (int a = 0; a <= k; ++a) {
                for (int b = 0; b <= k - a; ++b) {
                    int c = k - a - b;
                    double c_r2 = qtaim_fact_int(k)
                                / (qtaim_fact_int(a) * qtaim_fact_int(b) * qtaim_fact_int(c));
                    /* Expand Re/Im of (x + i y)^ma */
                    for (int q = (m < 0 ? 1 : 0); q <= ma; q += 2) {
                        int half_q = (m < 0) ? ((q - 1) / 2) : (q / 2);
                        double sgn_q = ((half_q & 1) != 0) ? -1.0 : 1.0;
                        double coeff = c_leg * c_r2 * sgn_q * qtaim_binom_int(ma, q);
                        int ex = 2 * a + (ma - q);
                        int ey = 2 * b + q;
                        int ez = 2 * c + z_pow0;
                        int found = -1;
                        for (int it = 0; it < poly.n_terms; ++it) {
                            if (poly.lx[it] == ex && poly.ly[it] == ey && poly.lz[it] == ez) {
                                found = it;
                                break;
                            }
                        }
                        if (found >= 0) {
                            poly.c[found] += coeff;
                        } else if (poly.n_terms < 28) {
                            int id = poly.n_terms++;
                            poly.c[id] = coeff;
                            poly.lx[id] = ex;
                            poly.ly[id] = ey;
                            poly.lz[id] = ez;
                        }
                    }
                }
            }
        }

        /* Compact nonzero terms and normalize to unit primitive self-overlap */
        qtaim_sh_poly clean;
        memset(&clean, 0, sizeof(clean));
        for (int it = 0; it < poly.n_terms; ++it) {
            if (fabs(poly.c[it]) > 1e-15) {
                int id = clean.n_terms++;
                clean.c[id] = poly.c[it];
                clean.lx[id] = poly.lx[it];
                clean.ly[id] = poly.ly[it];
                clean.lz[id] = poly.lz[it];
            }
        }
        double norm2 = 0.0;
        for (int i = 0; i < clean.n_terms; ++i) {
            for (int j = 0; j < clean.n_terms; ++j) {
                int sx = clean.lx[i] + clean.lx[j];
                int sy = clean.ly[i] + clean.ly[j];
                int sz = clean.lz[i] + clean.lz[j];
                if (((sx & 1) == 0) && ((sy & 1) == 0) && ((sz & 1) == 0)) {
                    norm2 += clean.c[i] * clean.c[j]
                           * (qtaim_dfact_odd(sx - 1) * qtaim_dfact_odd(sy - 1) * qtaim_dfact_odd(sz - 1))
                           / df_l;
                }
            }
        }
        double inv_norm = (norm2 > 0.0) ? (1.0 / sqrt(norm2)) : 1.0;
        for (int i = 0; i < clean.n_terms; ++i) {
            clean.c[i] *= inv_norm;
        }
        out_polys[n_out++] = clean;
    }
    return n_out;
}

QTAIM_INTERNAL int32_t qtaim_wfn_rebuild_hermite(qtaim_wfn *wfn)
{
    free(wfn->hcenters);
    free(wfn->herm_coeffs);
    wfn->hcenters = NULL;
    wfn->herm_coeffs = NULL;
    wfn->n_hcenters = 0;

    int32_t n_tot_modes = 1 + wfn->n_xc_modes;
    int32_t nao = wfn->nao;
    /* the constructors and setters refuse density on functions above the bound; this keeps the tables in range */
    if (wfn->dm1_ao && qtaim_matrix_above_density_l(wfn, wfn->dm1_ao)) return QTAIM_ERR_UNSUPPORTED;
    for (int32_t im = 0; im < wfn->n_xc_modes; ++im) {
        if (qtaim_matrix_above_density_l(wfn, wfn->xc_ao_mats + (size_t)im * (size_t)nao * (size_t)nao)) {
            return QTAIM_ERR_UNSUPPORTED;
        }
    }
    int32_t cap = 64;
    qtaim_hermite_ctr *ctrs = (qtaim_hermite_ctr *)calloc((size_t)cap, sizeof(qtaim_hermite_ctr));
    if (!ctrs) return QTAIM_ERR_NOMEM;
    int32_t n_ctrs = 0;

    int32_t n_terms_all = wfn->ao_term_off[nao];
    for (int32_t ia = 0; ia < n_terms_all; ++ia) {
        const qtaim_prim_term *ta = &wfn->terms[ia];
        int la_tot = ta->exp_xyz[0] + ta->exp_xyz[1] + ta->exp_xyz[2];
        if (la_tot > QTAIM_MAX_ANGULAR_MOMENTUM) continue; /* carries no density: only the integral engine sees it */
        for (int32_t ib = ia; ib < n_terms_all; ++ib) {
            const qtaim_prim_term *tb = &wfn->terms[ib];
            if (tb->exp_xyz[0] + tb->exp_xyz[1] + tb->exp_xyz[2] > QTAIM_MAX_ANGULAR_MOMENTUM) continue;
            double p = ta->alpha + tb->alpha;
            double mu = (ta->alpha * tb->alpha) / p;
            double dx = ta->center[0] - tb->center[0];
            double dy = ta->center[1] - tb->center[1];
            double dz = ta->center[2] - tb->center[2];
            double kab = exp(-mu * (dx * dx + dy * dy + dz * dz));
            if (kab < 1e-16) continue;
            double Px = (ta->alpha * ta->center[0] + tb->alpha * tb->center[0]) / p;
            double Py = (ta->alpha * ta->center[1] + tb->alpha * tb->center[1]) / p;
            double Pz = (ta->alpha * ta->center[2] + tb->alpha * tb->center[2]) / p;
            int l_pair = la_tot + tb->exp_xyz[0] + tb->exp_xyz[1] + tb->exp_xyz[2];

            int32_t found = -1;
            for (int32_t ic = 0; ic < n_ctrs; ++ic) {
                if (fabs(ctrs[ic].p - p) <= 1e-10 * (1.0 + p) &&
                    fabs(ctrs[ic].P[0] - Px) <= 1e-11 &&
                    fabs(ctrs[ic].P[1] - Py) <= 1e-11 &&
                    fabs(ctrs[ic].P[2] - Pz) <= 1e-11) {
                    found = ic;
                    break;
                }
            }
            if (found >= 0) {
                if (l_pair > ctrs[found].L_max) ctrs[found].L_max = l_pair;
            } else {
                if (n_ctrs == cap) {
                    cap *= 2;
                    qtaim_hermite_ctr *nc = (qtaim_hermite_ctr *)realloc(ctrs, (size_t)cap * sizeof(qtaim_hermite_ctr));
                    if (!nc) { free(ctrs); return QTAIM_ERR_NOMEM; }
                    ctrs = nc;
                }
                ctrs[n_ctrs].P[0] = Px;
                ctrs[n_ctrs].P[1] = Py;
                ctrs[n_ctrs].P[2] = Pz;
                ctrs[n_ctrs].p = p;
                ctrs[n_ctrs].L_max = l_pair;
                ++n_ctrs;
            }
        }
    }

    qtaim_int total_tuv = 0;
    for (int32_t ic = 0; ic < n_ctrs; ++ic) {
        int Lc = ctrs[ic].L_max;
        ctrs[ic].n_tuv = ((Lc + 1) * (Lc + 2) * (Lc + 3)) / 6;
        ctrs[ic].coeff_off = total_tuv * (qtaim_int)n_tot_modes;
        total_tuv += ctrs[ic].n_tuv;
    }

    double *hcoeffs = (double *)calloc((size_t)(total_tuv * (qtaim_int)n_tot_modes + 1), sizeof(double));
    double *mvals = (double *)calloc((size_t)n_tot_modes, sizeof(double));
    if (!hcoeffs || !mvals) {
        free(ctrs); free(hcoeffs); free(mvals);
        return QTAIM_ERR_NOMEM;
    }

    double Ex[7][7][14], Ey[7][7][14], Ez[7][7][14];
    for (int32_t mu_ao = 0; mu_ao < nao; ++mu_ao) {
        for (int32_t nu_ao = mu_ao; nu_ao < nao; ++nu_ao) {
            double sym = (mu_ao == nu_ao) ? 1.0 : 2.0;
            mvals[0] = sym * 0.5 * (wfn->dm1_ao[mu_ao * nao + nu_ao] + wfn->dm1_ao[nu_ao * nao + mu_ao]);
            int any_nz = (fabs(mvals[0]) > 1e-16);
            for (int32_t im = 0; im < wfn->n_xc_modes; ++im) {
                const double *M = wfn->xc_ao_mats + (size_t)im * (size_t)(nao * nao);
                mvals[1 + im] = sym * 0.5 * (M[mu_ao * nao + nu_ao] + M[nu_ao * nao + mu_ao]);
                if (fabs(mvals[1 + im]) > 1e-16) any_nz = 1;
            }
            if (!any_nz) continue;

            for (int32_t ia = wfn->ao_term_off[mu_ao]; ia < wfn->ao_term_off[mu_ao + 1]; ++ia) {
                const qtaim_prim_term *ta = &wfn->terms[ia];
                for (int32_t ib = wfn->ao_term_off[nu_ao]; ib < wfn->ao_term_off[nu_ao + 1]; ++ib) {
                    const qtaim_prim_term *tb = &wfn->terms[ib];
                    double p = ta->alpha + tb->alpha;
                    double mu_red = (ta->alpha * tb->alpha) / p;
                    double dx = ta->center[0] - tb->center[0];
                    double dy = ta->center[1] - tb->center[1];
                    double dz = ta->center[2] - tb->center[2];
                    double kab = exp(-mu_red * (dx * dx + dy * dy + dz * dz));
                    if (kab < 1e-16) continue;
                    double Px = (ta->alpha * ta->center[0] + tb->alpha * tb->center[0]) / p;
                    double Py = (ta->alpha * ta->center[1] + tb->alpha * tb->center[1]) / p;
                    double Pz = (ta->alpha * ta->center[2] + tb->alpha * tb->center[2]) / p;

                    int32_t ic_match = -1;
                    for (int32_t ic = 0; ic < n_ctrs; ++ic) {
                        if (fabs(ctrs[ic].p - p) <= 1e-10 * (1.0 + p) &&
                            fabs(ctrs[ic].P[0] - Px) <= 1e-11 &&
                            fabs(ctrs[ic].P[1] - Py) <= 1e-11 &&
                            fabs(ctrs[ic].P[2] - Pz) <= 1e-11) {
                            ic_match = ic;
                            break;
                        }
                    }
                    if (ic_match < 0) continue;

                    int lxa = ta->exp_xyz[0], lya = ta->exp_xyz[1], lza = ta->exp_xyz[2];
                    int lxb = tb->exp_xyz[0], lyb = tb->exp_xyz[1], lzb = tb->exp_xyz[2];
                    if (lxa + lya + lza > QTAIM_MAX_ANGULAR_MOMENTUM || lxb + lyb + lzb > QTAIM_MAX_ANGULAR_MOMENTUM) {
                        continue;
                    }
                    qtaim_md_1d_gen(lxa, lxb, p, Px - ta->center[0], Px - tb->center[0], 1.0, Ex);
                    qtaim_md_1d_gen(lya, lyb, p, Py - ta->center[1], Py - tb->center[1], 1.0, Ey);
                    qtaim_md_1d_gen(lza, lzb, p, Pz - ta->center[2], Pz - tb->center[2], kab, Ez);

                    double w_ab = ta->weight * tb->weight;
                    double *dst_base = hcoeffs + ctrs[ic_match].coeff_off;
                    for (int t = 0; t <= lxa + lxb; ++t) {
                        double vx = Ex[lxa][lxb][t];
                        if (vx == 0.0) continue;
                        for (int u = 0; u <= lya + lyb; ++u) {
                            double vxy = vx * Ey[lya][lyb][u];
                            if (vxy == 0.0) continue;
                            for (int v = 0; v <= lza + lzb; ++v) {
                                double prod = w_ab * vxy * Ez[lza][lzb][v];
                                if (prod == 0.0) continue;
                                int id0 = qtaim_tuv_idx(t, u, v);
                                double *row = dst_base + (qtaim_int)id0 * n_tot_modes;
                                for (int32_t im = 0; im < n_tot_modes; ++im) {
                                    row[im] += mvals[im] * prod;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    free(mvals);
    wfn->n_hcenters = n_ctrs;
    wfn->hcenters = ctrs;
    wfn->herm_coeffs = hcoeffs;
    wfn->herm_dirty = 0;
    qtaim_wfn_detect_mirror_planes(wfn);
    return QTAIM_OK;
}

qtaim_wfn *qtaim_wfn_create_gto(
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t n_shells,
    const int32_t *shell_atom,
    const int32_t *shell_l,
    const int32_t *shell_nprim,
    const double *prim_exponents,
    const double *prim_coeffs,
    int32_t cart,
    int32_t coeffs_are_norm,
    int32_t n_no,
    const double *no_occ,
    const double *no_C)
{
    if (n_atoms <= 0 || !atomic_Z || !atom_xyz || n_shells <= 0 || !shell_atom ||
        !shell_l || !shell_nprim || !prim_exponents || !prim_coeffs ||
        (cart != 0 && cart != 1) || n_no <= 0 || !no_occ || !no_C) {
        return NULL;
    }
    if (n_no > QTAIM_MAX_SQUARE) return NULL; /* the matrices over orbitals and AOs are indexed in 32 bits */
    if (!qtaim_all_finite(atomic_Z, (size_t)n_atoms) || !qtaim_coords_ok(atom_xyz, 3 * (size_t)n_atoms) ||
        !qtaim_all_finite(no_occ, (size_t)n_no)) {
        return NULL;
    }

    int32_t nao = 0;
    int32_t total_terms = 0;
    size_t n_prim_all = 0;
    qtaim_sh_poly polys[28];
    for (int32_t is = 0; is < n_shells; ++is) {
        int32_t l = shell_l[is];
        int32_t np = shell_nprim[is];
        if (l < 0 || l > QTAIM_MAX_ANGULAR_MOMENTUM || np <= 0 ||
            shell_atom[is] < 0 || shell_atom[is] >= n_atoms) {
            return NULL;
        }
        int nc = qtaim_build_shell_polys(l, cart, polys);
        nao += nc;
        if (nao > QTAIM_MAX_SQUARE) return NULL;
        int64_t shell_terms = 0;
        for (int k = 0; k < nc; ++k) {
            shell_terms += (int64_t)np * polys[k].n_terms;
        }
        if (shell_terms > INT32_MAX - (int64_t)total_terms) return NULL;
        total_terms += (int32_t)shell_terms;
        if (!qtaim_alphas_ok(prim_exponents + n_prim_all, (size_t)np) ||
            !qtaim_all_finite(prim_coeffs + n_prim_all, (size_t)np)) {
            return NULL;
        }
        n_prim_all += (size_t)np;
    }
    if (!qtaim_all_finite(no_C, (size_t)n_no * (size_t)nao)) return NULL;

    qtaim_wfn *wfn = (qtaim_wfn *)calloc(1, sizeof(qtaim_wfn));
    if (!wfn) return NULL;
    wfn->n_atoms = n_atoms;
    wfn->cart = cart;
    wfn->nao = nao;
    wfn->n_no = n_no;
    wfn->c_light = QTAIM_C_AU;
    wfn->atomic_Z = (double *)malloc((size_t)n_atoms * sizeof(double));
    wfn->atom_xyz = (double *)malloc((size_t)(n_atoms * 3) * sizeof(double));
    wfn->ao_term_off = (int32_t *)malloc((size_t)(nao + 1) * sizeof(int32_t));
    wfn->terms = (qtaim_prim_term *)malloc((size_t)total_terms * sizeof(qtaim_prim_term));
    wfn->no_occ = (double *)malloc((size_t)n_no * sizeof(double));
    wfn->no_C = (double *)malloc((size_t)(n_no * nao) * sizeof(double));
    wfn->dm1_ao = (double *)calloc((size_t)(nao * nao), sizeof(double));

    if (!wfn->atomic_Z || !wfn->atom_xyz || !wfn->ao_term_off || !wfn->terms ||
        !wfn->no_occ || !wfn->no_C || !wfn->dm1_ao) {
        qtaim_wfn_destroy(wfn);
        return NULL;
    }

    memcpy(wfn->atomic_Z, atomic_Z, (size_t)n_atoms * sizeof(double));
    memcpy(wfn->atom_xyz, atom_xyz, (size_t)(n_atoms * 3) * sizeof(double));
    memcpy(wfn->no_occ, no_occ, (size_t)n_no * sizeof(double));
    memcpy(wfn->no_C, no_C, (size_t)(n_no * nao) * sizeof(double));

    double nelec = 0.0;
    for (int32_t i = 0; i < n_no; ++i) nelec += no_occ[i];
    wfn->nelec = nelec;

    int32_t ao_cur = 0, term_cur = 0, prim_cur = 0;
    for (int32_t is = 0; is < n_shells; ++is) {
        int32_t a_idx = shell_atom[is];
        int32_t l = shell_l[is];
        int32_t np = shell_nprim[is];
        int nc = qtaim_build_shell_polys(l, cart, polys);
        double df_l = qtaim_dfact_odd(2 * l - 1);

        for (int k = 0; k < nc; ++k) {
            wfn->ao_term_off[ao_cur] = term_cur;
            for (int32_t ip = 0; ip < np; ++ip) {
                double al = prim_exponents[prim_cur + ip];
                double cf = prim_coeffs[prim_cur + ip];
                double rad_norm = coeffs_are_norm
                    ? pow(2.0 * al / QTAIM_PI, 0.75) * sqrt(pow(4.0 * al, (double)l) / df_l)
                    : 1.0;
                for (int it = 0; it < polys[k].n_terms; ++it) {
                    qtaim_prim_term *trm = &wfn->terms[term_cur++];
                    trm->center[0] = atom_xyz[3 * a_idx + 0];
                    trm->center[1] = atom_xyz[3 * a_idx + 1];
                    trm->center[2] = atom_xyz[3 * a_idx + 2];
                    trm->alpha = al;
                    trm->weight = cf * rad_norm * polys[k].c[it];
                    trm->exp_xyz[0] = polys[k].lx[it];
                    trm->exp_xyz[1] = polys[k].ly[it];
                    trm->exp_xyz[2] = polys[k].lz[it];
                }
            }
            ++ao_cur;
        }
        prim_cur += np;
    }
    wfn->ao_term_off[nao] = term_cur;

    for (int32_t mu = 0; mu < nao; ++mu) {
        for (int32_t nu = 0; nu < nao; ++nu) {
            double s = 0.0;
            for (int32_t i = 0; i < n_no; ++i) {
                s += no_occ[i] * no_C[i * nao + mu] * no_C[i * nao + nu];
            }
            wfn->dm1_ao[mu * nao + nu] = s;
        }
    }

    if (fabs(nelec - 1.0) < 1e-12) {
        qtaim_wfn_set_1e_exact_cumulant(wfn);
    } else {
        qtaim_wfn_rebuild_hermite(wfn);
    }
    return wfn;
}

int32_t qtaim_wfn_set_cumulant_modes(
    qtaim_wfn *wfn, int32_t n_modes, const double *mode_lambdas, const double *mode_ao_mats)
{
    if (!wfn || n_modes < 0 || (n_modes > 0 && (!mode_lambdas || !mode_ao_mats))) {
        return QTAIM_ERR_ARG;
    }
    if (n_modes > 0 && (!qtaim_all_finite(mode_lambdas, (size_t)n_modes) ||
                        !qtaim_all_finite(mode_ao_mats, (size_t)n_modes * (size_t)wfn->nao * (size_t)wfn->nao))) {
        return QTAIM_ERR_ARG;
    }
    for (int32_t im = 0; im < n_modes; ++im) { /* refused before anything changes */
        if (qtaim_matrix_above_density_l(wfn, mode_ao_mats + (size_t)im * (size_t)wfn->nao * (size_t)wfn->nao)) {
            return QTAIM_ERR_UNSUPPORTED;
        }
    }
    free(wfn->xc_lambdas);
    free(wfn->xc_ao_mats);
    wfn->xc_lambdas = NULL;
    wfn->xc_ao_mats = NULL;
    wfn->n_xc_modes = n_modes;
    if (n_modes > 0) {
        size_t n2 = (size_t)wfn->nao * (size_t)wfn->nao;
        wfn->xc_lambdas = (double *)malloc((size_t)n_modes * sizeof(double));
        wfn->xc_ao_mats = (double *)malloc((size_t)n_modes * n2 * sizeof(double));
        if (!wfn->xc_lambdas || !wfn->xc_ao_mats) {
            wfn->n_xc_modes = 0;
            qtaim_wfn_mark_pair_unavailable(wfn);
            return QTAIM_ERR_NOMEM;
        }
        memcpy(wfn->xc_lambdas, mode_lambdas, (size_t)n_modes * sizeof(double));
        memcpy(wfn->xc_ao_mats, mode_ao_mats, (size_t)n_modes * n2 * sizeof(double));
    }
    int32_t rc = qtaim_wfn_rebuild_hermite(wfn);
    wfn->pair_unavailable = (rc != QTAIM_OK);
    return rc;
}

QTAIM_INTERNAL void qtaim_wfn_mark_pair_unavailable(qtaim_wfn *wfn)
{
    free(wfn->xc_lambdas);
    free(wfn->xc_ao_mats);
    wfn->xc_lambdas = NULL;
    wfn->xc_ao_mats = NULL;
    wfn->n_xc_modes = 0;
    wfn->xc_tier = QTAIM_XC_NONE;
    wfn->xc_trunc_residual = 0.0;
    (void)qtaim_wfn_rebuild_hermite(wfn);
    wfn->pair_unavailable = 1;
}

/* A setter that cannot deliver leaves a handle with an exact 2-RDM as it was, and any other one unavailable */
static int32_t qtaim_setter_failed(qtaim_wfn *wfn, int32_t rc)
{
    if (!(wfn->xc_tier == QTAIM_XC_EXACT_2RDM && !wfn->pair_unavailable)) qtaim_wfn_mark_pair_unavailable(wfn);
    return rc;
}

/* Alpha and beta occupations of orbital i in the determinant: returns 0 if the occupation is not that of one */
static int qtaim_det_spin_occ(const qtaim_wfn *wfn, int32_t i, int *na, int *nb)
{
    double occ = wfn->no_occ[i];
    int spin = wfn->no_spin ? wfn->no_spin[i] : QTAIM_SPIN_ANY;
    *na = 0;
    *nb = 0;
    if (fabs(occ) <= QTAIM_OCC_TOL) return 1;
    if (fabs(occ - 2.0) <= QTAIM_OCC_TOL && spin == QTAIM_SPIN_ANY) {
        *na = *nb = 1;
        return 1;
    }
    if (fabs(occ - 1.0) <= QTAIM_OCC_TOL) {
        if (spin == QTAIM_SPIN_BETA) *nb = 1;
        else *na = 1;
        return 1;
    }
    return 0;
}

int32_t qtaim_wfn_set_1e_exact_cumulant(qtaim_wfn *wfn)
{
    if (!wfn) return QTAIM_ERR_ARG;
    if (!(wfn->nelec <= 1.0 + 1e-6)) return QTAIM_ERR_UNSUPPORTED; /* it would cancel all electron repulsion */
    wfn->xc_tier = QTAIM_XC_NONE;
    wfn->xc_trunc_residual = 0.0;
    double lam = -1.0;
    return qtaim_wfn_set_cumulant_modes(wfn, 1, &lam, wfn->dm1_ao);
}

int32_t qtaim_wfn_set_rhf_exchange_cumulant(qtaim_wfn *wfn)
{
    if (!wfn) return QTAIM_ERR_ARG;
    if (wfn->no_exchange) return qtaim_setter_failed(wfn, QTAIM_ERR_UNSUPPORTED);
    /* a determinant needs integer occupations and known relative spins of its singly occupied orbitals */
    int32_t n_occ = 0, n_single_any = 0, n_labelled = 0;
    for (int32_t i = 0; i < wfn->n_no; ++i) {
        int na, nb;
        if (!qtaim_det_spin_occ(wfn, i, &na, &nb)) {
            return qtaim_setter_failed(wfn, QTAIM_ERR_UNSUPPORTED);
        }
        if (na + nb == 0) continue;
        ++n_occ;
        if (wfn->no_spin && wfn->no_spin[i] != QTAIM_SPIN_ANY) ++n_labelled;
        else if (na + nb == 1) ++n_single_any;
    }
    if (n_single_any > 1 || (n_single_any == 1 && n_labelled > 0)) {
        return qtaim_setter_failed(wfn, QTAIM_ERR_UNSUPPORTED);
    }
    if (n_occ <= 0) {
        wfn->xc_tier = QTAIM_XC_HF_EXCHANGE;
        wfn->xc_trunc_residual = 0.0;
        return qtaim_wfn_set_cumulant_modes(wfn, 0, NULL, NULL);
    }
    size_t max_modes = wfn->mo_C_im ? ((size_t)n_occ * (size_t)n_occ) : ((size_t)n_occ * ((size_t)n_occ + 1) / 2);
    size_t nao = (size_t)wfn->nao;
    double *lams = (double *)calloc(max_modes, sizeof(double));
    double *mats = (double *)calloc(max_modes * nao * nao, sizeof(double));
    int32_t *occ_ids = (int32_t *)malloc((size_t)n_occ * sizeof(int32_t));
    if (!lams || !mats || !occ_ids) {
        free(lams); free(mats); free(occ_ids);
        return qtaim_setter_failed(wfn, QTAIM_ERR_NOMEM);
    }
    int32_t k = 0, m_idx = 0;
    for (int32_t i = 0; i < wfn->n_no; ++i) {
        int na, nb;
        qtaim_det_spin_occ(wfn, i, &na, &nb);
        if (na + nb > 0) occ_ids[k++] = i;
    }
    for (int32_t a = 0; a < n_occ; ++a) {
        int32_t ia = occ_ids[a];
        int na_a, nb_a;
        qtaim_det_spin_occ(wfn, ia, &na_a, &nb_a);
        for (int32_t b = a; b < n_occ; ++b) {
            int32_t ib = occ_ids[b];
            int na_b, nb_b;
            qtaim_det_spin_occ(wfn, ib, &na_b, &nb_b);
            int shared = na_a * na_b + nb_a * nb_b; /* spin channels holding both orbitals */
            if (shared == 0) continue;
            double fac = (a == b) ? 1.0 : sqrt(2.0);
            const double *cr_a = wfn->no_C + (size_t)ia * nao;
            const double *cr_b = wfn->no_C + (size_t)ib * nao;
            const double *ci_a = wfn->mo_C_im ? wfn->mo_C_im + (size_t)ia * nao : NULL;
            const double *ci_b = wfn->mo_C_im ? wfn->mo_C_im + (size_t)ib * nao : NULL;
            lams[m_idx] = -(double)shared;
            double *M = mats + (size_t)m_idx * nao * nao;
            for (size_t mu = 0; mu < nao; ++mu) {
                for (size_t nu = 0; nu < nao; ++nu) {
                    double v = cr_a[mu] * cr_b[nu] + cr_b[mu] * cr_a[nu];
                    if (ci_a && ci_b) v += ci_a[mu] * ci_b[nu] + ci_b[mu] * ci_a[nu];
                    M[mu * nao + nu] = 0.5 * fac * v;
                }
            }
            ++m_idx;
            if (ci_a && ci_b && a < b) {
                lams[m_idx] = -(double)shared;
                double *Mim = mats + (size_t)m_idx * nao * nao;
                for (size_t mu = 0; mu < nao; ++mu) {
                    for (size_t nu = 0; nu < nao; ++nu) {
                        Mim[mu * nao + nu] = 0.5 * fac * (
                            cr_a[mu] * ci_b[nu] + ci_b[mu] * cr_a[nu] -
                            ci_a[mu] * cr_b[nu] - cr_b[mu] * ci_a[nu]);
                    }
                }
                ++m_idx;
            }
        }
    }
    free(occ_ids);
    wfn->xc_tier = QTAIM_XC_HF_EXCHANGE;
    wfn->xc_trunc_residual = 0.0;
    int32_t rc = qtaim_wfn_set_cumulant_modes(wfn, m_idx, lams, mats);
    if (rc != QTAIM_OK) qtaim_wfn_mark_pair_unavailable(wfn);
    free(lams);
    free(mats);
    return rc;
}

/* Finite matrices, usable indices, a 2-RDM trace of N_act (N_act - 1) (or half) and the electron count of the handle */
static int32_t qtaim_check_active_2rdm(const qtaim_wfn *wfn, int32_t n_inact, const int32_t *inact_mo_idx,
                                       int32_t n_act, const int32_t *act_mo_idx, int has_ref,
                                       const double *rdm1_act, const double *rdm2_act_chem)
{
    for (int32_t k = 0; k < n_inact + n_act; ++k) {
        int32_t p = k < n_inact ? (inact_mo_idx ? inact_mo_idx[k] : k)
                                : (act_mo_idx ? act_mo_idx[k - n_inact] : k);
        if (p < 0 || (!has_ref && p >= wfn->n_no)) return QTAIM_ERR_RANGE;
    }
    size_t na = (size_t)n_act, n4 = na * na * na * na;
    double n_e = 0.0, tr2 = 0.0;
    for (size_t k = 0; k < na * na; ++k) {
        if (!isfinite(rdm1_act[k])) return QTAIM_ERR_UNSUPPORTED;
    }
    for (size_t k = 0; k < n4; ++k) {
        if (!isfinite(rdm2_act_chem[k])) return QTAIM_ERR_UNSUPPORTED;
    }
    for (size_t u = 0; u < na; ++u) {
        n_e += rdm1_act[u * na + u];
        for (size_t x = 0; x < na; ++x) tr2 += rdm2_act_chem[((u * na + u) * na + x) * na + x];
    }
    if (n_act > 0) {
        double target = n_e * (n_e - 1.0), tol = QTAIM_RDM2_TRACE_TOL * fmax(1.0, fabs(target));
        if (!(fabs(tr2 - target) <= tol || fabs(2.0 * tr2 - target) <= tol)) return QTAIM_ERR_UNSUPPORTED;
    }
    if (!(fabs(2.0 * (double)n_inact + n_e - wfn->nelec) <= QTAIM_NELEC_TOL)) return QTAIM_ERR_UNSUPPORTED;
    return QTAIM_OK;
}

int32_t qtaim_wfn_set_active_2rdm(
    qtaim_wfn *wfn,
    int32_t n_inact,
    const int32_t *inact_mo_idx,
    int32_t n_act,
    const int32_t *act_mo_idx,
    const double *ref_mo_C,
    const double *rdm1_act,
    const double *rdm2_act_chem)
{
    if (!wfn || n_inact < 0 || n_act < 0 || (n_act > 0 && (!rdm1_act || !rdm2_act_chem))) {
        return QTAIM_ERR_ARG;
    }
    int32_t bad = qtaim_check_active_2rdm(wfn, n_inact, inact_mo_idx, n_act, act_mo_idx, ref_mo_C != NULL,
                                          rdm1_act, rdm2_act_chem);
    if (bad != QTAIM_OK) return qtaim_setter_failed(wfn, bad);
    const double *C_mo = ref_mo_C ? ref_mo_C : wfn->no_C;
    size_t nao = (size_t)wfn->nao;
    for (int32_t k = 0; k < n_inact + n_act; ++k) {
        int32_t p = k < n_inact ? (inact_mo_idx ? inact_mo_idx[k] : k)
                                : (act_mo_idx ? act_mo_idx[k - n_inact] : k);
        if (!qtaim_all_finite(C_mo + (size_t)p * nao, nao) || qtaim_vector_above_density_l(wfn, C_mo + (size_t)p * nao)) {
            return qtaim_setter_failed(wfn, QTAIM_ERR_UNSUPPORTED);
        }
    }
    wfn->xc_tier = QTAIM_XC_EXACT_2RDM;
    wfn->xc_trunc_residual = 0.0;

    /* Also refresh wfn->dm1_ao from inactive (occ = 2) + rdm1_act so 1-RDM & 2-RDM use identical orbitals */
    memset(wfn->dm1_ao, 0, nao * nao * sizeof(double));
    double ne_tot = 2.0 * (double)n_inact;
    for (int32_t ii = 0; ii < n_inact; ++ii) {
        int32_t p = inact_mo_idx ? inact_mo_idx[ii] : ii;
        const double *cp = C_mo + (size_t)p * nao;
        for (size_t mu = 0; mu < nao; ++mu) {
            for (size_t nu = 0; nu < nao; ++nu) {
                wfn->dm1_ao[mu * nao + nu] += 2.0 * cp[mu] * cp[nu];
            }
        }
    }
    double n_act_e = 0.0;
    for (int32_t u = 0; u < n_act; ++u) {
        n_act_e += rdm1_act[u * n_act + u];
        int32_t pu = act_mo_idx ? act_mo_idx[u] : (n_inact + u);
        const double *cu = C_mo + (size_t)pu * nao;
        for (int32_t v = 0; v < n_act; ++v) {
            double duv = 0.5 * (rdm1_act[u * n_act + v] + rdm1_act[v * n_act + u]);
            if (fabs(duv) < 1e-15) continue;
            int32_t pv = act_mo_idx ? act_mo_idx[v] : (n_inact + v);
            const double *cv = C_mo + (size_t)pv * nao;
            for (size_t mu = 0; mu < nao; ++mu) {
                for (size_t nu = 0; nu < nao; ++nu) {
                    wfn->dm1_ao[mu * nao + nu] += duv * cu[mu] * cv[nu];
                }
            }
        }
    }
    wfn->nelec = ne_tot + n_act_e;

    /* chemist 2-RDM normalization: sum_{u,x} P2[u,u,x,x] is N_act (N_act - 1), or half of it (PV scaling) */
    double p2_scale = 1.0;
    if (n_act > 0) {
        double tr2 = 0.0, target = n_act_e * (n_act_e - 1.0);
        size_t na = (size_t)n_act;
        for (size_t u = 0; u < na; ++u) {
            for (size_t x = 0; x < na; ++x) {
                tr2 += rdm2_act_chem[((u * na + u) * na + x) * na + x];
            }
        }
        if (fabs(tr2 - target) > fabs(2.0 * tr2 - target)) p2_scale = 2.0;
    }

    int32_t n_ii = (n_inact * (n_inact + 1)) / 2;
    int32_t n_ia = n_inact * n_act;
    int32_t n_ap = (n_act * (n_act + 1)) / 2;
    int32_t max_modes = n_ii + n_ia + n_ap;
    if (max_modes <= 0) {
        return qtaim_wfn_set_cumulant_modes(wfn, 0, NULL, NULL);
    }

    double *lams = (double *)calloc((size_t)max_modes, sizeof(double));
    double *mats = (double *)calloc((size_t)max_modes * nao * nao, sizeof(double));
    if (!lams || !mats) {
        free(lams); free(mats);
        qtaim_wfn_mark_pair_unavailable(wfn);
        return QTAIM_ERR_NOMEM;
    }
    int32_t m_cur = 0;
    int32_t part_rc = QTAIM_OK; /* a missing block of modes is a failure, not a smaller cumulant */

    /* 1. Closed-shell inactive-inactive exchange modes: lambda = -2.0 */
    for (int32_t a = 0; a < n_inact; ++a) {
        int32_t pa = inact_mo_idx ? inact_mo_idx[a] : a;
        const double *ca = C_mo + (size_t)pa * nao;
        for (int32_t b = a; b < n_inact; ++b) {
            int32_t pb = inact_mo_idx ? inact_mo_idx[b] : b;
            const double *cb = C_mo + (size_t)pb * nao;
            double fac = (a == b) ? 1.0 : sqrt(2.0);
            lams[m_cur] = -2.0;
            double *M = mats + (size_t)m_cur * nao * nao;
            for (size_t mu = 0; mu < nao; ++mu) {
                for (size_t nu = 0; nu < nao; ++nu) {
                    M[mu * nao + nu] = 0.5 * fac * (ca[mu] * cb[nu] + cb[mu] * ca[nu]);
                }
            }
            ++m_cur;
        }
    }

    /* 2. Inactive-active exchange modes via diagonalized active 1-RDM natural orbitals: lambda = -n_k */
    if (n_inact > 0 && n_act > 0) {
        double *ev1 = (double *)calloc((size_t)n_act, sizeof(double));
        double *U1  = (double *)calloc((size_t)(n_act * n_act), sizeof(double));
        double *c_no = (double *)calloc(nao, sizeof(double));
        if (ev1 && U1 && c_no && qtaim_dsyev(n_act, rdm1_act, ev1, U1) == QTAIM_OK) {
            for (int32_t k = 0; k < n_act; ++k) {
                if (ev1[k] <= 1e-12) continue;
                memset(c_no, 0, nao * sizeof(double));
                for (int32_t u = 0; u < n_act; ++u) {
                    int32_t pu = act_mo_idx ? act_mo_idx[u] : (n_inact + u);
                    double u_uk = U1[u * n_act + k];
                    const double *cu = C_mo + (size_t)pu * nao;
                    for (size_t mu = 0; mu < nao; ++mu) c_no[mu] += u_uk * cu[mu];
                }
                for (int32_t a = 0; a < n_inact; ++a) {
                    int32_t pa = inact_mo_idx ? inact_mo_idx[a] : a;
                    const double *ca = C_mo + (size_t)pa * nao;
                    lams[m_cur] = -ev1[k];
                    double *M = mats + (size_t)m_cur * nao * nao;
                    double s2_half = 0.5 * sqrt(2.0);
                    for (size_t mu = 0; mu < nao; ++mu) {
                        for (size_t nu = 0; nu < nao; ++nu) {
                            M[mu * nao + nu] = s2_half * (ca[mu] * c_no[nu] + c_no[mu] * ca[nu]);
                        }
                    }
                    ++m_cur;
                }
            }
        } else {
            part_rc = (ev1 && U1 && c_no) ? QTAIM_ERR_CONVERGE : QTAIM_ERR_NOMEM;
        }
        free(ev1); free(U1); free(c_no);
    }

    /* 3. Exact active-active 2-RDM cumulant spectral modes K^xc_{(uv),(xy)} */
    if (n_ap > 0) {
        size_t na = (size_t)n_act;
        size_t np = (size_t)n_ap;
        double *Kxc = (double *)calloc(np * np, sizeof(double));
        double *ev2 = (double *)calloc(np, sizeof(double));
        double *U2  = (double *)calloc(np * np, sizeof(double));
        int32_t *pu_arr = (int32_t *)malloc(np * sizeof(int32_t));
        int32_t *pv_arr = (int32_t *)malloc(np * sizeof(int32_t));
        if (Kxc && ev2 && U2 && pu_arr && pv_arr) {
            int32_t idx = 0;
            for (int32_t u = 0; u < n_act; ++u) {
                for (int32_t v = u; v < n_act; ++v) {
                    pu_arr[idx] = u;
                    pv_arr[idx] = v;
                    ++idx;
                }
            }
            for (size_t I = 0; I < np; ++I) {
                size_t u = (size_t)pu_arr[I], v = (size_t)pv_arr[I];
                double wI = (u == v) ? 1.0 : sqrt(2.0);
                double d_uv = 0.5 * (rdm1_act[u * na + v] + rdm1_act[v * na + u]);
                for (size_t J = I; J < np; ++J) {
                    size_t x = (size_t)pu_arr[J], y = (size_t)pv_arr[J];
                    double wJ = (x == y) ? 1.0 : sqrt(2.0);
                    double d_xy = 0.5 * (rdm1_act[x * na + y] + rdm1_act[y * na + x]);
                    double p_sym = 0.25 * p2_scale * (
                        rdm2_act_chem[((u * na + v) * na + x) * na + y] +
                        rdm2_act_chem[((v * na + u) * na + x) * na + y] +
                        rdm2_act_chem[((u * na + v) * na + y) * na + x] +
                        rdm2_act_chem[((v * na + u) * na + y) * na + x]);
                    double val = wI * wJ * (p_sym - d_uv * d_xy);
                    Kxc[I * np + J] = val;
                    Kxc[J * np + I] = val;
                }
            }
            if (qtaim_dsyev(n_ap, Kxc, ev2, U2) == QTAIM_OK) {
                for (size_t col = 0; col < np; ++col) {
                    if (fabs(ev2[col]) <= 1e-12) continue;
                    lams[m_cur] = ev2[col];
                    double *M = mats + (size_t)m_cur * nao * nao;
                    for (size_t I = 0; I < np; ++I) {
                        double u_ic = U2[I * np + col];
                        if (fabs(u_ic) <= 1e-15) continue;
                        int32_t u = pu_arr[I], v = pv_arr[I];
                        int32_t pu = act_mo_idx ? act_mo_idx[u] : (n_inact + u);
                        int32_t pv = act_mo_idx ? act_mo_idx[v] : (n_inact + v);
                        const double *cu = C_mo + (size_t)pu * nao;
                        const double *cv = C_mo + (size_t)pv * nao;
                        double pref = 0.5 * ((u == v) ? 1.0 : sqrt(2.0)) * u_ic;
                        for (size_t mu = 0; mu < nao; ++mu) {
                            for (size_t nu = 0; nu < nao; ++nu) {
                                M[mu * nao + nu] += pref * (cu[mu] * cv[nu] + cv[mu] * cu[nu]);
                            }
                        }
                    }
                    ++m_cur;
                }
            } else {
                part_rc = QTAIM_ERR_CONVERGE;
            }
        } else {
            part_rc = QTAIM_ERR_NOMEM;
        }
        free(Kxc); free(ev2); free(U2); free(pu_arr); free(pv_arr);
    }

    int32_t rc = part_rc == QTAIM_OK ? qtaim_wfn_set_cumulant_modes(wfn, m_cur, lams, mats) : part_rc;
    if (rc != QTAIM_OK) qtaim_wfn_mark_pair_unavailable(wfn);
    free(lams);
    free(mats);
    return rc;
}

int32_t qtaim_wfn_nao(const qtaim_wfn *wfn)    { return wfn ? wfn->nao : QTAIM_ERR_ARG; }
int32_t qtaim_wfn_natoms(const qtaim_wfn *wfn) { return wfn ? wfn->n_atoms : QTAIM_ERR_ARG; }
double  qtaim_wfn_nelec(const qtaim_wfn *wfn)  { return wfn ? wfn->nelec : 0.0; }

void qtaim_wfn_destroy(qtaim_wfn *wfn)
{
    if (!wfn) return;
    free(wfn->atomic_Z);
    free(wfn->atom_xyz);
    free(wfn->ao_term_off);
    free(wfn->terms);
    free(wfn->no_occ);
    free(wfn->no_C);
    free(wfn->dm1_ao);
    free(wfn->edf_terms);
    free(wfn->xc_lambdas);
    free(wfn->xc_ao_mats);
    free(wfn->no_spin);
    free(wfn->hcenters);
    free(wfn->herm_coeffs);
    free(wfn->mo_C_im);
    free(wfn->nuclear_vel);
    free(wfn->em_pulse_modes);
    qtaim_freq_rdm_blocks_free(wfn->freq1_blocks, wfn->n_freq1);
    qtaim_freq_rdm_blocks_free(wfn->freq2_blocks, wfn->n_freq2);
    free(wfn);
}

/* -------------------------------------------------------------------------
 * 4. Analytic Density, Gradient, Hessian, Kinetic (G, K), & <EDF> Jets
 * ------------------------------------------------------------------------- */

static inline void qtaim_monom_jet1d(int k, double a, double x, int32_t order, double out[3])
{
    double e = exp(-a * x * x);
    double xk = (k == 0) ? 1.0 : pow(x, (double)k);
    out[0] = xk * e;
    if (order >= 1) {
        double km1 = (k == 0) ? 0.0 : ((k == 1) ? 1.0 : (double)k * pow(x, (double)(k - 1)));
        out[1] = (km1 - 2.0 * a * x * xk) * e;
    }
    if (order >= 2) {
        double km2 = (k <= 1) ? 0.0 : ((k == 2) ? 2.0 : (double)(k * (k - 1)) * pow(x, (double)(k - 2)));
        out[2] = (km2 - 2.0 * a * (double)(2 * k + 1) * xk + 4.0 * a * a * x * x * xk) * e;
    }
}

#define QTAIM_JET_SHARED_KMAX 15 /* highest Cartesian exponent whose powers a shell shares; higher ones are recomputed */

/* qtaim_monom_jet1d from the shell's exponential e = exp(-a x x) and powers pw[j] = pow(x, j): the same arithmetic on
 * the same values, so the same results bit for bit. */
static inline void qtaim_monom_jet1d_shared(int k, double a, double x, double e, const double *pw, int32_t order,
                                            double out[3])
{
    double xk = (k == 0) ? 1.0 : pw[k];
    out[0] = xk * e;
    if (order >= 1) {
        double km1 = (k == 0) ? 0.0 : ((k == 1) ? 1.0 : (double)k * pw[k - 1]);
        out[1] = (km1 - 2.0 * a * x * xk) * e;
    }
    if (order >= 2) {
        double km2 = (k <= 1) ? 0.0 : ((k == 2) ? 2.0 : (double)(k * (k - 1)) * pw[k - 2]);
        out[2] = (km2 - 2.0 * a * (double)(2 * k + 1) * xk + 4.0 * a * a * x * x * xk) * e;
    }
}

/* The jet of one Cartesian factor, sharing the exponential and powers of the shell held in xs, ex, pw and npw. */
static inline void qtaim_shell_factor_jet(int k, double a, int32_t order, double xs, double ex, double *pw, int *npw,
                                          double out[3])
{
    if (k > QTAIM_JET_SHARED_KMAX) {
        qtaim_monom_jet1d(k, a, xs, order, out);
        return;
    }
    while (*npw < k) {
        ++*npw;
        pw[*npw] = pow(xs, (double)*npw);
    }
    qtaim_monom_jet1d_shared(k, a, xs, ex, pw, order, out);
}

static inline void qtaim_eval_ao_jet_order(
    const qtaim_wfn *wfn, const double *xyz, int32_t deriv_order, double *ao_out)
{
    int32_t nao = wfn->nao;
    int n_comp = (deriv_order == 0) ? 1 : ((deriv_order == 1) ? 4 : 10);
    memset(ao_out, 0, (size_t)(n_comp * nao) * sizeof(double));

    double jx[3] = {0.0}, jy[3] = {0.0}, jz[3] = {0.0};
    /* Consecutive primitives with the bit-identical centre and exponent (the components of a shell) share the
     * exponentials and powers that qtaim_monom_jet1d would compute for each of them. */
    double key[4] = {0.0}, xs[3] = {0.0}, ex[3] = {0.0}, pw[3][QTAIM_JET_SHARED_KMAX + 1];
    int npw[3] = {0, 0, 0}, have_key = 0;
    for (int32_t mu = 0; mu < nao; ++mu) {
        double acc[10] = {0.0};
        for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
            const qtaim_prim_term *trm = &wfn->terms[it];
            if (!have_key || memcmp(key, trm->center, sizeof(trm->center)) != 0 ||
                memcmp(&key[3], &trm->alpha, sizeof(trm->alpha)) != 0) {
                memcpy(key, trm->center, sizeof(trm->center));
                memcpy(&key[3], &trm->alpha, sizeof(trm->alpha));
                for (int q = 0; q < 3; ++q) {
                    xs[q] = xyz[q] - trm->center[q];
                    ex[q] = exp(-trm->alpha * xs[q] * xs[q]);
                    npw[q] = 0;
                }
                have_key = 1;
            }
            /* An exponential that underflowed makes every product below +-0, which leaves each sum as it was: the
             * sums start at +0, and only -0 + -0 gives -0. */
            if (ex[0] == 0.0 || ex[1] == 0.0 || ex[2] == 0.0) continue;
            qtaim_shell_factor_jet(trm->exp_xyz[0], trm->alpha, deriv_order, xs[0], ex[0], pw[0], &npw[0], jx);
            qtaim_shell_factor_jet(trm->exp_xyz[1], trm->alpha, deriv_order, xs[1], ex[1], pw[1], &npw[1], jy);
            qtaim_shell_factor_jet(trm->exp_xyz[2], trm->alpha, deriv_order, xs[2], ex[2], pw[2], &npw[2], jz);
            double wt = trm->weight;
            acc[0] += wt * jx[0] * jy[0] * jz[0];
            if (deriv_order >= 1) {
                acc[1] += wt * jx[1] * jy[0] * jz[0];
                acc[2] += wt * jx[0] * jy[1] * jz[0];
                acc[3] += wt * jx[0] * jy[0] * jz[1];
            }
            if (deriv_order >= 2) {
                acc[4] += wt * jx[2] * jy[0] * jz[0];
                acc[5] += wt * jx[1] * jy[1] * jz[0];
                acc[6] += wt * jx[1] * jy[0] * jz[1];
                acc[7] += wt * jx[0] * jy[2] * jz[0];
                acc[8] += wt * jx[0] * jy[1] * jz[1];
                acc[9] += wt * jx[0] * jy[0] * jz[2];
            }
        }
        for (int c = 0; c < n_comp; ++c) {
            ao_out[c * nao + mu] = acc[c];
        }
    }
}

/* d^n/dx^n [x^k exp(-a x^2)], n = 0 .. order, for 3 <= order <= QTAIM_AO_JET_MAX_ORDER: Leibniz over x^k and the
 * derivatives of the exponential, g_0 = exp(-a x^2), g_1 = -2 a x g_0, g_(m+1) = -2 a (x g_m + m g_(m-1)) */
static void qtaim_monom_jetn(int k, double a, double x, int order, double *out)
{
    double g[QTAIM_AO_JET_MAX_ORDER + 1];
    g[0] = exp(-a * x * x);
    g[1] = -2.0 * a * x * g[0];
    for (int m = 1; m < order; ++m) g[m + 1] = -2.0 * a * (x * g[m] + (double)m * g[m - 1]);
    for (int n = 0; n <= order; ++n) {
        double s = 0.0, binom = 1.0, falling = 1.0; /* C(n, j) and k (k - 1) .. (k - j + 1) */
        for (int j = 0; j <= n && j <= k; ++j) {
            double xp = 1.0;
            for (int i = 0; i < k - j; ++i) xp *= x;
            s += binom * falling * xp * g[n - j];
            binom = binom * (double)(n - j) / (double)(j + 1);
            falling *= (double)(k - j);
        }
        out[n] = s;
    }
}

/* the components of orders 3 to order, in the order of QTAIM_AO_JET_INDEX */
static void qtaim_ao_jet_higher(const qtaim_wfn *wfn, const double *xyz, int order, double *ao_out)
{
    int32_t nao = wfn->nao;
    int n_comp = QTAIM_AO_JET_NCOMP(order);
    double fx[QTAIM_AO_JET_MAX_ORDER + 1], fy[QTAIM_AO_JET_MAX_ORDER + 1], fz[QTAIM_AO_JET_MAX_ORDER + 1];
    for (int32_t mu = 0; mu < nao; ++mu) {
        double acc[QTAIM_AO_JET_NCOMP(QTAIM_AO_JET_MAX_ORDER)] = {0.0};
        for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
            const qtaim_prim_term *trm = &wfn->terms[it];
            qtaim_monom_jetn(trm->exp_xyz[0], trm->alpha, xyz[0] - trm->center[0], order, fx);
            qtaim_monom_jetn(trm->exp_xyz[1], trm->alpha, xyz[1] - trm->center[1], order, fy);
            qtaim_monom_jetn(trm->exp_xyz[2], trm->alpha, xyz[2] - trm->center[2], order, fz);
            double wt = trm->weight;
            int c = QTAIM_AO_JET_NCOMP(2);
            for (int n = 3; n <= order; ++n)
                for (int lx = n; lx >= 0; --lx)
                    for (int ly = n - lx; ly >= 0; --ly) acc[c++] += wt * fx[lx] * fy[ly] * fz[n - lx - ly];
        }
        for (int c = QTAIM_AO_JET_NCOMP(2); c < n_comp; ++c) ao_out[(size_t)c * (size_t)nao + (size_t)mu] = acc[c];
    }
}

int32_t qtaim_eval_ao_jet(const qtaim_wfn *wfn, const double *xyz, int32_t deriv_order, double *ao_out)
{
    if (!wfn || !xyz || !ao_out || deriv_order < 0 || deriv_order > QTAIM_AO_JET_MAX_ORDER) {
        return QTAIM_ERR_ARG;
    }
    /* Dispatch once so the compiler can specialize the inner loops by order. Above order 2 the components of orders 0
     * to 2 are those of order 2, and qtaim_ao_jet_higher adds the others. */
    switch (deriv_order) {
    case 0: qtaim_eval_ao_jet_order(wfn, xyz, 0, ao_out); break;
    case 1: qtaim_eval_ao_jet_order(wfn, xyz, 1, ao_out); break;
    default: qtaim_eval_ao_jet_order(wfn, xyz, 2, ao_out); break;
    }
    if (deriv_order > 2) qtaim_ao_jet_higher(wfn, xyz, deriv_order, ao_out);
    return QTAIM_OK;
}

QTAIM_INTERNAL void qtaim_eval_density_point_buf(
    const qtaim_wfn *wfn,
    const double *xyz,
    int32_t req_order,
    double *ao_scratch,
    double *rho_p,
    double *grad_p,
    double *hess_p,
    double *lap_p,
    double *G_p,
    double *K_p)
{
    int32_t nao = wfn->nao;
    int32_t n_no = wfn->n_no;
    qtaim_eval_ao_jet(wfn, xyz, req_order, ao_scratch);

    double rho = 0.0, gx = 0.0, gy = 0.0, gz = 0.0;
    double hxx = 0.0, hxy = 0.0, hxz = 0.0, hyy = 0.0, hyz = 0.0, hzz = 0.0;
    double g_kin = 0.0, k_kin = 0.0;

    for (int32_t i = 0; i < n_no; ++i) {
        double occ = wfn->no_occ[i];
        if (occ == 0.0) continue;
        for (int comp = 0; comp < (wfn->mo_C_im ? 2 : 1); ++comp) {
            const double *ci = (comp == 0 ? wfn->no_C : wfn->mo_C_im) + (size_t)i * (size_t)nao;
            double p0 = 0.0;
            for (int32_t mu = 0; mu < nao; ++mu) p0 += ci[mu] * ao_scratch[mu];
            rho += occ * p0 * p0;

            if (req_order >= 1) {
                double px = 0.0, py = 0.0, pz = 0.0;
                for (int32_t mu = 0; mu < nao; ++mu) {
                    px += ci[mu] * ao_scratch[1 * nao + mu];
                    py += ci[mu] * ao_scratch[2 * nao + mu];
                    pz += ci[mu] * ao_scratch[3 * nao + mu];
                }
                gx += 2.0 * occ * p0 * px;
                gy += 2.0 * occ * p0 * py;
                gz += 2.0 * occ * p0 * pz;

                if (req_order >= 2) {
                    double pxx = 0.0, pxy = 0.0, pxz = 0.0, pyy = 0.0, pyz = 0.0, pzz = 0.0;
                    for (int32_t mu = 0; mu < nao; ++mu) {
                        pxx += ci[mu] * ao_scratch[4 * nao + mu];
                        pxy += ci[mu] * ao_scratch[5 * nao + mu];
                        pxz += ci[mu] * ao_scratch[6 * nao + mu];
                        pyy += ci[mu] * ao_scratch[7 * nao + mu];
                        pyz += ci[mu] * ao_scratch[8 * nao + mu];
                        pzz += ci[mu] * ao_scratch[9 * nao + mu];
                    }
                    g_kin += 0.5 * occ * (px * px + py * py + pz * pz);
                    k_kin += -0.5 * occ * p0 * (pxx + pyy + pzz);
                    hxx += 2.0 * occ * (px * px + p0 * pxx);
                    hxy += 2.0 * occ * (px * py + p0 * pxy);
                    hxz += 2.0 * occ * (px * pz + p0 * pxz);
                    hyy += 2.0 * occ * (py * py + p0 * pyy);
                    hyz += 2.0 * occ * (py * pz + p0 * pyz);
                    hzz += 2.0 * occ * (pz * pz + p0 * pzz);
                }
            }
        }
    }

    /* Add <EDF> inner-shell core electron density terms when present (ECP core restoration) */
    if (wfn->n_edf > 0 && wfn->edf_terms) {
        double jx[3] = {0.0}, jy[3] = {0.0}, jz[3] = {0.0};
        for (int32_t k = 0; k < wfn->n_edf; ++k) {
            const qtaim_edf_term *et = &wfn->edf_terms[k];
            qtaim_monom_jet1d(et->exp_xyz[0], et->alpha, xyz[0] - et->center[0], req_order, jx);
            qtaim_monom_jet1d(et->exp_xyz[1], et->alpha, xyz[1] - et->center[1], req_order, jy);
            qtaim_monom_jet1d(et->exp_xyz[2], et->alpha, xyz[2] - et->center[2], req_order, jz);
            double cf = et->coeff;
            rho += cf * jx[0] * jy[0] * jz[0];
            if (req_order >= 1) {
                gx += cf * jx[1] * jy[0] * jz[0];
                gy += cf * jx[0] * jy[1] * jz[0];
                gz += cf * jx[0] * jy[0] * jz[1];
                if (req_order >= 2) {
                    double exx = cf * jx[2] * jy[0] * jz[0];
                    double eyy = cf * jx[0] * jy[2] * jz[0];
                    double ezz = cf * jx[0] * jy[0] * jz[2];
                    hxx += exx;
                    hxy += cf * jx[1] * jy[1] * jz[0];
                    hxz += cf * jx[1] * jy[0] * jz[1];
                    hyy += eyy;
                    hyz += cf * jx[0] * jy[1] * jz[1];
                    hzz += ezz;
                    /* Maintain Bader identity -(1/4) lap(rho_EDF) = K_EDF - G_EDF */
                    k_kin += -0.25 * (exx + eyy + ezz);
                }
            }
        }
    }

    if (rho_p) *rho_p = rho;
    if (grad_p) { grad_p[0] = gx; grad_p[1] = gy; grad_p[2] = gz; }
    if (hess_p) {
        hess_p[0] = hxx; hess_p[1] = hxy; hess_p[2] = hxz;
        hess_p[3] = hxy; hess_p[4] = hyy; hess_p[5] = hyz;
        hess_p[6] = hxz; hess_p[7] = hyz; hess_p[8] = hzz;
    }
    if (lap_p) *lap_p = 4.0 * (g_kin - k_kin);
    if (G_p)   *G_p   = g_kin;
    if (K_p)   *K_p   = k_kin;
}

/* The scratch of one call of a worker of a batch evaluator: n doubles from alloc (malloc where it is NULL), or NULL where
 * they cannot be had. A worker that gets none writes nothing for its items and marks each in failed[], a byte of its own
 * for every item, so that no two workers write one. The evaluator then returns QTAIM_ERR_NOMEM. */
static double *qtaim_batch_scratch(void *(*alloc)(size_t), size_t n)
{
    if (n == 0) n = 1;
    if (n > SIZE_MAX / sizeof(double)) return NULL;
    return (double *)(alloc ? alloc(n * sizeof(double)) : malloc(n * sizeof(double)));
}

/* The bytes that mark the items whose worker had no scratch, or NULL where n_items bytes cannot be had. */
static unsigned char *qtaim_batch_failed_new(qtaim_int n_items)
{
    if ((uint64_t)n_items > (uint64_t)SIZE_MAX) return NULL;
    return (unsigned char *)calloc((size_t)n_items, 1);
}

static int32_t qtaim_batch_failed_status(unsigned char *failed, qtaim_int n_items)
{
    int32_t rc = memchr(failed, 1, (size_t)n_items) ? QTAIM_ERR_NOMEM : QTAIM_OK;
    free(failed);
    return rc;
}

typedef struct qtaim_dens_job {
    const qtaim_wfn *wfn;
    const double    *xyz_pts;
    int32_t          deriv_order;
    int32_t          need_kin;
    int32_t          req_order;
    double          *rho_out;
    double          *grad_out;
    double          *hess_out;
    double          *lap_out;
    double          *G_out;
    double          *K_out;
    void          *(*alloc)(size_t);
    unsigned char   *failed;
} qtaim_dens_job;

static void qtaim_dens_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_dens_job *jb = (qtaim_dens_job *)arg;
    size_t nao = jb->wfn->nao > 0 ? (size_t)jb->wfn->nao : 1u;
    double *scratch = nao > SIZE_MAX / 10u ? NULL : qtaim_batch_scratch(jb->alloc, 10u * nao);
    if (!scratch) {
        memset(jb->failed + begin, 1, (size_t)(end - begin));
        return;
    }
    for (qtaim_int i = begin; i < end; ++i) {
        qtaim_eval_density_point_buf(
            jb->wfn, jb->xyz_pts + 3 * i, jb->req_order, scratch,
            jb->rho_out  ? &jb->rho_out[i] : NULL,
            (jb->grad_out && jb->deriv_order >= 1) ? &jb->grad_out[3 * i] : NULL,
            (jb->hess_out && jb->deriv_order >= 2) ? &jb->hess_out[9 * i] : NULL,
            jb->lap_out  ? &jb->lap_out[i] : NULL,
            (jb->G_out && jb->need_kin) ? &jb->G_out[i] : NULL,
            (jb->K_out && jb->need_kin) ? &jb->K_out[i] : NULL);
    }
    free(scratch);
}

int32_t qtaim_eval_density_batch(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    qtaim_int n_pts,
    const double *xyz_pts,
    int32_t deriv_order,
    int32_t need_kin,
    double *rho_out,
    double *grad_out,
    double *hess_out,
    double *lap_out,
    double *G_out,
    double *K_out)
{
    if (!wfn || n_pts < 0 || (n_pts > 0 && !xyz_pts) || deriv_order < 0 || deriv_order > 2) {
        return QTAIM_ERR_ARG;
    }
    if (n_pts == 0) return QTAIM_OK;
    unsigned char *failed = qtaim_batch_failed_new(n_pts);
    if (!failed) return QTAIM_ERR_NOMEM;
    qtaim_dens_job jb = {
        wfn, xyz_pts, deriv_order, need_kin,
        (need_kin && deriv_order < 2) ? 2 : deriv_order,
        rho_out, grad_out, hess_out, lap_out, G_out, K_out,
        ctx ? ctx->scratch_alloc : NULL, failed
    };
    qtaim_parallel_for(ctx, n_pts, qtaim_dens_worker, &jb);
    return qtaim_batch_failed_status(failed, n_pts);
}

/* -------------------------------------------------------------------------
 * 4b. Density derivatives to sixth order, judged by a bound of their rounding error (CONVENTIONS.md Section 4.6)
 * ------------------------------------------------------------------------- */

#define QTAIM_JET_UNIT_ROUNDOFF   (0.5 * DBL_EPSILON)
#define QTAIM_JET_EXPONENT_CUT    2000.0 /* a |r - center|^2 beyond which a term is below the double range */
#define QTAIM_JET_NCOMP_MAX       QTAIM_AO_JET_NCOMP(QTAIM_AO_JET_MAX_ORDER)

/* the sums of qtaim_monom_jetn with the exponential set aside and every term taken in absolute value */
static void qtaim_monom_absn(int k, double a, double x, int order, double *out)
{
    double g[QTAIM_AO_JET_MAX_ORDER + 1], ax = fabs(x);
    g[0] = 1.0;
    g[1] = 2.0 * a * ax;
    for (int m = 1; m < order; ++m) g[m + 1] = 2.0 * a * (ax * g[m] + (double)m * g[m - 1]);
    for (int n = 0; n <= order; ++n) {
        double s = 0.0, binom = 1.0, falling = 1.0;
        for (int j = 0; j <= n && j <= k; ++j) {
            double xp = 1.0;
            for (int i = 0; i < k - j; ++i) xp *= ax;
            s += binom * falling * xp * g[n - j];
            binom = binom * (double)(n - j) / (double)(j + 1);
            falling *= (double)(k - j);
        }
        out[n] = s;
    }
}

/* One term at xyz: its 1D factors f to order, the same in absolute value b, and a |r - center|^2. Returns 0, setting
 * only ar2, where the term is below the double range and so adds nothing. */
static int qtaim_jet_term(const double *center, const int32_t *k, double a, const double *xyz, int order,
                          double f[3][QTAIM_AO_JET_MAX_ORDER + 1], double b[3][QTAIM_AO_JET_MAX_ORDER + 1], double *ar2)
{
    double d[3] = {xyz[0] - center[0], xyz[1] - center[1], xyz[2] - center[2]};
    *ar2 = a * (d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (*ar2 > QTAIM_JET_EXPONENT_CUT) return 0;
    for (int i = 0; i < 3; ++i) {
        qtaim_monom_jetn(k[i], a, d[i], order, f[i]);
        qtaim_monom_absn(k[i], a, d[i], order, b[i]);
        double e = exp(-a * d[i] * d[i]);
        for (int n = 0; n <= order; ++n) b[i][n] *= e;
    }
    return 1;
}

/*
 * A bound of the rounding error of every basis function's derivatives to order, and a sharper estimate, laid out as
 * qtaim_eval_ao_jet's output. A term of weight w, exponent a, powers of sum l and distance d is charged, in units of
 * DBL_EPSILON / 2, |w| b (4 a |d|^2 + 5 n + 2 l + 40) at total order n, b the product of its 1D factors in absolute
 * value, and each addition |partial sum|. The estimate charges a |d|^2 + 2 in place of that factor and is not a bound.
 */
static void qtaim_ao_jet_rounding(const qtaim_wfn *wfn, const double *xyz, int order, double *bound, double *estimate)
{
    int32_t nao = wfn->nao;
    int nc = QTAIM_AO_JET_NCOMP(order);
    double f[3][QTAIM_AO_JET_MAX_ORDER + 1], b[3][QTAIM_AO_JET_MAX_ORDER + 1], ar2;
    for (int32_t mu = 0; mu < nao; ++mu) {
        double acc[QTAIM_JET_NCOMP_MAX] = {0.0}, bnd[QTAIM_JET_NCOMP_MAX] = {0.0}, est[QTAIM_JET_NCOMP_MAX] = {0.0};
        for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
            const qtaim_prim_term *t = &wfn->terms[it];
            if (!qtaim_jet_term(t->center, t->exp_xyz, t->alpha, xyz, order, f, b, &ar2)) continue;
            int l = t->exp_xyz[0] + t->exp_xyz[1] + t->exp_xyz[2], c = 0;
            for (int n = 0; n <= order; ++n)
                for (int lx = n; lx >= 0; --lx)
                    for (int ly = n - lx; ly >= 0; --ly, ++c) {
                        int lz = n - lx - ly;
                        double tb = fabs(t->weight) * b[0][lx] * b[1][ly] * b[2][lz];
                        acc[c] += t->weight * f[0][lx] * f[1][ly] * f[2][lz];
                        bnd[c] += (4.0 * ar2 + 5.0 * n + 2.0 * l + 40.0) * tb + fabs(acc[c]);
                        est[c] += (ar2 + 2.0) * tb + fabs(acc[c]);
                    }
        }
        for (int c = 0; c < nc; ++c) {
            bound[(size_t)c * (size_t)nao + (size_t)mu] = QTAIM_JET_UNIT_ROUNDOFF * bnd[c];
            estimate[(size_t)c * (size_t)nao + (size_t)mu] = QTAIM_JET_UNIT_ROUNDOFF * est[c];
        }
    }
}

/* The density's derivatives to order, with their bound E and estimate S (QTAIM_AO_JET_NCOMP(order) each). work holds
 * 3 * QTAIM_AO_JET_NCOMP(order) * nao doubles. */
static void qtaim_density_jet_eval(const qtaim_wfn *wfn, const double *xyz, int order, double *work, double *D,
                                   double *E, double *S)
{
    static const double binom[QTAIM_AO_JET_MAX_ORDER + 1][QTAIM_AO_JET_MAX_ORDER + 1] = {
        {1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}, {1, 5, 10, 10, 5, 1}, {1, 6, 15, 20, 15, 6, 1}};
    int32_t nao = wfn->nao;
    int nc = QTAIM_AO_JET_NCOMP(order);
    size_t m = (size_t)nc * (size_t)nao;
    double *v = work, *bv = work + m, *ev = work + 2 * m;
    qtaim_eval_ao_jet(wfn, xyz, order, v);
    qtaim_ao_jet_rounding(wfn, xyz, order, bv, ev);

    int ax[QTAIM_JET_NCOMP_MAX], ay[QTAIM_JET_NCOMP_MAX], az[QTAIM_JET_NCOMP_MAX];
    for (int n = 0, c = 0; n <= order; ++n)
        for (int lx = n; lx >= 0; --lx)
            for (int ly = n - lx; ly >= 0; --ly, ++c) {
                ax[c] = lx;
                ay[c] = ly;
                az[c] = n - lx - ly;
            }
    double R[QTAIM_JET_NCOMP_MAX] = {0.0}; /* the rounding of the product rule and of its sums, in units */
    for (int c = 0; c < nc; ++c) D[c] = E[c] = S[c] = 0.0;

    for (int32_t i = 0; i < wfn->n_no; ++i) {
        double occ = wfn->no_occ[i];
        if (occ == 0.0) continue; /* as the density batch skips them: only an occupation of exactly zero */
        for (int comp = 0; comp < (wfn->mo_C_im ? 2 : 1); ++comp) {
            const double *ci = (comp == 0 ? wfn->no_C : wfn->mo_C_im) + (size_t)i * (size_t)nao;
            /* the orbital's derivatives, and the errors of each from the basis functions and from the contraction */
            double psi[QTAIM_JET_NCOMP_MAX], del[QTAIM_JET_NCOMP_MAX], eta[QTAIM_JET_NCOMP_MAX];
            for (int k = 0; k < nc; ++k) {
                double p = 0.0, rnd = 0.0, eb = 0.0, es = 0.0;
                for (int32_t mu = 0; mu < nao; ++mu) {
                    size_t j = (size_t)k * (size_t)nao + (size_t)mu;
                    double t = ci[mu] * v[j];
                    p += t;
                    rnd += fabs(t) + fabs(p);
                    eb += fabs(ci[mu]) * bv[j];
                    es += fabs(ci[mu]) * ev[j];
                }
                psi[k] = p;
                del[k] = eb + QTAIM_JET_UNIT_ROUNDOFF * rnd;
                eta[k] = es + QTAIM_JET_UNIT_ROUNDOFF * rnd;
            }
            /* the product rule: d^a rho = sum_i occ_i sum_(b <= a) C(a, b) d^b psi_i d^(a - b) psi_i */
            for (int k = 0; k < nc; ++k) {
                double s = 0.0, rnd = 0.0, eb = 0.0, es = 0.0;
                for (int x = 0; x <= ax[k]; ++x)
                    for (int y = 0; y <= ay[k]; ++y)
                        for (int z = 0; z <= az[k]; ++z) {
                            int p = QTAIM_AO_JET_INDEX(x, y, z);
                            int q = QTAIM_AO_JET_INDEX(ax[k] - x, ay[k] - y, az[k] - z);
                            double cm = binom[ax[k]][x] * binom[ay[k]][y] * binom[az[k]][z];
                            double t = cm * psi[p] * psi[q];
                            s += t;
                            rnd += 2.0 * fabs(t) + fabs(s);
                            eb += cm * (del[p] * (fabs(psi[q]) + del[q]) + fabs(psi[p]) * del[q]);
                            es += cm * (eta[p] * fabs(psi[q]) + fabs(psi[p]) * eta[q]);
                        }
                D[k] += occ * s;
                E[k] += fabs(occ) * eb;
                S[k] += fabs(occ) * es;
                R[k] += fabs(occ) * rnd + fabs(occ * s) + fabs(D[k]);
            }
        }
    }
    /* <EDF> core densities enter as densities, their terms charged as those of basis functions */
    if (wfn->n_edf > 0 && wfn->edf_terms) {
        double f[3][QTAIM_AO_JET_MAX_ORDER + 1], b[3][QTAIM_AO_JET_MAX_ORDER + 1], ar2;
        for (int32_t j = 0; j < wfn->n_edf; ++j) {
            const qtaim_edf_term *et = &wfn->edf_terms[j];
            if (!qtaim_jet_term(et->center, et->exp_xyz, et->alpha, xyz, order, f, b, &ar2)) continue;
            int l = et->exp_xyz[0] + et->exp_xyz[1] + et->exp_xyz[2];
            for (int k = 0; k < nc; ++k) {
                int n = ax[k] + ay[k] + az[k];
                double tb = fabs(et->coeff) * b[0][ax[k]] * b[1][ay[k]] * b[2][az[k]];
                D[k] += et->coeff * f[0][ax[k]] * f[1][ay[k]] * f[2][az[k]];
                E[k] += QTAIM_JET_UNIT_ROUNDOFF * (4.0 * ar2 + 5.0 * n + 2.0 * l + 40.0) * tb;
                S[k] += QTAIM_JET_UNIT_ROUNDOFF * (ar2 + 2.0) * tb;
                R[k] += fabs(D[k]);
            }
        }
    }
    for (int k = 0; k < nc; ++k) {
        E[k] += QTAIM_JET_UNIT_ROUNDOFF * R[k];
        S[k] += QTAIM_JET_UNIT_ROUNDOFF * R[k];
    }
    /* orders 0 to 2 as qtaim_eval_density_batch forms them, bit for bit; the bound covers those expressions too */
    double rho, g[3], H[9];
    qtaim_eval_density_point_buf(wfn, xyz, order < 2 ? order : 2, v, &rho, g, H, NULL, NULL, NULL);
    D[0] = rho;
    if (order >= 1) { D[1] = g[0]; D[2] = g[1]; D[3] = g[2]; }
    if (order >= 2) { D[4] = H[0]; D[5] = H[1]; D[6] = H[2]; D[7] = H[4]; D[8] = H[5]; D[9] = H[8]; }
}

/* the Frobenius norm of the tensor of all derivatives of order n */
static double qtaim_jet_norm(const double *D, int n)
{
    static const double fact[QTAIM_AO_JET_MAX_ORDER + 1] = {1, 1, 2, 6, 24, 120, 720};
    int first = n ? QTAIM_AO_JET_NCOMP(n - 1) : 0;
    double big = 0.0;
    for (int c = first; c < QTAIM_AO_JET_NCOMP(n); ++c) big = fmax(big, fabs(D[c]));
    if (!(big > 0.0) || !isfinite(big)) return big;
    double s = 0.0;
    int c = first;
    for (int lx = n; lx >= 0; --lx)
        for (int ly = n - lx; ly >= 0; --ly, ++c) {
            double q = D[c] / big;
            s += fact[n] / (fact[lx] * fact[ly] * fact[n - lx - ly]) * q * q;
        }
    return big * sqrt(s);
}

/* order n judged against a size: some derivative or its bound is not finite, or the bound exceeds both
 * sqrt(DBL_EPSILON) size and the floor */
static int qtaim_jet_imprecise(const double *D, const double *E, int n, double size)
{
    double tol = sqrt(DBL_EPSILON) * size;
    for (int c = n ? QTAIM_AO_JET_NCOMP(n - 1) : 0; c < QTAIM_AO_JET_NCOMP(n); ++c)
        if (!isfinite(D[c]) || !isfinite(E[c]) || (!(E[c] <= tol) && E[c] > QTAIM_DENSITY_JET_FLOOR)) return 1;
    return 0;
}

/* The mask of imprecise orders up to deriv_order, from derivatives computed to order computed. An order that vanishes
 * as a whole, its size not above the size of its bound (any order that is exactly zero), is judged also against T_m QTAIM_DENSITY_JET_LENGTH^(m - n) of the higher orders m, T_m their sizes,
 * that are precise on their own. *vanishing: some order that failed on its own size vanishes as a whole. */
static int32_t qtaim_jet_mask(const double *D, const double *E, int deriv_order, int computed, int *vanishing)
{
    double T[QTAIM_AO_JET_MAX_ORDER + 1];
    int own[QTAIM_AO_JET_MAX_ORDER + 1];
    for (int m = 0; m <= computed; ++m) {
        T[m] = qtaim_jet_norm(D, m);
        own[m] = qtaim_jet_imprecise(D, E, m, T[m]);
    }
    int32_t mask = 0;
    *vanishing = 0;
    for (int n = 0; n <= deriv_order; ++n) {
        if (!own[n]) continue;
        if (T[n] <= qtaim_jet_norm(E, n)) { /* the order vanishes as a whole: within its bound of zero */
            *vanishing = 1;
            double size = T[n], len = 1.0;
            for (int m = n + 1; m <= computed; ++m) {
                len *= QTAIM_DENSITY_JET_LENGTH;
                if (!own[m]) size = fmax(size, T[m] * len);
            }
            if (!qtaim_jet_imprecise(D, E, n, size)) continue;
        }
        mask |= (int32_t)1 << n;
    }
    return mask;
}

int32_t qtaim_eval_density_jet(const qtaim_wfn *wfn, const double *xyz, int32_t deriv_order, double *rho_out,
                               double *bound_out, double *estimate_out, int32_t *imprecise_out)
{
    if (!wfn || !xyz || !rho_out || deriv_order < 0 || deriv_order > QTAIM_AO_JET_MAX_ORDER ||
        !qtaim_all_finite(xyz, 3)) {
        return QTAIM_ERR_ARG;
    }
    double D[QTAIM_JET_NCOMP_MAX], E[QTAIM_JET_NCOMP_MAX], S[QTAIM_JET_NCOMP_MAX];
    int computed = deriv_order, vanishing = 0;
    int32_t mask = 0;
    for (;;) {
        size_t m = 3u * (size_t)QTAIM_AO_JET_NCOMP(computed) * (size_t)wfn->nao;
        double *work = (double *)malloc((m ? m : 1) * sizeof(double));
        if (!work) return QTAIM_ERR_NOMEM;
        qtaim_density_jet_eval(wfn, xyz, computed, work, D, E, S);
        free(work);
        mask = qtaim_jet_mask(D, E, deriv_order, computed, &vanishing);
        if (!vanishing || computed == QTAIM_AO_JET_MAX_ORDER) break;
        computed = QTAIM_AO_JET_MAX_ORDER; /* an order vanishes as a whole: all the higher ones judge it */
    }
    size_t nc = (size_t)QTAIM_AO_JET_NCOMP(deriv_order);
    memcpy(rho_out, D, nc * sizeof(double));
    if (bound_out) memcpy(bound_out, E, nc * sizeof(double));
    if (estimate_out) memcpy(estimate_out, S, nc * sizeof(double));
    if (imprecise_out) *imprecise_out = mask;
    return mask ? QTAIM_ERR_PRECISION : QTAIM_OK;
}

/* -------------------------------------------------------------------------
 * 5. Small Jacobi Helper & Critical-Point Refinement
 * ------------------------------------------------------------------------- */

QTAIM_INTERNAL void qtaim_jacobi_sym(int n, const double *A_in, double *evals, double *evecs)
{
    double A[16] = {0.0};
    double V[16] = {0.0};
    double big = 0.0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            A[i * n + j] = 0.5 * A_in[i * n + j] + 0.5 * A_in[j * n + i];
            V[i * n + j] = (i == j) ? 1.0 : 0.0;
            if (fabs(A[i * n + j]) > big) big = fabs(A[i * n + j]);
        }
    }
    /* work on the matrix scaled exactly (by a power of two) to unit magnitude, so that the stopping test below does
     * not depend on the units of A */
    int scale = 0;
    if (big > 0.0 && isfinite(big)) (void)frexp(big, &scale);
    for (int i = 0; i < n * n; ++i) A[i] = ldexp(A[i], -scale);
    for (int sweep = 0; sweep < 60; ++sweep) {
        double max_off = 0.0;
        int p = 0, q = 1;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                double v = fabs(A[i * n + j]);
                if (v > max_off) { max_off = v; p = i; q = j; }
            }
        }
        if (max_off < 1e-15) break;
        double app = A[p * n + p], aqq = A[q * n + q], apq = A[p * n + q];
        double tau = (aqq - app) / (2.0 * apq);
        double t = (tau >= 0.0) ? (1.0 / (tau + hypot(1.0, tau))) : (-1.0 / (-tau + hypot(1.0, tau)));
        double c = 1.0 / hypot(1.0, t);
        double s = t * c;

        A[p * n + p] = app - t * apq;
        A[q * n + q] = aqq + t * apq;
        A[p * n + q] = A[q * n + p] = 0.0;
        for (int r = 0; r < n; ++r) {
            if (r != p && r != q) {
                double arp = A[r * n + p], arq = A[r * n + q];
                A[r * n + p] = A[p * n + r] = c * arp - s * arq;
                A[r * n + q] = A[q * n + r] = s * arp + c * arq;
            }
            double vrp = V[r * n + p], vrq = V[r * n + q];
            V[r * n + p] = c * vrp - s * vrq;
            V[r * n + q] = s * vrp + c * vrq;
        }
    }
    for (int i = 0; i < n; ++i) evals[i] = ldexp(A[i * n + i], scale);
    for (int i = 0; i < n - 1; ++i) {
        int m = i;
        for (int j = i + 1; j < n; ++j) if (evals[j] < evals[m]) m = j;
        if (m != i) {
            double tmp = evals[i]; evals[i] = evals[m]; evals[m] = tmp;
            for (int r = 0; r < n; ++r) {
                double tv = V[r * n + i]; V[r * n + i] = V[r * n + m]; V[r * n + m] = tv;
            }
        }
    }
    if (evecs) memcpy(evecs, V, (size_t)(n * n) * sizeof(double));
}

QTAIM_INTERNAL int qtaim_inv3x3(const double M[9], double inv[9])
{
    double c00 = M[4] * M[8] - M[5] * M[7];
    double c01 = M[5] * M[6] - M[3] * M[8];
    double c02 = M[3] * M[7] - M[4] * M[6];
    double det = M[0] * c00 + M[1] * c01 + M[2] * c02;
    if (fabs(det) < 1e-24) return -1;
    double id = 1.0 / det;
    inv[0] = c00 * id;
    inv[1] = (M[2] * M[7] - M[1] * M[8]) * id;
    inv[2] = (M[1] * M[5] - M[2] * M[4]) * id;
    inv[3] = c01 * id;
    inv[4] = (M[0] * M[8] - M[2] * M[6]) * id;
    inv[5] = (M[2] * M[3] - M[0] * M[5]) * id;
    inv[6] = c02 * id;
    inv[7] = (M[1] * M[6] - M[0] * M[7]) * id;
    inv[8] = (M[0] * M[4] - M[1] * M[3]) * id;
    return 0;
}

QTAIM_INTERNAL int qtaim_solve_linear4x4(const double A_in[16], const double b_in[4], double x_out[4])
{
    double M[4][5];
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) M[i][j] = A_in[4 * i + j];
        M[i][4] = b_in[i];
    }
    for (int col = 0; col < 4; ++col) {
        int piv = col;
        double best = fabs(M[col][col]);
        for (int row = col + 1; row < 4; ++row) {
            double v = fabs(M[row][col]);
            if (v > best) { best = v; piv = row; }
        }
        if (!(best > 1e-30) || !isfinite(best)) return 0;
        if (piv != col) {
            for (int j = col; j < 5; ++j) {
                double tmp = M[col][j];
                M[col][j] = M[piv][j];
                M[piv][j] = tmp;
            }
        }
        double inv_p = 1.0 / M[col][col];
        for (int row = col + 1; row < 4; ++row) {
            double fac = M[row][col] * inv_p;
            M[row][col] = 0.0;
            for (int j = col + 1; j < 5; ++j) M[row][j] -= fac * M[col][j];
        }
    }
    for (int i = 3; i >= 0; --i) {
        double s = M[i][4];
        for (int j = i + 1; j < 4; ++j) s -= M[i][j] * x_out[j];
        if (M[i][i] == 0.0 || !isfinite(s / M[i][i])) return 0;
        x_out[i] = s / M[i][i];
    }
    return 1;
}

static int qtaim_spline_tridiag(int32_t n, double *dl, double *d, double *du, double *b)
{
    for (int32_t i = 0; i < n - 2; ++i) {
        if (fabs(d[i]) >= fabs(dl[i])) {
            if (d[i] == 0.0) return 0;
            const double fact = dl[i] / d[i];
            d[i + 1] -= fact * du[i];
            b[i + 1] -= fact * b[i];
            dl[i] = 0.0;
        } else {
            const double fact = d[i] / dl[i];
            d[i] = dl[i];
            double temp = d[i + 1];
            d[i + 1] = du[i] - fact * temp;
            dl[i] = du[i + 1];
            du[i + 1] = -fact * dl[i];
            du[i] = temp;
            temp = b[i];
            b[i] = b[i + 1];
            b[i + 1] = temp - fact * b[i + 1];
        }
    }
    if (n > 1) {
        const int32_t i = n - 2;
        if (fabs(d[i]) >= fabs(dl[i])) {
            if (d[i] == 0.0) return 0;
            const double fact = dl[i] / d[i];
            d[i + 1] -= fact * du[i];
            b[i + 1] -= fact * b[i];
        } else {
            const double fact = d[i] / dl[i];
            d[i] = dl[i];
            double temp = d[i + 1];
            d[i + 1] = du[i] - fact * temp;
            du[i] = temp;
            temp = b[i];
            b[i] = b[i + 1];
            b[i + 1] = temp - fact * b[i + 1];
        }
    }
    if (d[n - 1] == 0.0) return 0;
    b[n - 1] /= d[n - 1];
    if (n > 1) b[n - 2] = (b[n - 2] - du[n - 2] * b[n - 1]) / d[n - 2];
    for (int32_t i = n - 3; i >= 0; --i) b[i] = (b[i] - du[i] * b[i + 1] - dl[i] * b[i + 2]) / d[i];
    return 1;
}

QTAIM_INTERNAL int32_t qtaim_spline1d_fit(int32_t n, const double *x, const double *y, double *c)
{
    if (n < 2 || !x || !y || !c) return QTAIM_ERR_ARG;
    double *w = (double *)malloc(6u * (size_t)n * sizeof(double));
    if (!w) return QTAIM_ERR_NOMEM;
    double *dx = w, *slope = w + n, *s = w + 2 * n, *dl = w + 3 * n, *dd = w + 4 * n, *du = w + 5 * n;
    for (int32_t i = 0; i < n - 1; ++i) {
        dx[i] = x[i + 1] - x[i];
        if (!(dx[i] > 0.0) || !isfinite(dx[i]) || !isfinite(y[i])) {
            free(w);
            return QTAIM_ERR_ARG;
        }
        slope[i] = (y[i + 1] - y[i]) / dx[i];
    }
    if (!isfinite(y[n - 1])) {
        free(w);
        return QTAIM_ERR_ARG;
    }
    if (n == 2) {
        s[0] = s[1] = slope[0];
    } else if (n == 3) {
        dl[0] = dx[1]; dl[1] = 1.0;
        dd[0] = 1.0; dd[1] = 2.0 * (dx[0] + dx[1]); dd[2] = 1.0;
        du[0] = 1.0; du[1] = dx[0];
        s[0] = 2.0 * slope[0];
        s[1] = 3.0 * (dx[0] * slope[1] + dx[1] * slope[0]);
        s[2] = 2.0 * slope[1];
        if (!qtaim_spline_tridiag(3, dl, dd, du, s)) {
            free(w);
            return QTAIM_ERR_CONVERGE;
        }
    } else {
        for (int32_t i = 1; i < n - 1; ++i) {
            dl[i - 1] = dx[i];
            dd[i] = 2.0 * (dx[i - 1] + dx[i]);
            du[i] = dx[i - 1];
            s[i] = 3.0 * (dx[i] * slope[i - 1] + dx[i - 1] * slope[i]);
        }
        const double d0 = x[2] - x[0];
        dd[0] = dx[1];
        du[0] = d0;
        s[0] = ((dx[0] + 2.0 * d0) * dx[1] * slope[0] + dx[0] * dx[0] * slope[1]) / d0;
        const double dn = x[n - 1] - x[n - 3];
        dd[n - 1] = dx[n - 3];
        dl[n - 2] = dn;
        s[n - 1] = (dx[n - 2] * dx[n - 2] * slope[n - 3] + (2.0 * dn + dx[n - 2]) * dx[n - 3] * slope[n - 2]) / dn;
        if (!qtaim_spline_tridiag(n, dl, dd, du, s)) {
            free(w);
            return QTAIM_ERR_CONVERGE;
        }
    }
    for (int32_t i = 0; i < n - 1; ++i) {
        const double tt = (s[i] + s[i + 1] - 2.0 * slope[i]) / dx[i];
        c[4 * i + 3] = tt / dx[i];
        c[4 * i + 2] = (slope[i] - s[i]) / dx[i] - tt;
        c[4 * i + 1] = s[i];
        c[4 * i + 0] = y[i];
    }
    c[4 * (n - 1)] = y[n - 1];
    c[4 * (n - 1) + 1] = c[4 * (n - 1) + 2] = c[4 * (n - 1) + 3] = 0.0;
    free(w);
    return QTAIM_OK;
}

QTAIM_INTERNAL void qtaim_spline1d_eval(
    int32_t n, const double *x, const double *c, double t, double *val_out, double *d1_out, double *d2_out)
{
    int32_t lo = 0, hi = n - 2;
    if (t <= x[0]) {
        lo = 0;
    } else if (t >= x[n - 1]) {
        lo = n - 2;
    } else {
        while (lo < hi) {
            int32_t mid = lo + (hi - lo + 1) / 2;
            if (x[mid] <= t) lo = mid; else hi = mid - 1;
        }
    }
    const double h = t - x[lo];
    const double *q = c + 4 * lo;
    if (val_out) *val_out = q[0] + h * (q[1] + h * (q[2] + h * q[3]));
    if (d1_out) *d1_out = q[1] + h * (2.0 * q[2] + h * 3.0 * q[3]);
    if (d2_out) *d2_out = 2.0 * q[2] + 6.0 * q[3] * h;
}

QTAIM_INTERNAL int32_t qtaim_eval_wfn_current_point(
    const qtaim_wfn *wfn,
    double time_au,
    const double xyz[3],
    double *ao_scratch,
    double *rho_out,
    double grad_out[3],
    double current_out[3],
    double *div_current_out)
{
    if (!wfn || !xyz || !ao_scratch) return QTAIM_ERR_ARG;
    const int32_t nao = wfn->nao;
    double rho = 0.0, g[3] = {0.0, 0.0, 0.0}, jp[3] = {0.0, 0.0, 0.0}, div_jp = 0.0;
    if (wfn->mo_C_im && nao > 0 && wfn->n_no > 0 && wfn->no_C && wfn->no_occ) {
        int32_t rc = qtaim_eval_ao_jet(wfn, xyz, 2, ao_scratch);
        if (rc != QTAIM_OK) return rc;
        const double *chi   = ao_scratch + 0u * (size_t)nao;
        const double *dchi_x = ao_scratch + 1u * (size_t)nao;
        const double *dchi_y = ao_scratch + 2u * (size_t)nao;
        const double *dchi_z = ao_scratch + 3u * (size_t)nao;
        const double *dxx   = ao_scratch + 4u * (size_t)nao;
        const double *dyy   = ao_scratch + 7u * (size_t)nao;
        const double *dzz   = ao_scratch + 9u * (size_t)nao;
        for (int32_t i = 0; i < wfn->n_no; ++i) {
            const double occ = wfn->no_occ[i];
            if (occ == 0.0) continue;
            const double *cr = wfn->no_C + (size_t)i * (size_t)nao;
            const double *ci = wfn->mo_C_im + (size_t)i * (size_t)nao;
            double ur = 0.0, urx = 0.0, ury = 0.0, urz = 0.0, url = 0.0;
            double ui = 0.0, uix = 0.0, uiy = 0.0, uiz = 0.0, uil = 0.0;
            for (int32_t mu = 0; mu < nao; ++mu) {
                const double c_r = cr[mu], c_i = ci[mu];
                const double c0 = chi[mu], cx = dchi_x[mu], cy = dchi_y[mu], cz = dchi_z[mu];
                const double cl = dxx[mu] + dyy[mu] + dzz[mu];
                ur += c_r * c0; urx += c_r * cx; ury += c_r * cy; urz += c_r * cz; url += c_r * cl;
                ui += c_i * c0; uix += c_i * cx; uiy += c_i * cy; uiz += c_i * cz; uil += c_i * cl;
            }
            rho += occ * (ur * ur + ui * ui);
            g[0] += 2.0 * occ * (ur * urx + ui * uix);
            g[1] += 2.0 * occ * (ur * ury + ui * uiy);
            g[2] += 2.0 * occ * (ur * urz + ui * uiz);
            jp[0] += occ * (ur * uix - ui * urx);
            jp[1] += occ * (ur * uiy - ui * ury);
            jp[2] += occ * (ur * uiz - ui * urz);
            div_jp += occ * (ur * uil - ui * url);
        }
    } else {
        qtaim_eval_density_point_buf(wfn, xyz, 1, ao_scratch, &rho, g, NULL, NULL, NULL, NULL);
    }
    qtaim_em_field_spec em;
    memset(&em, 0, sizeof(em));
    if (qtaim_wfn_get_em_field(wfn, &em) == QTAIM_OK &&
        (em.has_vec_potential || wfn->em_n_pulse_modes > 0 ||
         em.bfield[0] != 0.0 || em.bfield[1] != 0.0 || em.bfield[2] != 0.0)) {
        double a_vec[3] = {0.0, 0.0, 0.0};
        if (qtaim_em_field_eval_point(&em, wfn->em_n_pulse_modes, wfn->em_pulse_modes, time_au, xyz, NULL, NULL, a_vec) == QTAIM_OK) {
            const double c_au = (wfn->c_light > 0.0) ? wfn->c_light : QTAIM_C_AU;
            const double inv_c = 1.0 / c_au;
            for (int k = 0; k < 3; ++k) {
                jp[k] += inv_c * a_vec[k] * rho;
                div_jp += inv_c * a_vec[k] * g[k];
            }
        }
    }
    if (rho_out) *rho_out = rho;
    if (grad_out) { grad_out[0] = g[0]; grad_out[1] = g[1]; grad_out[2] = g[2]; }
    if (current_out) { current_out[0] = jp[0]; current_out[1] = jp[1]; current_out[2] = jp[2]; }
    if (div_current_out) *div_current_out = div_jp;
    return QTAIM_OK;
}

int32_t qtaim_trace_bond_path(
    const qtaim_wfn *wfn,
    const double *bcp_xyz,
    int32_t direction_sign,
    double step_bohr,
    int32_t max_steps,
    double *path_xyz_out,
    int32_t *termi_atom_out)
{
    if (!wfn || !bcp_xyz || !path_xyz_out || max_steps < 2 || step_bohr <= 0.0) {
        return QTAIM_ERR_ARG;
    }
    double *scratch = (double *)malloc((size_t)(10 * wfn->nao) * sizeof(double));
    double *att_xyz = (double *)malloc((size_t)(3 * wfn->n_atoms + 1) * sizeof(double));
    double *att_cap = (double *)malloc((size_t)(wfn->n_atoms + 1) * sizeof(double));
    if (!scratch || !att_xyz || !att_cap) {
        free(scratch); free(att_xyz); free(att_cap);
        return QTAIM_ERR_NOMEM;
    }
    /* a path ends at an atom's density maximum, which need not lie on its nucleus (hydrogen) */
    qtaim_find_basin_attractors(wfn, att_xyz, att_cap);

    double H[9], eigs[3], V[9];
    qtaim_eval_density_point_buf(wfn, bcp_xyz, 2, scratch, NULL, NULL, H, NULL, NULL, NULL);
    qtaim_jacobi_sym(3, H, eigs, V);
    double vx = V[0 * 3 + 2], vy = V[1 * 3 + 2], vz = V[2 * 3 + 2];
    if (wfn->n_atoms >= 2) {
        double ax = wfn->atom_xyz[3] - wfn->atom_xyz[0];
        double ay = wfn->atom_xyz[4] - wfn->atom_xyz[1];
        double az = wfn->atom_xyz[5] - wfn->atom_xyz[2];
        if (vx * ax + vy * ay + vz * az < 0.0) { vx = -vx; vy = -vy; vz = -vz; }
    }
    double sgn = (direction_sign >= 0) ? 1.0 : -1.0;
    path_xyz_out[0] = bcp_xyz[0]; path_xyz_out[1] = bcp_xyz[1]; path_xyz_out[2] = bcp_xyz[2];
    double cur[3] = {
        bcp_xyz[0] + sgn * step_bohr * vx,
        bcp_xyz[1] + sgn * step_bohr * vy,
        bcp_xyz[2] + sgn * step_bohr * vz
    };
    path_xyz_out[3] = cur[0]; path_xyz_out[4] = cur[1]; path_xyz_out[5] = cur[2];
    int32_t n_pts = 2, term_atom = -1;

    for (int32_t st = 2; st < max_steps; ++st) {
        double best_d = 1e30;
        int32_t best_a = -1;
        for (int32_t a = 0; a < wfn->n_atoms; ++a) {
            double dx = cur[0] - att_xyz[3 * a + 0];
            double dy = cur[1] - att_xyz[3 * a + 1];
            double dz = cur[2] - att_xyz[3 * a + 2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < best_d) { best_d = d; best_a = a; }
        }
        if (best_d < 1.5 * step_bohr) {
            term_atom = best_a;
            path_xyz_out[3 * n_pts + 0] = att_xyz[3 * best_a + 0];
            path_xyz_out[3 * n_pts + 1] = att_xyz[3 * best_a + 1];
            path_xyz_out[3 * n_pts + 2] = att_xyz[3 * best_a + 2];
            ++n_pts;
            break;
        }
        double g1[3], g2[3];
        qtaim_eval_density_point_buf(wfn, cur, 1, scratch, NULL, g1, NULL, NULL, NULL, NULL);
        double gn1 = sqrt(g1[0] * g1[0] + g1[1] * g1[1] + g1[2] * g1[2]);
        if (gn1 < 1e-12) break;
        double mid[3] = {
            cur[0] + 0.5 * step_bohr * (g1[0] / gn1),
            cur[1] + 0.5 * step_bohr * (g1[1] / gn1),
            cur[2] + 0.5 * step_bohr * (g1[2] / gn1)
        };
        qtaim_eval_density_point_buf(wfn, mid, 1, scratch, NULL, g2, NULL, NULL, NULL, NULL);
        double gn2 = sqrt(g2[0] * g2[0] + g2[1] * g2[1] + g2[2] * g2[2]);
        if (gn2 < 1e-12) break;
        cur[0] += step_bohr * (g2[0] / gn2);
        cur[1] += step_bohr * (g2[1] / gn2);
        cur[2] += step_bohr * (g2[2] / gn2);
        path_xyz_out[3 * n_pts + 0] = cur[0];
        path_xyz_out[3 * n_pts + 1] = cur[1];
        path_xyz_out[3 * n_pts + 2] = cur[2];
        ++n_pts;
    }

    free(scratch); free(att_xyz); free(att_cap);
    if (termi_atom_out) *termi_atom_out = term_atom;
    return n_pts;
}

/* -------------------------------------------------------------------------
 * 6. Analytical Boys-Hermite Punctured-Maxwell Fields & Basin Integrator
 * ------------------------------------------------------------------------- */

static void qtaim_eval_maxwell_point(
    const qtaim_wfn *wfn,
    const double *pt,
    int32_t punctured_atom_A,
    const int idx_xp1[560],
    const int idx_yp1[560],
    const int idx_zp1[560],
    double *mode_scratch,
    double *phi_tot_p,
    double *E_tot_p,
    double *phi_e_p,
    double *E_e_p,
    double *u_iqa_p)
{
    int32_t n_tot = 1 + wfn->n_xc_modes;
    memset(mode_scratch, 0, (size_t)(4 * n_tot) * sizeof(double));
    double *p_loc  = mode_scratch + 0 * n_tot;
    double *ex_loc = mode_scratch + 1 * n_tot;
    double *ey_loc = mode_scratch + 2 * n_tot;
    double *ez_loc = mode_scratch + 3 * n_tot;

    double R0[QTAIM_NTUV_MAX];
    for (int32_t ic = 0; ic < wfn->n_hcenters; ++ic) {
        const qtaim_hermite_ctr *ctr = &wfn->hcenters[ic];
        int Lc = ctr->L_max;
        double X_PC = ctr->P[0] - pt[0];
        double Y_PC = ctr->P[1] - pt[1];
        double Z_PC = ctr->P[2] - pt[2];
        const double *hc = wfn->herm_coeffs + ctr->coeff_off;

        if (Lc == 0) {
            double F01[3];
            qtaim_boys_vec(1, ctr->p * (X_PC * X_PC + Y_PC * Y_PC + Z_PC * Z_PC), F01);
            double rp = (QTAIM_TWO_PI / ctr->p) * F01[0];
            double m4pi_f1 = -2.0 * QTAIM_TWO_PI * F01[1];
            double rex = m4pi_f1 * X_PC, rey = m4pi_f1 * Y_PC, rez = m4pi_f1 * Z_PC;
            for (int32_t im = 0; im < n_tot; ++im) {
                double w = hc[im];
                p_loc[im]  += w * rp;
                ex_loc[im] += w * rex;
                ey_loc[im] += w * rey;
                ez_loc[im] += w * rez;
            }
            continue;
        }

        qtaim_hermite_coulomb_R0(Lc + 1, ctr->p, X_PC, Y_PC, Z_PC, R0);
        for (int id0 = 0; id0 < ctr->n_tuv; ++id0) {
            double rp  = R0[id0];
            double rex = R0[idx_xp1[id0]];
            double rey = R0[idx_yp1[id0]];
            double rez = R0[idx_zp1[id0]];
            const double *row = hc + (qtaim_int)id0 * n_tot;
            for (int32_t im = 0; im < n_tot; ++im) {
                double w = row[im];
                p_loc[im]  += w * rp;
                ex_loc[im] += w * rex;
                ey_loc[im] += w * rey;
                ez_loc[im] += w * rez;
            }
        }
    }

    double phi_e = -p_loc[0];
    double Ee_x = -ex_loc[0], Ee_y = -ey_loc[0], Ee_z = -ez_loc[0];
    double phi_nuc = 0.0, En_x = 0.0, En_y = 0.0, En_z = 0.0;
    double EA_x = 0.0, EA_y = 0.0, EA_z = 0.0;
    double Eother_x = 0.0, Eother_y = 0.0, Eother_z = 0.0;
    double sum_other_sq = 0.0;

    for (int32_t c = 0; c < wfn->n_atoms; ++c) {
        double dx = pt[0] - wfn->atom_xyz[3 * c + 0];
        double dy = pt[1] - wfn->atom_xyz[3 * c + 1];
        double dz = pt[2] - wfn->atom_xyz[3 * c + 2];
        double r2 = dx * dx + dy * dy + dz * dz;
        double r = sqrt(r2);
        double inv_r3 = (r > 1e-15) ? (wfn->atomic_Z[c] / (r2 * r)) : 0.0;
        double ecx = dx * inv_r3, ecy = dy * inv_r3, ecz = dz * inv_r3;
        if (r > 1e-15) phi_nuc += wfn->atomic_Z[c] / r;
        En_x += ecx; En_y += ecy; En_z += ecz;
        if (c == punctured_atom_A) {
            EA_x = ecx; EA_y = ecy; EA_z = ecz;
        } else {
            Eother_x += ecx; Eother_y += ecy; Eother_z += ecz;
            sum_other_sq += ecx * ecx + ecy * ecy + ecz * ecz;
        }
    }

    if (phi_e_p) *phi_e_p = phi_e;
    if (E_e_p)   { E_e_p[0] = Ee_x; E_e_p[1] = Ee_y; E_e_p[2] = Ee_z; }
    if (phi_tot_p) *phi_tot_p = phi_nuc + phi_e;
    if (E_tot_p)   { E_tot_p[0] = En_x + Ee_x; E_tot_p[1] = En_y + Ee_y; E_tot_p[2] = En_z + Ee_z; }

    if (u_iqa_p && punctured_atom_A >= 0 && punctured_atom_A < wfn->n_atoms) {
        double Ereg_x = Eother_x + Ee_x, Ereg_y = Eother_y + Ee_y, Ereg_z = Eother_z + Ee_z;
        double u_cl = 2.0 * (EA_x * Ereg_x + EA_y * Ereg_y + EA_z * Ereg_z)
                    + (Ereg_x * Ereg_x + Ereg_y * Ereg_y + Ereg_z * Ereg_z)
                    - sum_other_sq;
        double u_xc = 0.0;
        for (int32_t im = 0; im < wfn->n_xc_modes; ++im) {
            double exm = ex_loc[1 + im], eym = ey_loc[1 + im], ezm = ez_loc[1 + im];
            u_xc += wfn->xc_lambdas[im] * (exm * exm + eym * eym + ezm * ezm);
        }
        *u_iqa_p = (u_cl + u_xc) / QTAIM_MAXWELL_ENERGY_DIV;
    } else if (u_iqa_p) {
        *u_iqa_p = 0.0;
    }
}

typedef struct qtaim_maxwell_job {
    const qtaim_wfn *wfn;
    const double    *xyz_pts;
    int32_t          atom_A;
    int              idx_xp1[560];
    int              idx_yp1[560];
    int              idx_zp1[560];
    double          *phi_tot_out;
    double          *E_tot_out;
    double          *phi_e_out;
    double          *E_e_out;
    double          *u_iqa_out;
    void          *(*alloc)(size_t);
    unsigned char   *failed;
} qtaim_maxwell_job;

static void qtaim_maxwell_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_maxwell_job *jb = (qtaim_maxwell_job *)arg;
    size_t modes = jb->wfn->n_xc_modes > 0 ? (size_t)jb->wfn->n_xc_modes : 0u;
    double *mscratch = modes > SIZE_MAX / 4u - 1u ? NULL : qtaim_batch_scratch(jb->alloc, 4u * (1u + modes));
    if (!mscratch) {
        memset(jb->failed + begin, 1, (size_t)(end - begin));
        return;
    }
    for (qtaim_int i = begin; i < end; ++i) {
        qtaim_eval_maxwell_point(
            jb->wfn, jb->xyz_pts + 3 * i, jb->atom_A,
            jb->idx_xp1, jb->idx_yp1, jb->idx_zp1, mscratch,
            jb->phi_tot_out ? &jb->phi_tot_out[i] : NULL,
            jb->E_tot_out   ? &jb->E_tot_out[3 * i] : NULL,
            jb->phi_e_out   ? &jb->phi_e_out[i] : NULL,
            jb->E_e_out     ? &jb->E_e_out[3 * i] : NULL,
            jb->u_iqa_out   ? &jb->u_iqa_out[i] : NULL);
    }
    free(mscratch);
}

int32_t qtaim_eval_maxwell_fields_batch(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    qtaim_int n_pts,
    const double *xyz_pts,
    int32_t punctured_atom_A,
    double *phi_tot_out,
    double *E_tot_out,
    double *phi_e_out,
    double *E_e_out,
    double *u_iqa_A_out)
{
    if (!wfn || n_pts < 0 || (n_pts > 0 && !xyz_pts)) return QTAIM_ERR_ARG;
    if (u_iqa_A_out && punctured_atom_A >= 0 && punctured_atom_A < wfn->n_atoms && wfn->pair_unavailable) {
        return QTAIM_ERR_UNSUPPORTED;
    }
    if (n_pts == 0) return QTAIM_OK;
    unsigned char *failed = qtaim_batch_failed_new(n_pts);
    if (!failed) return QTAIM_ERR_NOMEM;
    qtaim_maxwell_job jb;
    memset(&jb, 0, sizeof(jb));
    jb.wfn = wfn;
    jb.xyz_pts = xyz_pts;
    jb.atom_A = punctured_atom_A;
    jb.phi_tot_out = phi_tot_out;
    jb.E_tot_out = E_tot_out;
    jb.phi_e_out = phi_e_out;
    jb.E_e_out = E_e_out;
    jb.u_iqa_out = u_iqa_A_out;
    jb.alloc = ctx ? ctx->scratch_alloc : NULL;
    jb.failed = failed;

    for (int s = 0; s <= 12; ++s) {
        for (int t = s; t >= 0; --t) {
            for (int u = s - t; u >= 0; --u) {
                int v = s - t - u;
                int id0 = qtaim_tuv_idx(t, u, v);
                jb.idx_xp1[id0] = qtaim_tuv_idx(t + 1, u, v);
                jb.idx_yp1[id0] = qtaim_tuv_idx(t, u + 1, v);
                jb.idx_zp1[id0] = qtaim_tuv_idx(t, u, v + 1);
            }
        }
    }
    qtaim_parallel_for(ctx, n_pts, qtaim_maxwell_worker, &jb);
    return qtaim_batch_failed_status(failed, n_pts);
}

QTAIM_INTERNAL void qtaim_gauss_legendre(int n, double *x_out, double *w_out)
{
    int m = (n + 1) / 2;
    for (int i = 0; i < m; ++i) {
        double z = cos(QTAIM_PI * ((double)i + 0.75) / ((double)n + 0.5));
        double pp = 0.0;
        for (int it = 0; it < 30; ++it) {
            double p1 = 1.0, p2 = 0.0;
            for (int j = 1; j <= n; ++j) {
                double p3 = p2;
                p2 = p1;
                p1 = ((2.0 * (double)j - 1.0) * z * p2 - ((double)j - 1.0) * p3) / (double)j;
            }
            pp = (double)n * (z * p1 - p2) / (z * z - 1.0);
            double dz = p1 / pp;
            z -= dz;
            if (fabs(dz) < 1e-15) break;
        }
        x_out[i] = -z;
        x_out[n - 1 - i] = z;
        double w = 2.0 / ((1.0 - z * z) * pp * pp);
        w_out[i] = w;
        w_out[n - 1 - i] = w;
    }
}

/* The unit of length of the basin integration, bohr: 1 for ordinary molecules. Where two nuclei, or two of the
 * attractors (n_attr may be 0), are closer than 1 bohr it is their distance, so that the lengths built into the
 * integrator shrink with the structure (muonic and other exotic cases, densities scaled down). */
static double qtaim_basin_unit(const qtaim_wfn *wfn, int32_t n_attr, const double *attr_xyz)
{
    double d2_min = 1.0;
    for (int32_t a = 0; wfn && a < wfn->n_atoms; ++a) { /* wfn may be NULL: a density source has no atoms of its own */
        for (int32_t b = 0; b < a; ++b) {
            if (!(wfn->atomic_Z[a] > 0.0 && wfn->atomic_Z[b] > 0.0)) continue;
            double dx = wfn->atom_xyz[3 * a] - wfn->atom_xyz[3 * b];
            double dy = wfn->atom_xyz[3 * a + 1] - wfn->atom_xyz[3 * b + 1];
            double dz = wfn->atom_xyz[3 * a + 2] - wfn->atom_xyz[3 * b + 2], d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < d2_min && d2 > 1e-8) d2_min = d2;
        }
    }
    for (int32_t a = 0; a < n_attr; ++a) {
        for (int32_t b = 0; b < a; ++b) {
            double dx = attr_xyz[3 * a] - attr_xyz[3 * b], dy = attr_xyz[3 * a + 1] - attr_xyz[3 * b + 1];
            double dz = attr_xyz[3 * a + 2] - attr_xyz[3 * b + 2], d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < d2_min && d2 > 1e-8) d2_min = d2;
        }
    }
    return d2_min < 1.0 ? sqrt(d2_min) : 1.0;
}

/* Locate true (3,-3) electron-density attractors (accounting for inward proton shifts in X-H bonds)
 * with mirror-plane symmetrization (no planes are recorded in 1.7.1) and bond-adaptive capture radii. */
QTAIM_INTERNAL void qtaim_find_basin_attractors(
    const qtaim_wfn *wfn,
    double *att_xyz,
    double *att_cap)
{
    int32_t nat = wfn->n_atoms;
    for (int32_t a = 0; a < nat; ++a) {
        att_xyz[3 * a + 0] = wfn->atom_xyz[3 * a + 0];
        att_xyz[3 * a + 1] = wfn->atom_xyz[3 * a + 1];
        att_xyz[3 * a + 2] = wfn->atom_xyz[3 * a + 2];
        att_cap[a] = 0.04;
    }
    if (nat <= 1) return;

    double *scratch = (double *)malloc((size_t)(10 * wfn->nao) * sizeof(double));
    if (!scratch) return;
    double u = qtaim_basin_unit(wfn, 0, NULL);

    for (int32_t a = 0; a < nat; ++a) {
        const double *nuc = &wfn->atom_xyz[3 * a];
        double min_nn = 1e30;
        for (int32_t b = 0; b < nat; ++b) {
            if (a == b) continue;
            double dx = nuc[0] - wfn->atom_xyz[3 * b + 0];
            double dy = nuc[1] - wfn->atom_xyz[3 * b + 1];
            double dz = nuc[2] - wfn->atom_xyz[3 * b + 2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < min_nn) min_nn = d;
        }
        double leash = 0.20 * min_nn;
        if (leash > 0.25 * u) leash = 0.25 * u;
        if (leash < 0.005 * u) leash = 0.005 * u;

        double cur[3] = {nuc[0], nuc[1], nuc[2]};
        double rho_c = 0.0, g[3] = {0.0};
        qtaim_eval_density_point_buf(wfn, cur, 1, scratch, &rho_c, g, NULL, NULL, NULL, NULL);
        double h = (0.25 * leash < 0.015 * u) ? (0.25 * leash) : 0.015 * u;
        for (int it = 0; it < 120; ++it) {
            double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
            if (gn < 1e-12 || h < 1e-6 * u) break;
            double cand[3] = {cur[0] + h * (g[0] / gn), cur[1] + h * (g[1] / gn), cur[2] + h * (g[2] / gn)};
            double sx = cand[0] - nuc[0], sy = cand[1] - nuc[1], sz = cand[2] - nuc[2];
            if (sx * sx + sy * sy + sz * sz > leash * leash) {
                h *= 0.5;
                continue;
            }
            double rc = 0.0, gc[3] = {0.0};
            qtaim_eval_density_point_buf(wfn, cand, 1, scratch, &rc, gc, NULL, NULL, NULL, NULL);
            if (rc > rho_c) {
                cur[0] = cand[0]; cur[1] = cand[1]; cur[2] = cand[2];
                rho_c = rc;
                g[0] = gc[0]; g[1] = gc[1]; g[2] = gc[2];
            } else {
                h *= 0.5;
            }
        }
        att_xyz[3 * a + 0] = cur[0];
        att_xyz[3 * a + 1] = cur[1];
        att_xyz[3 * a + 2] = cur[2];
    }

    /* Mirror-plane symmetry of partner attractors: no planes are recorded in 1.7.1, so this loop does not run */
    for (int32_t im = 0; im < wfn->n_mirror_planes; ++im) {
        const double *nm = wfn->mirror_normals[im];
        const double *cb = wfn->mirror_cbar;
        for (int32_t a = 0; a < nat; ++a) {
            double dax = wfn->atom_xyz[3 * a + 0] - cb[0];
            double day = wfn->atom_xyz[3 * a + 1] - cb[1];
            double daz = wfn->atom_xyz[3 * a + 2] - cb[2];
            double proj_n = dax * nm[0] + day * nm[1] + daz * nm[2];
            double rx = cb[0] + dax - 2.0 * proj_n * nm[0];
            double ry = cb[1] + day - 2.0 * proj_n * nm[1];
            double rz = cb[2] + daz - 2.0 * proj_n * nm[2];
            for (int32_t b = a + 1; b < nat; ++b) {
                if (fabs(wfn->atomic_Z[a] - wfn->atomic_Z[b]) > 1e-8) continue;
                double ex = rx - wfn->atom_xyz[3 * b + 0];
                double ey = ry - wfn->atom_xyz[3 * b + 1];
                double ez = rz - wfn->atom_xyz[3 * b + 2];
                if (ex * ex + ey * ey + ez * ez < 1e-12) {
                    double dbx = att_xyz[3 * b + 0] - cb[0];
                    double dby = att_xyz[3 * b + 1] - cb[1];
                    double dbz = att_xyz[3 * b + 2] - cb[2];
                    double pb = dbx * nm[0] + dby * nm[1] + dbz * nm[2];
                    double rbx = cb[0] + dbx - 2.0 * pb * nm[0];
                    double rby = cb[1] + dby - 2.0 * pb * nm[1];
                    double rbz = cb[2] + dbz - 2.0 * pb * nm[2];
                    double mx = 0.5 * (att_xyz[3 * a + 0] + rbx);
                    double my = 0.5 * (att_xyz[3 * a + 1] + rby);
                    double mz = 0.5 * (att_xyz[3 * a + 2] + rbz);
                    att_xyz[3 * a + 0] = mx;
                    att_xyz[3 * a + 1] = my;
                    att_xyz[3 * a + 2] = mz;
                    double pm = (mx - cb[0]) * nm[0] + (my - cb[1]) * nm[1] + (mz - cb[2]) * nm[2];
                    att_xyz[3 * b + 0] = mx - 2.0 * pm * nm[0];
                    att_xyz[3 * b + 1] = my - 2.0 * pm * nm[1];
                    att_xyz[3 * b + 2] = mz - 2.0 * pm * nm[2];
                    break;
                }
            }
        }
    }

    for (int32_t a = 0; a < nat; ++a) {
        double min_nn = 1e30;
        for (int32_t b = 0; b < nat; ++b) {
            if (a == b) continue;
            double dx = att_xyz[3 * a + 0] - att_xyz[3 * b + 0];
            double dy = att_xyz[3 * a + 1] - att_xyz[3 * b + 1];
            double dz = att_xyz[3 * a + 2] - att_xyz[3 * b + 2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < min_nn) min_nn = d;
        }
        double r_cap = 0.12 * min_nn;
        if (r_cap > 0.04 * u) r_cap = 0.04 * u;
        if (r_cap < 0.008 * u) r_cap = 0.008 * u;
        att_cap[a] = r_cap;
    }

    free(scratch);
}

/* ln(rho) and grad(rho)/rho, finite far into the vacuum where rho itself underflows: every Gaussian is
 * evaluated with the factor exp(+shift), shift = the smallest alpha |r - A|^2 of any primitive, which cancels in
 * the ratio and is subtracted from the logarithm. Returns 0 where the density vanishes (a node). */
/* One Cartesian factor of a primitive Gaussian: v = d^n and dv = n d^(n-1) - 2 alpha d v. The powers are multiplied in
 * the order of the loop "pm = 1; for (i = 1; i < n; ++i) pm *= d; v = pm * d", so the results are that loop's bit for
 * bit, without its trip count that changes from one primitive to the next. */
static inline void qtaim_cartesian_factor(int n, double alpha, double d, double *v, double *dv)
{
    if (n <= 3) {
        const double p[4] = {1.0, d, d * d, d * d * d};
        double pm = p[n > 0 ? n - 1 : 0];
        *v = p[n];
        *dv = (double)n * pm - 2.0 * alpha * d * *v;
        return;
    }
    double pm = 1.0;
    for (int i = 1; i < n; ++i) pm *= d;
    *v = pm * d;
    *dv = (double)n * pm - 2.0 * alpha * d * *v;
}

QTAIM_INTERNAL int32_t qtaim_eval_logdensity(const qtaim_wfn *wfn, const int32_t *group, const int32_t *lead,
                                             int32_t n_group, const int32_t *orbital_offsets,
                                             const qtaim_logdensity_term *orbital_terms, const double *x,
                                             double *scratch, double *ln_rho, double g[3])
{
    int32_t nao = wfn->nao;
    double shift = 1e300;
    double *gauss = scratch + 4 * (size_t)nao; /* one exponential per distinct (centre, exponent) */
    for (int32_t k = 0; k < n_group; ++k) {
        const qtaim_prim_term *t = &wfn->terms[lead[k]];
        double dx = x[0] - t->center[0], dy = x[1] - t->center[1], dz = x[2] - t->center[2];
        double e = t->alpha * (dx * dx + dy * dy + dz * dz);
        if (e < shift) shift = e;
        gauss[k] = e;
    }
    for (int32_t k = 0; k < n_group; ++k) {
        double ex = gauss[k] - shift;
        /* A term below e^-60 (9e-27) of the nearest primitive's factor is dropped: with polynomial factors and
         * coefficients of ordinary size it lies below the last bit of the sum. On the 13 test wavefunctions every basin
         * result (rc, flags, N, G, K, L) is unchanged bit for bit (A/B against the e^-700 cut, 2026-12-11). */
        gauss[k] = ex > 60.0 ? 0.0 : exp(-ex);
    }
    for (int32_t mu = 0; mu < nao; ++mu) {
        /* The sums stay in registers: stores to the AO block might alias gauss[], so the compiler would reload them. */
        double a0 = 0.0, a1 = 0.0, a2 = 0.0, a3 = 0.0;
        for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
            const qtaim_prim_term *t = &wfn->terms[it];
            double decay = gauss[group[it]];
            if (decay == 0.0) continue;
            double d[3] = {x[0] - t->center[0], x[1] - t->center[1], x[2] - t->center[2]};
            double v[3], dv[3], e = t->weight * decay;
            for (int k = 0; k < 3; ++k) qtaim_cartesian_factor(t->exp_xyz[k], t->alpha, d[k], &v[k], &dv[k]);
            a0 += e * v[0] * v[1] * v[2];
            a1 += e * dv[0] * v[1] * v[2];
            a2 += e * v[0] * dv[1] * v[2];
            a3 += e * v[0] * v[1] * dv[2];
        }
        double *ao = scratch + 4 * (size_t)mu;
        ao[0] = a0;
        ao[1] = a1;
        ao[2] = a2;
        ao[3] = a3;
    }
    double rho = 0.0, gx = 0.0, gy = 0.0, gz = 0.0;
    for (int32_t i = 0; i < wfn->n_no; ++i) {
        double occ = wfn->no_occ[i];
        if (occ == 0.0) continue;
        const double *ci = wfn->no_C + (size_t)i * (size_t)nao;
        /* Keep each quantity's AO order while contracting adjacent components. */
        double p[4] = {0.0};
        if (orbital_offsets) {
            for (int32_t k = orbital_offsets[i]; k < orbital_offsets[i + 1]; ++k) {
                const qtaim_logdensity_term *term = &orbital_terms[k];
                const double *ao = scratch + 4 * (size_t)term->ao_index;
                const double coefficient = term->coefficient;
                for (int q = 0; q < 4; ++q) p[q] += coefficient * ao[q];
            }
        } else {
            for (int32_t mu = 0; mu < nao; ++mu) {
                const double *ao = scratch + 4 * (size_t)mu;
                for (int q = 0; q < 4; ++q) p[q] += ci[mu] * ao[q];
            }
        }
        rho += occ * p[0] * p[0];
        gx += 2.0 * occ * p[0] * p[1];
        gy += 2.0 * occ * p[0] * p[2];
        gz += 2.0 * occ * p[0] * p[3];
        if (wfn->mo_C_im) {
            const double *cim = wfn->mo_C_im + (size_t)i * (size_t)nao;
            double pi[4] = {0.0};
            for (int32_t mu = 0; mu < nao; ++mu) {
                const double *ao = scratch + 4 * (size_t)mu;
                for (int q = 0; q < 4; ++q) pi[q] += cim[mu] * ao[q];
            }
            rho += occ * pi[0] * pi[0];
            gx += 2.0 * occ * pi[0] * pi[1];
            gy += 2.0 * occ * pi[0] * pi[2];
            gz += 2.0 * occ * pi[0] * pi[3];
        }
    }
    for (int32_t k = 0; k < wfn->n_edf; ++k) {
        const qtaim_edf_term *et = &wfn->edf_terms[k];
        double d[3] = {x[0] - et->center[0], x[1] - et->center[1], x[2] - et->center[2]};
        double ex = et->alpha * (d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) - 2.0 * shift;
        if (ex > 700.0) continue;
        double v[3], dv[3], e = et->coeff * exp(-ex);
        for (int q = 0; q < 3; ++q) {
            int n = et->exp_xyz[q];
            double pm = 1.0;
            for (int i = 1; i < n; ++i) pm *= d[q];
            v[q] = n ? pm * d[q] : 1.0;
            dv[q] = (n ? (double)n * pm : 0.0) - 2.0 * et->alpha * d[q] * v[q];
        }
        rho += e * v[0] * v[1] * v[2];
        gx += e * dv[0] * v[1] * v[2];
        gy += e * v[0] * dv[1] * v[2];
        gz += e * v[0] * v[1] * dv[2];
    }
    if (!(rho > 0.0)) {
        *ln_rho = -1e300;
        g[0] = g[1] = g[2] = 0.0;
        return 0;
    }
    *ln_rho = log(rho) - 2.0 * shift;
    g[0] = gx / rho; g[1] = gy / rho; g[2] = gz / rho;
    return 1;
}

/* default tolerances per atom of the entry points that take none */
#define QTAIM_BASIN_TOL_N 5e-5
#define QTAIM_BASIN_TOL_L 1e-5
#define QTAIM_BASIN_TOL_E 3e-3
#define QTAIM_BASIN_MAX_RAYS 400000

/* the density of a wavefunction as the basin integration sees it */
typedef struct qtaim_wfn_field {
    const qtaim_wfn *wfn;
    int32_t          a_idx; /* nucleus of the basin, for the IQA field */
    int32_t          compute_iqa;
    int32_t         *group; /* [n_terms]: the distinct (centre, exponent) of each term */
    int32_t         *lead;  /* [n_group]: one term of each */
    int32_t          n_group;
    int32_t         *orbital_offsets;
    qtaim_logdensity_term *orbital_terms;
    int              idx_xp1[560];
    int              idx_yp1[560];
    int              idx_zp1[560];
} qtaim_wfn_field;

static void qtaim_wfn_log_density(const void *user, const double x[3], double *scratch, double *ln_rho, double g[3])
{
    const qtaim_wfn_field *u = (const qtaim_wfn_field *)user;
    qtaim_eval_logdensity(u->wfn, u->group, u->lead, u->n_group, u->orbital_offsets, u->orbital_terms,
                          x, scratch, ln_rho, g);
}

static double qtaim_wfn_density(const void *user, const double x[3], double *scratch)
{
    const qtaim_wfn_field *u = (const qtaim_wfn_field *)user;
    double rho = 0.0;
    qtaim_eval_density_point_buf(u->wfn, x, 0, scratch, &rho, NULL, NULL, NULL, NULL, NULL);
    return rho;
}

static void qtaim_wfn_sample(const void *user, const double x[3], double *scratch, double out4[4])
{
    const qtaim_wfn_field *u = (const qtaim_wfn_field *)user;
    out4[0] = out4[1] = out4[2] = out4[3] = 0.0;
    qtaim_eval_density_point_buf(u->wfn, x, 2, scratch, &out4[0], NULL, NULL, NULL, &out4[1], &out4[2]);
    if (u->compute_iqa) {
        qtaim_eval_maxwell_point(u->wfn, x, u->a_idx, u->idx_xp1, u->idx_yp1, u->idx_zp1, scratch + 10 * u->wfn->nao,
                                 NULL, NULL, NULL, NULL, &out4[3]);
    }
}

static void qtaim_wfn_field_free(qtaim_wfn_field *u)
{
    if (u) {
        free(u->group);
        free(u->orbital_offsets);
        free(u->orbital_terms);
    }
    free(u);
}

/* Real spinor channels and symmetry blocks can hold many exact zeros. Pack
 * each retained coefficient with its AO index, keeping its position in the
 * sum. Use the dense contraction for nearly full matrices. */
static void qtaim_wfn_field_pack_orbitals(qtaim_wfn_field *u)
{
    const qtaim_wfn *wfn = u->wfn;
    if (wfn->mo_C_im) return;
    size_t total = (size_t)wfn->n_no * (size_t)wfn->nao, count = 0;
    for (size_t k = 0; k < total; ++k) count += wfn->no_C[k] != 0.0;
    if (count > total / 2) return;
    size_t offset_count = (size_t)wfn->n_no + 1u;
    if (count > INT32_MAX || count > SIZE_MAX / sizeof(qtaim_logdensity_term) ||
        offset_count > SIZE_MAX / sizeof(int32_t)) return;
    int32_t *offsets = malloc(offset_count * sizeof(*offsets));
    qtaim_logdensity_term *terms = malloc((count ? count : 1u) * sizeof(*terms));
    if (!offsets || !terms) {
        free(offsets);
        free(terms);
        return;
    }
    int32_t used = 0;
    for (int32_t i = 0; i < wfn->n_no; ++i) {
        offsets[i] = used;
        const double *ci = wfn->no_C + (size_t)i * (size_t)wfn->nao;
        for (int32_t mu = 0; mu < wfn->nao; ++mu) {
            if (ci[mu] != 0.0) terms[used++] = (qtaim_logdensity_term){ci[mu], mu};
        }
    }
    offsets[wfn->n_no] = used;
    u->orbital_offsets = offsets;
    u->orbital_terms = terms;
}

/* the field of nucleus a_idx with one attractor per nucleus; att[4 nat] holds their positions and capture radii */
static int32_t qtaim_wfn_basin_field(const qtaim_wfn *wfn, int32_t a_idx, int32_t compute_iqa, double *att,
                                     qtaim_wfn_field *u, qtaim_basin_field *fd)
{
    int32_t n_terms = wfn->ao_term_off[wfn->nao];
    u->group = (int32_t *)malloc(2u * (size_t)(n_terms > 0 ? n_terms : 1) * sizeof(int32_t));
    if (!u->group) return QTAIM_ERR_NOMEM;
    u->lead = u->group + (n_terms > 0 ? n_terms : 1);
    u->n_group = 0;
    for (int32_t i = 0; i < n_terms; ++i) {
        const qtaim_prim_term *t = &wfn->terms[i];
        int32_t k = 0;
        for (; k < u->n_group; ++k) {
            const qtaim_prim_term *s = &wfn->terms[u->lead[k]];
            if (s->alpha == t->alpha && s->center[0] == t->center[0] && s->center[1] == t->center[1] &&
                s->center[2] == t->center[2]) {
                break;
            }
        }
        if (k == u->n_group) u->lead[u->n_group++] = i;
        u->group[i] = k;
    }
    u->wfn = wfn;
    qtaim_wfn_field_pack_orbitals(u);
    u->a_idx = a_idx;
    u->compute_iqa = compute_iqa;
    for (int s = 0; s <= 12; ++s) {
        for (int t = s; t >= 0; --t) {
            for (int w = s - t; w >= 0; --w) {
                int v = s - t - w;
                int id0 = qtaim_tuv_idx(t, w, v);
                u->idx_xp1[id0] = qtaim_tuv_idx(t + 1, w, v);
                u->idx_yp1[id0] = qtaim_tuv_idx(t, w + 1, v);
                u->idx_zp1[id0] = qtaim_tuv_idx(t, w, v + 1);
            }
        }
    }
    double *att_cap = att + 3 * wfn->n_atoms;
    qtaim_find_basin_attractors(wfn, att, att_cap);
    memset(fd, 0, sizeof(*fd));
    fd->user = u;
    qtaim_int jet = (qtaim_int)10 * wfn->nao + 4 * (1 + wfn->n_xc_modes);
    qtaim_int lnr = (qtaim_int)4 * wfn->nao + u->n_group;
    fd->n_scratch = jet > lnr ? jet : lnr;
    fd->log_density = qtaim_wfn_log_density;
    fd->density = qtaim_wfn_density;
    fd->sample = qtaim_wfn_sample;
    fd->n_attr = wfn->n_atoms;
    fd->target = a_idx;
    fd->attr_xyz = att;
    fd->attr_cap = att_cap;
    fd->attr_weight = wfn->atomic_Z;
    for (int q = 0; q < 3; ++q) fd->origin[q] = wfn->atom_xyz[3 * a_idx + q];
    fd->origin_Z = wfn->atomic_Z[a_idx];
    fd->compute_iqa = compute_iqa;
    fd->n_center = wfn->n_atoms;
    fd->center_xyz = wfn->atom_xyz;
    fd->n_mirror = wfn->n_mirror_planes;
    fd->mirror_normals = &wfn->mirror_normals[0][0];
    fd->mirror_point = wfn->mirror_cbar;
    return QTAIM_OK;
}

/* Fits the capture radii of fd (fd->attr_cap == cap) in the unit of length of the case (qtaim_basin_unit): the number
 * of balls that cannot be verified, or a negative status. A listed attractor that is no maximum counts as one. */
static int32_t qtaim_basin_fit(const qtaim_wfn *wfn, qtaim_basin_field *fd, double *cap)
{
    double unit = qtaim_basin_unit(wfn, fd->n_attr, fd->attr_xyz);
    if (unit >= 1.0) return qtaim_basin_fit_capture(fd, cap);
    qtaim_basin_view *view = qtaim_basin_view_create(fd, unit);
    if (!view) return QTAIM_ERR_NOMEM;
    const qtaim_basin_field *in_unit = qtaim_basin_view_field(view);
    double *cap_unit = (double *)in_unit->attr_cap;
    int32_t bad = qtaim_basin_fit_capture(in_unit, cap_unit);
    for (int32_t k = 0; bad >= 0 && k < fd->n_attr; ++k) {
        if (cap_unit[k] != cap[k] / unit) cap[k] = cap_unit[k] * unit; /* a radius that the fit reduced */
    }
    qtaim_basin_view_destroy(view);
    return bad;
}

/* Integrates the basin of fd->target, or with dir3 one ray of it, in the unit of length of the case. nucleus, where
 * not NULL, is where the rays of the target are to start: it is used only if it ascends to the target, else they
 * start at fd->origin. fd->origin and fd->origin_Z are left as used. */
/* ---- the guide of the ray integrator (1.12.0), qtaim_ctx_set_basin_guide ---- */
typedef struct qtaim_guide_user {
    const qtaim_density_source *src;
} qtaim_guide_user;

/* a density source as the density of a field: ln rho and grad rho / rho from order 1, rho from order 0 */
static void qtaim_source_log_density(const void *user, const double x[3], double *scratch, double *ln_rho, double g[3])
{
    const qtaim_guide_user *u = (const qtaim_guide_user *)user;
    double rho = 0.0, grad[3] = {0.0, 0.0, 0.0};
    int32_t st = u->src->eval(u->src->user, x, 1, scratch, &rho, grad, NULL);
    if (st != QTAIM_OK || !(rho > 0.0) || !isfinite(rho) || !isfinite(grad[0]) || !isfinite(grad[1]) ||
        !isfinite(grad[2])) {
        /* a source that fails or is not positive here gives no ascent */
        *ln_rho = -1e300;
        g[0] = g[1] = g[2] = 0.0;
        return;
    }
    *ln_rho = log(rho);
    for (int q = 0; q < 3; ++q) g[q] = grad[q] / rho;
}

static double qtaim_source_density(const void *user, const double x[3], double *scratch)
{
    const qtaim_guide_user *u = (const qtaim_guide_user *)user;
    double rho = 0.0;
    return u->src->eval(u->src->user, x, 0, scratch, &rho, NULL, NULL) == QTAIM_OK && isfinite(rho) ? rho : 0.0;
}

/* density only: G, K and V_IQA are not available from a density source and are left at zero */
static void qtaim_source_sample(const void *user, const double x[3], double *scratch, double out4[4])
{
    out4[0] = qtaim_source_density(user, x, scratch);
    out4[1] = out4[2] = out4[3] = 0.0;
}

static void qtaim_guide_log_density(const void *user, const double x[3], double *scratch, double *ln_rho, double g[3])
{
    qtaim_basin_stats_add(QTAIM_STAT_GUIDE_CALLS, 1);
    qtaim_source_log_density(user, x, scratch, ln_rho, g);
}

static double qtaim_guide_density(const void *user, const double x[3], double *scratch)
{
    return qtaim_source_density(user, x, scratch);
}

/* a field that counts the calls of another one (measurements and tests only, qtaim_basin_stats_enable) */
typedef struct qtaim_counted_field {
    qtaim_basin_field base;
} qtaim_counted_field;

static void qtaim_counted_log_density(const void *user, const double x[3], double *scratch, double *ln_rho, double g[3])
{
    const qtaim_counted_field *c = (const qtaim_counted_field *)user;
    qtaim_basin_stats_add(QTAIM_STAT_EXACT_LOGRHO, 1);
    c->base.log_density(c->base.user, x, scratch, ln_rho, g);
}

static double qtaim_counted_density(const void *user, const double x[3], double *scratch)
{
    const qtaim_counted_field *c = (const qtaim_counted_field *)user;
    qtaim_basin_stats_add(QTAIM_STAT_EXACT_DENSITY, 1);
    return c->base.density(c->base.user, x, scratch);
}

static void qtaim_counted_sample(const void *user, const double x[3], double *scratch, double out4[4])
{
    const qtaim_counted_field *c = (const qtaim_counted_field *)user;
    qtaim_basin_stats_add(QTAIM_STAT_EXACT_DENSITY, 1);
    c->base.sample(c->base.user, x, scratch, out4);
}

static int32_t qtaim_basin_integrate(qtaim_ctx *ctx, const qtaim_wfn *wfn, qtaim_basin_field *fd,
                                     const double *nucleus, double nucleus_Z, const qtaim_ray_tol *tol,
                                     int32_t n_scan, int32_t n_sectors, int64_t max_rays, const double *dir3,
                                     qtaim_ray_accum *tot, qtaim_basin_report *rep)
{
    double unit = qtaim_basin_unit(wfn, fd->n_attr, fd->attr_xyz);
    /* the guide, if the context has one: a field of its own with the same attractors, hung on fd for this call */
    qtaim_guide_user guide_user;
    qtaim_basin_field guide_field;
    qtaim_int saved_n_scratch = fd->n_scratch;
    const qtaim_basin_field *saved_guide = fd->guide;
    if (ctx && ctx->has_guide) {
        guide_user.src = &ctx->guide;
        if (ctx->guide.n_scratch > fd->n_scratch) fd->n_scratch = ctx->guide.n_scratch;
        guide_field = *fd;
        guide_field.guide = NULL;
        guide_field.user = &guide_user;
        guide_field.log_density = qtaim_guide_log_density;
        guide_field.density = qtaim_guide_density;
        guide_field.sample = NULL;
        fd->guide = &guide_field;
    }
    qtaim_basin_view *view = NULL;
    qtaim_basin_field in_unit = *fd;
    if (unit < 1.0) {
        view = qtaim_basin_view_create(fd, unit);
        if (!view) {
            fd->guide = saved_guide;
            fd->n_scratch = saved_n_scratch;
            return QTAIM_ERR_NOMEM;
        }
        in_unit = *qtaim_basin_view_field(view);
    }
    int32_t status = QTAIM_OK;
    if (nucleus) {
        double x[3] = {nucleus[0] / unit, nucleus[1] / unit, nucleus[2] / unit};
        double *scratch = (double *)malloc((size_t)fd->n_scratch * sizeof(double));
        if (!scratch) {
            status = QTAIM_ERR_NOMEM;
        } else if (qtaim_basin_owner(&in_unit, x, 3e-7, scratch, NULL, NULL, NULL) == fd->target) {
            for (int q = 0; q < 3; ++q) {
                fd->origin[q] = nucleus[q];
                in_unit.origin[q] = x[q];
            }
            fd->origin_Z = nucleus_Z;
            in_unit.origin_Z = nucleus_Z * unit;
        }
        free(scratch);
    }
    qtaim_counted_field counted;
    if (status == QTAIM_OK && qtaim_basin_stats_on()) {
        counted.base = in_unit;
        in_unit.user = &counted;
        in_unit.log_density = qtaim_counted_log_density;
        in_unit.density = qtaim_counted_density;
        in_unit.sample = qtaim_counted_sample;
    }
    if (status == QTAIM_OK) {
        status = dir3 ? qtaim_basin_ray(&in_unit, tol, dir3, tot)
                      : qtaim_basin_cubature(ctx, &in_unit, tol, n_scan, n_sectors, max_rays, tot, rep);
    }
    if (status == QTAIM_OK && unit < 1.0) {
        for (int q = 0; q < 3; ++q) tot->dip[q] *= unit;
        tot->vol *= unit * unit * unit;
    }
    qtaim_basin_view_destroy(view);
    fd->guide = saved_guide;
    fd->n_scratch = saved_n_scratch;
    return status;
}

static void qtaim_atom_from_accum(int32_t index, const double center[3], double Z,
                                  const qtaim_ray_accum *tot, int32_t compute_iqa, qtaim_atom_result *ar_out)
{
    memset(ar_out, 0, sizeof(*ar_out));
    ar_out->atom_index = index;
    ar_out->nuclear_charge = Z;
    for (int q = 0; q < 3; ++q) ar_out->center[q] = center[q];
    ar_out->N = tot->N;
    ar_out->q = Z - tot->N;
    for (int q = 0; q < 3; ++q) ar_out->dipole[q] = tot->dip[q];
    ar_out->volume = tot->vol;
    ar_out->G = tot->G;
    ar_out->K = tot->K;
    ar_out->L = tot->K - tot->G;
    ar_out->E_virial = -tot->G;
    /* values that were not computed are NaN, never a stand-in: the IQA energies need compute_iqa, and the
     * localization index needs the pair density, which no integrator of this version contracts */
    ar_out->V_IQA = compute_iqa ? tot->V_IQA : NAN;
    ar_out->E_IQA = compute_iqa ? tot->G + tot->V_IQA : NAN;
    ar_out->dV_surf = 0.0;
    ar_out->lambda_loc = NAN;
}

static int32_t qtaim_integrate_atom_tol(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t a_idx,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    double tol_L,
    double tol_E,
    int64_t max_rays,
    int32_t compute_iqa,
    qtaim_atom_result *ar_out,
    qtaim_basin_report *rep_out)
{
    if (compute_iqa && wfn->pair_unavailable) return QTAIM_ERR_UNSUPPORTED;
    double *att = (double *)malloc(4u * (size_t)(wfn->n_atoms > 0 ? wfn->n_atoms : 1) * sizeof(double));
    qtaim_wfn_field *u = (qtaim_wfn_field *)calloc(1, sizeof(qtaim_wfn_field));
    if (!att || !u) { free(att); free(u); return QTAIM_ERR_NOMEM; }
    qtaim_basin_field fd;
    int32_t status = qtaim_wfn_basin_field(wfn, a_idx, compute_iqa, att, u, &fd);
    qtaim_ray_tol tol = {tol_N, tol_L, tol_E};
    qtaim_ray_accum tot;
    int32_t bad_balls = 0;
    if (status == QTAIM_OK) {
        bad_balls = qtaim_basin_fit(wfn, &fd, att + 3 * wfn->n_atoms);
        if (bad_balls < 0) status = bad_balls;
    }
    if (status == QTAIM_OK) {
        status = qtaim_basin_integrate(ctx, wfn, &fd, NULL, 0.0, &tol, (n_theta + 3) / 4, (n_phi + 31) / 32, max_rays,
                                       NULL, &tot, rep_out);
    }
    if (status == QTAIM_OK && bad_balls > 0 && rep_out) rep_out->converged = 0;
    if (status == QTAIM_OK) {
        qtaim_atom_from_accum(a_idx, &wfn->atom_xyz[3 * a_idx], wfn->atomic_Z[a_idx], &tot, compute_iqa, ar_out);
    }
    free(att);
    qtaim_wfn_field_free(u);
    return status;
}

static void qtaim_atom_flat(const qtaim_atom_result *ar, double *row)
{
    row[0]  = ar->N;
    row[1]  = ar->q;
    row[2]  = ar->dipole[0];
    row[3]  = ar->dipole[1];
    row[4]  = ar->dipole[2];
    row[5]  = ar->volume;
    row[6]  = ar->G;
    row[7]  = ar->K;
    row[8]  = ar->L;
    row[9]  = ar->E_virial;
    row[10] = ar->V_IQA;
    row[11] = ar->E_IQA;
    row[12] = ar->dV_surf;
    row[13] = ar->lambda_loc;
}

QTAIM_INTERNAL int32_t qtaim_integrate_single_atom(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t a_idx,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t compute_iqa,
    qtaim_atom_result *ar_out)
{
    (void)n_rad; /* the radial rule is adaptive */
    qtaim_basin_report rep;
    int32_t rc = qtaim_integrate_atom_tol(ctx, wfn, a_idx, n_theta, n_phi, QTAIM_BASIN_TOL_N, QTAIM_BASIN_TOL_L,
                                          QTAIM_BASIN_TOL_E, QTAIM_BASIN_MAX_RAYS, compute_iqa, ar_out, &rep);
    if (rc == QTAIM_OK && !rep.converged) rc = QTAIM_ERR_CONVERGE;
    return rc;
}

int32_t qtaim_integrate_atom_adaptive(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t atom,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    double tol_E,
    int64_t max_rays,
    int32_t compute_iqa,
    qtaim_atom_result *atom_out,
    qtaim_basin_report *report_out)
{
    if (!wfn || !atom_out || atom < 0 || atom >= wfn->n_atoms || n_theta < 2 || n_phi < 4 || !(tol_N > 0.0) ||
        !(tol_E > 0.0) || max_rays < 0) {
        return QTAIM_ERR_ARG;
    }
    double tol_L = tol_N < QTAIM_BASIN_TOL_L ? tol_N : QTAIM_BASIN_TOL_L;
    return qtaim_integrate_atom_tol(ctx, wfn, atom, n_theta, n_phi, tol_N, tol_L, tol_E, max_rays, compute_iqa,
                                    atom_out, report_out);
}

#define QTAIM_NUCLEAR_MAXIMUM_RADIUS 0.3 /* bohr */
#define QTAIM_CAPTURE_OF_SADDLE      0.1 /* capture radius over the distance to the nearest non-maximum */

/* the nucleus that a density maximum at x belongs to: the nearest one within the radius, else -1 */
static int32_t qtaim_nucleus_of_maximum(const qtaim_wfn *wfn, const double x[3])
{
    int32_t best = -1;
    double d2_best = QTAIM_NUCLEAR_MAXIMUM_RADIUS * QTAIM_NUCLEAR_MAXIMUM_RADIUS;
    for (int32_t k = 0; k < wfn->n_atoms; ++k) {
        double dx = x[0] - wfn->atom_xyz[3 * k], dy = x[1] - wfn->atom_xyz[3 * k + 1];
        double dz = x[2] - wfn->atom_xyz[3 * k + 2], d2 = dx * dx + dy * dy + dz * dz;
        if (d2 < d2_best) {
            d2_best = d2;
            best = k;
        }
    }
    return best;
}

typedef struct qtaim_attractor_partition {
    qtaim_basin_field field;
    qtaim_wfn_field *wavefunction;
    double *storage;
    int32_t unverified_balls;
} qtaim_attractor_partition;

static void qtaim_attractor_partition_free(qtaim_attractor_partition *p)
{
    free(p->storage);
    qtaim_wfn_field_free(p->wavefunction);
}

/* The density evaluator and capture balls are shared by all target basins.
 * cap_limit optionally bounds each ball using the critical-point search. */
static int32_t qtaim_attractor_partition_prepare(
    const qtaim_wfn *wfn,
    int32_t n_attractors,
    const double *attractor_xyz,
    const double *cap_limit,
    qtaim_attractor_partition *partition)
{
    /* a non-finite or repeated attractor would stall the ascents or take the whole of space */
    for (int32_t a = 0; a < n_attractors; ++a) {
        for (int q = 0; q < 3; ++q) {
            if (!(fabs(attractor_xyz[3 * a + q]) <= 1e6)) return QTAIM_ERR_ARG;
        }
        for (int32_t b = 0; b < a; ++b) {
            double dx = attractor_xyz[3 * a] - attractor_xyz[3 * b];
            double dy = attractor_xyz[3 * a + 1] - attractor_xyz[3 * b + 1];
            double dz = attractor_xyz[3 * a + 2] - attractor_xyz[3 * b + 2];
            if (!(dx * dx + dy * dy + dz * dz > 1e-8)) return QTAIM_ERR_ARG;
        }
    }
    size_t n = (size_t)n_attractors;
    size_t atoms = (size_t)(wfn->n_atoms > 0 ? wfn->n_atoms : 1);
    if (atoms > SIZE_MAX / sizeof(double) / 4u || n > (SIZE_MAX / sizeof(double) - 4u * atoms) / 2u)
        return QTAIM_ERR_NOMEM;
    double *buf = (double *)malloc((2u * n + 4u * atoms) * sizeof(double));
    qtaim_wfn_field *u = (qtaim_wfn_field *)calloc(1, sizeof(*u));
    partition->storage = buf;
    partition->wavefunction = u;
    if (!buf || !u) return QTAIM_ERR_NOMEM;
    double *cap = buf, *weight = buf + n;
    qtaim_basin_field fd;
    int32_t status = qtaim_wfn_basin_field(wfn, 0, 0, buf + 2u * n, u, &fd);
    if (status != QTAIM_OK) return status;
    /* the list of the caller replaces the one attractor per nucleus; a maximum within 0.3 bohr of a nucleus is
     * that atom's, and its rays start on the nucleus */
    double unit = qtaim_basin_unit(wfn, n_attractors, attractor_xyz);
    for (int32_t a = 0; a < n_attractors; ++a) {
        const double *x = &attractor_xyz[3 * a];
        double nn = 1e30;
        for (int32_t b = 0; b < n_attractors; ++b) {
            if (b == a) continue;
            double dx = x[0] - attractor_xyz[3 * b], dy = x[1] - attractor_xyz[3 * b + 1];
            double dz = x[2] - attractor_xyz[3 * b + 2], d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < nn) nn = d;
        }
        double r = 0.12 * nn;
        cap[a] = r > 0.04 * unit ? 0.04 * unit : (r < 0.008 * unit ? 0.008 * unit : r);
        if (cap_limit && cap_limit[a] < cap[a]) cap[a] = cap_limit[a];
        int32_t k = qtaim_nucleus_of_maximum(wfn, x);
        weight[a] = k >= 0 ? wfn->atomic_Z[k] : 1.0;
    }
    fd.n_attr = n_attractors;
    fd.attr_xyz = attractor_xyz;
    fd.attr_cap = cap;
    fd.attr_weight = weight;
    partition->unverified_balls = qtaim_basin_fit(wfn, &fd, cap);
    partition->field = fd;
    return partition->unverified_balls < 0 ? partition->unverified_balls : QTAIM_OK;
}

static int32_t qtaim_integrate_prepared_attractor(
    qtaim_ctx *ctx, const qtaim_attractor_partition *partition, int32_t target, int32_t n_theta, int32_t n_phi,
    double tol_N, int64_t max_rays, qtaim_atom_result *atom_out, qtaim_basin_report *report_out)
{
    const qtaim_wfn *wfn = partition->wavefunction->wfn;
    qtaim_basin_field fd = partition->field;
    fd.target = target;
    const double *maximum = &fd.attr_xyz[3 * target];
    int32_t nucleus = qtaim_nucleus_of_maximum(wfn, maximum);
    for (int q = 0; q < 3; ++q) fd.origin[q] = maximum[q];
    fd.origin_Z = 0.0;
    qtaim_ray_tol tol = {tol_N, tol_N < QTAIM_BASIN_TOL_L ? tol_N : QTAIM_BASIN_TOL_L, QTAIM_BASIN_TOL_E};
    qtaim_ray_accum tot;
    int32_t status = qtaim_basin_integrate(ctx, wfn, &fd, nucleus >= 0 ? &wfn->atom_xyz[3 * nucleus] : NULL,
                                           nucleus >= 0 ? wfn->atomic_Z[nucleus] : 0.0, &tol, (n_theta + 3) / 4,
                                           (n_phi + 31) / 32, max_rays, NULL, &tot, report_out);
    if (status == QTAIM_OK) qtaim_atom_from_accum(target, fd.origin, fd.origin_Z, &tot, 0, atom_out);
    if (status == QTAIM_OK && partition->unverified_balls > 0 && report_out) report_out->converged = 0;
    return status;
}

static int32_t qtaim_flow_options_from_legacy(int32_t n_theta, int32_t n_phi, double tol_N, int64_t max_rays,
                                               qtaim_basin_flow_options *flow_options)
{
    if (!flow_options || n_theta < 2 || n_phi < 4 || !(tol_N > 0.0) || !isfinite(tol_N) || max_rays < 0)
        return QTAIM_ERR_ARG;
    int32_t max_patches = 32;
    if (max_rays > 32 * 49) {
        const int64_t refined = 32 + (max_rays - 32 * 49) / (2 * 49);
        max_patches = refined > 4096 ? 4096 : (int32_t)refined;
    }
    *flow_options = (qtaim_basin_flow_options){1e-12, 2e-8, tol_N, max_patches, 1024};
    return QTAIM_OK;
}

int32_t qtaim_integrate_attractor_basin_ray(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_attractors,
    const double *attractor_xyz,
    int32_t target,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    qtaim_atom_result *atom_out,
    qtaim_basin_report *report_out)
{
    if (!wfn || !attractor_xyz || !atom_out || n_attractors < 1 || target < 0 || target >= n_attractors ||
        n_theta < 2 || n_phi < 4 || !(tol_N > 0.0) || max_rays < 0) return QTAIM_ERR_ARG;
    qtaim_attractor_partition partition = {0};
    int32_t status = qtaim_attractor_partition_prepare(wfn, n_attractors, attractor_xyz, NULL, &partition);
    if (status == QTAIM_OK) {
        status = qtaim_integrate_prepared_attractor(ctx, &partition, target, n_theta, n_phi, tol_N, max_rays,
                                                    atom_out, report_out);
    }
    qtaim_attractor_partition_free(&partition);
    return status;
}

/* Puts the maxima among the n_cp points in the order of the basins: those of the nuclei in atom order, then the others
 * in the order of the search. Fills the counts of the report; xyz receives 3 coordinates per maximum. Returns the
 * status flags of the nuclear assignment. */
static int32_t qtaim_order_attractors(const qtaim_wfn *wfn, const qtaim_cp *cps, int32_t n_cp, double *xyz,
                                      qtaim_density_basins_report *rep)
{
    int32_t n = 0, flags = 0;
    for (int32_t k = 0; k < wfn->n_atoms; ++k) {
        int32_t here = 0;
        for (int32_t j = 0; j < n_cp; ++j) {
            if (cps[j].type != QTAIM_CP_ATTRACTOR || qtaim_nucleus_of_maximum(wfn, cps[j].xyz) != k) continue;
            memcpy(&xyz[3 * n], cps[j].xyz, 3 * sizeof(double));
            ++n;
            ++here;
        }
        if (here == 0 && wfn->atomic_Z[k] > 0.0) {
            ++rep->n_nuclei_without_attractor;
            flags |= QTAIM_DBAS_NUCLEUS_WITHOUT_ATTRACTOR;
        }
        if (here > 1) {
            ++rep->n_nuclei_with_several;
            flags |= QTAIM_DBAS_NUCLEUS_WITH_SEVERAL;
        }
    }
    rep->n_nuclear = n;
    for (int32_t j = 0; j < n_cp; ++j) {
        if (cps[j].type != QTAIM_CP_ATTRACTOR || qtaim_nucleus_of_maximum(wfn, cps[j].xyz) >= 0) continue;
        memcpy(&xyz[3 * n], cps[j].xyz, 3 * sizeof(double));
        ++n;
    }
    rep->n_attractors = n;
    rep->n_non_nuclear = n - rep->n_nuclear;
    return flags;
}

int32_t qtaim_integrate_density_basins_ray(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    const qtaim_cp_search_options *options,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    int32_t max_basins,
    qtaim_atom_result *basins_out,
    qtaim_basin_report *reports_out,
    qtaim_density_basins_report *report)
{
    if (!wfn || wfn->n_atoms < 1 || !basins_out || !report || max_basins < 1 || n_theta < 2 || n_phi < 4 ||
        !(tol_N > 0.0) || max_rays < 0) {
        return QTAIM_ERR_ARG;
    }
    memset(report, 0, sizeof(*report));
    report->n_electrons = wfn->nelec;
    int32_t max_cps = 4096 + 64 * wfn->n_atoms;
    qtaim_cp *cps = (qtaim_cp *)calloc((size_t)max_cps, sizeof(qtaim_cp));
    double *xyz = (double *)malloc(4u * (size_t)max_cps * sizeof(double));
    if (!cps || !xyz) {
        free(cps);
        free(xyz);
        return QTAIM_ERR_NOMEM;
    }
    double *limit = xyz + 3 * (size_t)max_cps;
    int32_t search_rc = qtaim_search_critical_points(ctx, wfn, options, max_cps, cps, &report->search);
    int32_t rc = QTAIM_OK;
    if (search_rc != QTAIM_OK && search_rc != QTAIM_ERR_CONVERGE) {
        rc = search_rc; /* includes QTAIM_ERR_RANGE: a truncated list is not integrated */
    } else {
        report->status_flags = qtaim_order_attractors(wfn, cps, report->search.n_written, xyz, report);
        if (report->search.euler != 1) report->status_flags |= QTAIM_DBAS_PH_MISMATCH;
        if (report->status_flags & (QTAIM_DBAS_NUCLEUS_WITHOUT_ATTRACTOR | QTAIM_DBAS_NUCLEUS_WITH_SEVERAL)) {
            rc = QTAIM_ERR_CONVERGE;
        } else if (report->n_attractors < 1) {
            rc = QTAIM_ERR_CONVERGE;
        } else if (report->n_attractors > max_basins) {
            report->status_flags |= QTAIM_DBAS_NO_ROOM;
            rc = QTAIM_ERR_RANGE;
        }
    }
    /* a capture ball stays well inside the distance from its maximum to the nearest listed saddle or minimum */
    for (int32_t a = 0; rc == QTAIM_OK && a < report->n_attractors; ++a) {
        double d2_min = 1e30;
        for (int32_t j = 0; j < report->search.n_written; ++j) {
            if (cps[j].type == QTAIM_CP_ATTRACTOR) continue;
            double dx = cps[j].xyz[0] - xyz[3 * a], dy = cps[j].xyz[1] - xyz[3 * a + 1];
            double dz = cps[j].xyz[2] - xyz[3 * a + 2], d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < d2_min) d2_min = d2;
        }
        limit[a] = QTAIM_CAPTURE_OF_SADDLE * sqrt(d2_min);
    }
    free(cps);
    qtaim_attractor_partition partition = {0};
    if (rc == QTAIM_OK) {
        rc = qtaim_attractor_partition_prepare(wfn, report->n_attractors, xyz, limit, &partition);
    }
    double sum_N = 0.0, sum_L = 0.0, max_L = 0.0;
    for (int32_t a = 0; rc == QTAIM_OK && a < report->n_attractors; ++a) {
        qtaim_basin_report r;
        rc = qtaim_integrate_prepared_attractor(ctx, &partition, a, n_theta, n_phi, tol_N, max_rays, &basins_out[a], &r);
        if (rc != QTAIM_OK) break;
        if (reports_out) reports_out[a] = r;
        if (!r.converged || r.n_unconverged_panels > 0) ++report->n_unconverged_basins;
        sum_N += basins_out[a].N;
        sum_L += basins_out[a].L;
        if (fabs(basins_out[a].L) > max_L) max_L = fabs(basins_out[a].L);
        ++report->n_basins;
    }
    qtaim_attractor_partition_free(&partition);
    free(xyz);
    if (rc != QTAIM_OK) {
        report->n_basins = 0;
        report->n_unconverged_basins = 0;
        return rc;
    }
    report->sum_N = sum_N;
    report->closure_residual = sum_N - wfn->nelec;
    report->sum_L = sum_L;
    report->max_abs_L = max_L;
    if (report->n_unconverged_basins > 0) report->status_flags |= QTAIM_DBAS_UNCONVERGED_BASIN;
    return (report->status_flags & (QTAIM_DBAS_PH_MISMATCH | QTAIM_DBAS_UNCONVERGED_BASIN)) ? QTAIM_ERR_CONVERGE
                                                                                             : QTAIM_OK;
}

static void qtaim_flow_result_to_atom(const qtaim_basin_flow_result *flow, qtaim_atom_result *atom)
{
    memset(atom, 0, sizeof(*atom));
    atom->atom_index = flow->attractor_index;
    atom->nuclear_charge = flow->nuclear_charge;
    memcpy(atom->center, flow->moment_origin_xyz, sizeof(atom->center));
    atom->N = flow->N;
    atom->q = flow->q;
    memcpy(atom->dipole, flow->dipole, sizeof(atom->dipole));
    atom->G = flow->G;
    atom->K = flow->K;
    atom->L = flow->L;
    atom->volume = NAN;
    atom->E_virial = NAN;
    atom->V_IQA = NAN;
    atom->E_IQA = NAN;
    atom->dV_surf = NAN;
    atom->lambda_loc = NAN;
}

static void qtaim_flow_result_to_legacy_report(const qtaim_basin_flow_result *flow, qtaim_basin_report *report)
{
    memset(report, 0, sizeof(*report));
    report->radial_error_N = flow->estimated_radial_error[0];
    report->radial_error_L = flow->estimated_radial_error[4] + flow->estimated_radial_error[5];
    report->radial_error_E = NAN;
    report->angular_error_N = flow->estimated_angular_error[0];
    report->angular_error_E = NAN;
    report->n_rays = flow->n_streams;
    report->n_points = 0;
    report->n_unconverged_panels = flow->converged ? 0 : (flow->n_failed_streams > 0 ? flow->n_failed_streams : 1);
    report->converged = flow->converged;
}

int32_t qtaim_integrate_density_basins(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    const qtaim_cp_search_options *options,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    int32_t max_basins,
    qtaim_atom_result *basins_out,
    qtaim_basin_report *reports_out,
    qtaim_density_basins_report *report)
{
    if (!wfn || wfn->n_atoms < 1 || !basins_out || !report || max_basins < 1 || n_theta < 2 || n_phi < 4 ||
        !(tol_N > 0.0) || max_rays < 0) return QTAIM_ERR_ARG;
    qtaim_basin_flow_result *flow = (qtaim_basin_flow_result *)calloc((size_t)max_basins, sizeof(*flow));
    if (!flow) return QTAIM_ERR_NOMEM;

    qtaim_basin_flow_options flow_options;
    const int32_t option_status = qtaim_flow_options_from_legacy(n_theta, n_phi, tol_N, max_rays, &flow_options);
    if (option_status != QTAIM_OK) { free(flow); return option_status; }
    int32_t status = qtaim_integrate_density_basins_flow(ctx, wfn, options, &flow_options, max_basins, flow, report);
    const qtaim_density_basins_report flow_report = *report;
    const int32_t fatal_search_flags = QTAIM_CPS_PH_MISMATCH | QTAIM_CPS_TRUNCATED | QTAIM_CPS_SOURCE_FAILED;
    const int may_fallback = status == QTAIM_ERR_CONVERGE && report->search.euler == 1 &&
                             (report->search.status_flags & fatal_search_flags) == 0 &&
                             report->status_flags == QTAIM_DBAS_UNCONVERGED_BASIN && report->n_basins > 0;
    if (may_fallback) {
        const int32_t ray_status = qtaim_integrate_density_basins_ray(ctx, wfn, options, n_theta, n_phi, tol_N,
                                                                      max_rays, max_basins, basins_out, reports_out,
                                                                      report);
        if (ray_status == QTAIM_OK) {
            report->search = flow_report.search;
            report->status_flags |= QTAIM_DBAS_FLOW_FALLBACK;
            status = QTAIM_OK;
            /* Cross-check: a basin the flow integrated to convergence must agree with the ray result. Each claims tol_N,
             * so populations further apart than 2 tol_N cannot both be right, and neither claim stands: the basin is
             * reported unconverged. Near saddles very close to a maximum both methods have been seen to claim
             * convergence for populations wrong by more than 10%, in opposite directions. */
            int32_t n_disagree = 0;
            for (int32_t a = 0; a < flow_report.n_basins; ++a) {
                if (!flow[a].converged) continue;
                int32_t match = -1;
                double best = 1e-4;
                for (int32_t b = 0; b < report->n_basins; ++b) {
                    const double d = hypot(hypot(flow[a].attractor_xyz[0] - basins_out[b].center[0],
                                                 flow[a].attractor_xyz[1] - basins_out[b].center[1]),
                                           flow[a].attractor_xyz[2] - basins_out[b].center[2]);
                    if (d < best) { best = d; match = b; }
                }
                if (match < 0 || !(fabs(flow[a].N - basins_out[match].N) > 2.0 * tol_N)) continue;
                if (reports_out) reports_out[match].converged = 0;
                ++n_disagree;
            }
            if (n_disagree > 0) {
                report->status_flags |= QTAIM_DBAS_UNCONVERGED_BASIN;
                report->n_unconverged_basins += n_disagree;
                status = QTAIM_ERR_CONVERGE;
            }
        } else {
            *report = flow_report;
            report->status_flags |= QTAIM_DBAS_FLOW_FALLBACK;
            for (int32_t a = 0; a < report->n_basins; ++a) {
                qtaim_flow_result_to_atom(&flow[a], &basins_out[a]);
                if (reports_out) qtaim_flow_result_to_legacy_report(&flow[a], &reports_out[a]);
            }
            status = ray_status;
        }
    } else {
        for (int32_t a = 0; a < report->n_basins; ++a) {
            qtaim_flow_result_to_atom(&flow[a], &basins_out[a]);
            if (reports_out) qtaim_flow_result_to_legacy_report(&flow[a], &reports_out[a]);
        }
    }
    free(flow);
    return status;
}

int32_t qtaim_integrate_attractor_basin(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_attractors,
    const double *attractor_xyz,
    int32_t target,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    qtaim_atom_result *atom_out,
    qtaim_basin_report *report_out)
{
    if (!wfn || !attractor_xyz || !atom_out || n_attractors < 1 || target < 0 || target >= n_attractors ||
        wfn->n_atoms < 1) return QTAIM_ERR_ARG;
    qtaim_basin_flow_options flow_options;
    const int32_t option_status = qtaim_flow_options_from_legacy(n_theta, n_phi, tol_N, max_rays, &flow_options);
    if (option_status != QTAIM_OK) return option_status;
    for (int32_t i = 0; i < n_attractors; ++i) {
        for (int32_t k = 0; k < 3; ++k) {
            const double x = attractor_xyz[3 * (size_t)i + (size_t)k];
            if (!isfinite(x) || fabs(x) > 1e6) return QTAIM_ERR_ARG;
        }
        for (int32_t j = 0; j < i; ++j) {
            const double dx = attractor_xyz[3 * (size_t)i] - attractor_xyz[3 * (size_t)j];
            const double dy = attractor_xyz[3 * (size_t)i + 1] - attractor_xyz[3 * (size_t)j + 1];
            const double dz = attractor_xyz[3 * (size_t)i + 2] - attractor_xyz[3 * (size_t)j + 2];
            if (hypot(hypot(dx, dy), dz) < 1e-4) return QTAIM_ERR_ARG;
        }
    }
    qtaim_atom_result *basins = (qtaim_atom_result *)calloc((size_t)n_attractors, sizeof(*basins));
    qtaim_basin_report *reports = (qtaim_basin_report *)calloc((size_t)n_attractors, sizeof(*reports));
    if (!basins || !reports) { free(basins); free(reports); return QTAIM_ERR_NOMEM; }
    qtaim_density_basins_report summary;
    const int32_t status = qtaim_integrate_density_basins(ctx, wfn, NULL, n_theta, n_phi, tol_N, max_rays,
                                                          n_attractors, basins, reports, &summary);
    if (summary.n_attractors != n_attractors || summary.n_basins == 0) {
        free(basins); free(reports);
        return status == QTAIM_ERR_RANGE ? QTAIM_ERR_ARG : status;
    }
    const double *requested = &attractor_xyz[3 * (size_t)target];
    int32_t selected = -1;
    double closest = DBL_MAX;
    for (int32_t a = 0; a < summary.n_basins; ++a) {
        const int32_t nucleus = qtaim_nucleus_of_maximum(wfn, requested);
        if (nucleus >= 0 && basins[a].atom_index == nucleus) {
            selected = a;
            closest = 0.0;
            break;
        }
        const double d = hypot(hypot(basins[a].center[0] - requested[0], basins[a].center[1] - requested[1]),
                               basins[a].center[2] - requested[2]);
        if (d < closest) { closest = d; selected = a; }
    }
    if (selected < 0 || closest > 5e-3) {
        free(basins); free(reports);
        return QTAIM_ERR_ARG;
    }
    *atom_out = basins[selected];
    atom_out->atom_index = target;
    if (report_out) *report_out = reports[selected];
    free(basins); free(reports);
    return status;
}

static void qtaim_report_flat(const qtaim_basin_report *r, double *out9)
{
    out9[0] = r->radial_error_N;
    out9[1] = r->radial_error_L;
    out9[2] = r->radial_error_E;
    out9[3] = r->angular_error_N;
    out9[4] = r->angular_error_E;
    out9[5] = (double)r->n_rays;
    out9[6] = (double)r->n_points;
    out9[7] = (double)r->n_unconverged_panels;
    out9[8] = (double)r->converged;
}

static int32_t qtaim_integrate_attractor_basin_flat_impl(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_attractors,
    const double *attractor_xyz,
    int32_t target,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    double *atom_out14,
    double *report_out9,
    int32_t use_ray)
{
    if (!atom_out14 || !report_out9) return QTAIM_ERR_ARG;
    qtaim_atom_result ar;
    qtaim_basin_report r;
    const int32_t rc = use_ray
                           ? qtaim_integrate_attractor_basin_ray(ctx, wfn, n_attractors, attractor_xyz, target, n_theta,
                                                                 n_phi, tol_N, max_rays, &ar, &r)
                           : qtaim_integrate_attractor_basin(ctx, wfn, n_attractors, attractor_xyz, target, n_theta,
                                                             n_phi, tol_N, max_rays, &ar, &r);
    if (rc != QTAIM_OK) return rc;
    qtaim_atom_flat(&ar, atom_out14);
    qtaim_report_flat(&r, report_out9);
    return QTAIM_OK;
}

int32_t qtaim_integrate_attractor_basin_flat(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_attractors,
    const double *attractor_xyz,
    int32_t target,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    double *atom_out14,
    double *report_out9)
{
    return qtaim_integrate_attractor_basin_flat_impl(ctx, wfn, n_attractors, attractor_xyz, target, n_theta, n_phi,
                                                     tol_N, max_rays, atom_out14, report_out9, 0);
}

int32_t qtaim_integrate_attractor_basin_ray_flat(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_attractors,
    const double *attractor_xyz,
    int32_t target,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    double *atom_out14,
    double *report_out9)
{
    return qtaim_integrate_attractor_basin_flat_impl(ctx, wfn, n_attractors, attractor_xyz, target, n_theta, n_phi,
                                                     tol_N, max_rays, atom_out14, report_out9, 1);
}

int32_t qtaim_integrate_density_basins_flat(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    int64_t max_rays,
    int32_t max_basins,
    double *basins_out14,
    double *centers_out3,
    double *reports_out9,
    double *summary_out14)
{
    if (max_basins < 1 || !basins_out14 || !centers_out3 || !reports_out9 || !summary_out14) return QTAIM_ERR_ARG;
    qtaim_atom_result *ar = (qtaim_atom_result *)calloc((size_t)max_basins, sizeof(qtaim_atom_result));
    qtaim_basin_report *r = (qtaim_basin_report *)calloc((size_t)max_basins, sizeof(qtaim_basin_report));
    if (!ar || !r) {
        free(ar);
        free(r);
        return QTAIM_ERR_NOMEM;
    }
    qtaim_density_basins_report s;
    memset(&s, 0, sizeof(s));
    int32_t rc = qtaim_integrate_density_basins(ctx, wfn, NULL, n_theta, n_phi, tol_N, max_rays, max_basins, ar, r, &s);
    if (rc != QTAIM_ERR_ARG) {
        for (int32_t a = 0; a < s.n_basins; ++a) {
            qtaim_atom_flat(&ar[a], &basins_out14[14 * a]);
            memcpy(&centers_out3[3 * a], ar[a].center, 3 * sizeof(double));
            qtaim_report_flat(&r[a], &reports_out9[9 * a]);
        }
        double v[14] = {(double)s.status_flags, (double)s.n_attractors, (double)s.n_nuclear, (double)s.n_non_nuclear,
                        (double)s.n_basins, (double)s.n_nuclei_without_attractor, (double)s.n_nuclei_with_several,
                        (double)s.n_unconverged_basins, s.sum_N, s.n_electrons, s.closure_residual, s.sum_L,
                        s.max_abs_L, (double)s.search.status_flags};
        memcpy(summary_out14, v, sizeof(v));
    }
    free(ar);
    free(r);
    return rc;
}

int32_t qtaim_ray_basin_integrals(
    const qtaim_wfn *wfn,
    int32_t atom,
    const double *dir3,
    double tol_N,
    double tol_E,
    int32_t compute_iqa,
    double *out11)
{
    if (!wfn || !dir3 || !out11 || atom < 0 || atom >= wfn->n_atoms || !(tol_N > 0.0) || !(tol_E > 0.0)) {
        return QTAIM_ERR_ARG;
    }
    if (compute_iqa && wfn->pair_unavailable) return QTAIM_ERR_UNSUPPORTED;
    double len = dir3[0] * dir3[0] + dir3[1] * dir3[1] + dir3[2] * dir3[2];
    if (!(len > 0.0 && len < 1e12)) return QTAIM_ERR_ARG;
    double *att = (double *)malloc(4u * (size_t)wfn->n_atoms * sizeof(double));
    qtaim_wfn_field *u = (qtaim_wfn_field *)calloc(1, sizeof(qtaim_wfn_field));
    if (!att || !u) { free(att); free(u); return QTAIM_ERR_NOMEM; }
    qtaim_basin_field fd;
    int32_t rc = qtaim_wfn_basin_field(wfn, atom, compute_iqa, att, u, &fd);
    qtaim_ray_tol tol = {tol_N, tol_N < QTAIM_BASIN_TOL_L ? tol_N : QTAIM_BASIN_TOL_L, tol_E};
    qtaim_ray_accum a;
    memset(&a, 0, sizeof(a));
    if (rc == QTAIM_OK) {
        int32_t bad_balls = qtaim_basin_fit(wfn, &fd, att + 3 * wfn->n_atoms);
        if (bad_balls < 0) rc = bad_balls;
    }
    if (rc == QTAIM_OK) rc = qtaim_basin_integrate(NULL, wfn, &fd, NULL, 0.0, &tol, 0, 0, 0, dir3, &a, NULL);
    free(att);
    qtaim_wfn_field_free(u);
    if (rc != QTAIM_OK) return rc;
    out11[0] = a.N;
    out11[1] = a.dip[0]; out11[2] = a.dip[1]; out11[3] = a.dip[2];
    out11[4] = a.vol;
    out11[5] = a.G;
    out11[6] = a.K;
    out11[7] = a.V_IQA;
    out11[8] = a.err_N;
    out11[9] = a.err_L;
    out11[10] = a.err_V;
    return QTAIM_OK;
}

int32_t qtaim_ray_basin_source(
    qtaim_ctx *ctx,
    const qtaim_density_source *source,
    int32_t n_attractors,
    const double *attractor_xyz,
    int32_t target,
    const double *dir3,
    double tol_N,
    double *out11)
{
    if (!source || !source->eval || !attractor_xyz || !dir3 || !out11 || n_attractors < 1 || target < 0 ||
        target >= n_attractors || !(tol_N > 0.0) || source->n_scratch < 0) {
        return QTAIM_ERR_ARG;
    }
    double len = dir3[0] * dir3[0] + dir3[1] * dir3[1] + dir3[2] * dir3[2];
    if (!(len > 0.0 && len < 1e12)) return QTAIM_ERR_ARG;
    for (int32_t k = 0; k < 3 * n_attractors; ++k) {
        if (!(fabs(attractor_xyz[k]) <= 1e6)) return QTAIM_ERR_ARG;
    }
    double *att = (double *)malloc(4u * (size_t)n_attractors * sizeof(double));
    if (!att) return QTAIM_ERR_NOMEM;
    double *cap = att + 3 * n_attractors;
    for (int32_t k = 0; k < 3 * n_attractors; ++k) att[k] = attractor_xyz[k];
    for (int32_t a = 0; a < n_attractors; ++a) {
        double dmin = 1e30;
        for (int32_t b = 0; b < n_attractors; ++b) {
            if (a == b) continue;
            double dx = att[3 * a] - att[3 * b], dy = att[3 * a + 1] - att[3 * b + 1], dz = att[3 * a + 2] - att[3 * b + 2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < dmin) dmin = d;
        }
        double c = 0.12 * dmin;
        cap[a] = n_attractors < 2 ? 0.04 : (c < 0.008 ? 0.008 : (c > 0.04 ? 0.04 : c));
    }
    qtaim_guide_user su = {source};
    qtaim_basin_field fd;
    memset(&fd, 0, sizeof(fd));
    fd.user = &su;
    fd.n_scratch = source->n_scratch > 0 ? source->n_scratch : 1;
    fd.log_density = qtaim_source_log_density;
    fd.density = qtaim_source_density;
    fd.sample = qtaim_source_sample;
    fd.n_attr = n_attractors;
    fd.target = target;
    fd.attr_xyz = att;
    fd.attr_cap = cap;
    for (int q = 0; q < 3; ++q) fd.origin[q] = att[3 * target + q];
    fd.n_center = source->n_centers > 0 && source->center_xyz ? source->n_centers : 0;
    fd.center_xyz = fd.n_center ? source->center_xyz : NULL;
    int32_t rc = QTAIM_OK;
    int32_t bad_balls = qtaim_basin_fit(NULL, &fd, cap);
    if (bad_balls < 0) rc = bad_balls;
    qtaim_ray_tol tol = {tol_N, tol_N < QTAIM_BASIN_TOL_L ? tol_N : QTAIM_BASIN_TOL_L, 1.0};
    qtaim_ray_accum a;
    memset(&a, 0, sizeof(a));
    if (rc == QTAIM_OK) rc = qtaim_basin_integrate(ctx, NULL, &fd, NULL, 0.0, &tol, 0, 0, 0, dir3, &a, NULL);
    free(att);
    if (rc != QTAIM_OK) return rc;
    out11[0] = a.N;
    out11[1] = a.dip[0]; out11[2] = a.dip[1]; out11[3] = a.dip[2];
    out11[4] = a.vol;
    out11[5] = out11[6] = out11[7] = NAN; /* G, K and V_IQA need a wavefunction */
    out11[8] = a.err_N;
    out11[9] = out11[10] = NAN;
    return QTAIM_OK;
}

int32_t qtaim_integrate_atom_adaptive_flat(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t atom,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    double tol_E,
    int64_t max_rays,
    int32_t compute_iqa,
    double *atom_out14,
    double *report_out9)
{
    if (!atom_out14 || !report_out9) return QTAIM_ERR_ARG;
    qtaim_atom_result ar;
    qtaim_basin_report r;
    int32_t rc = qtaim_integrate_atom_adaptive(ctx, wfn, atom, n_theta, n_phi, tol_N, tol_E, max_rays, compute_iqa,
                                               &ar, &r);
    if (rc != QTAIM_OK) return rc;
    qtaim_atom_flat(&ar, atom_out14);
    qtaim_report_flat(&r, report_out9);
    return QTAIM_OK;
}

int32_t qtaim_integrate_basins_tol(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_theta,
    int32_t n_phi,
    double tol_N,
    double tol_L,
    int32_t compute_iqa,
    qtaim_atom_result *atoms_out,
    qtaim_basin_error *errors_out)
{
    if (!wfn || !atoms_out || n_theta < 2 || n_phi < 4 || !(tol_N > 0.0) || !(tol_L > 0.0)) return QTAIM_ERR_ARG;
    int32_t status = QTAIM_OK;
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        qtaim_basin_report r;
        int32_t rc = qtaim_integrate_atom_tol(ctx, wfn, a, n_theta, n_phi, tol_N, tol_L, QTAIM_BASIN_TOL_E,
                                              QTAIM_BASIN_MAX_RAYS, compute_iqa, &atoms_out[a], &r);
        if (rc != QTAIM_OK) return rc;
        if (errors_out) {
            errors_out[a].radial_error_N = r.radial_error_N;
            errors_out[a].radial_error_L = r.radial_error_L;
            errors_out[a].n_points = r.n_points;
            errors_out[a].n_unconverged_panels = r.n_unconverged_panels;
        }
        if (!r.converged) status = QTAIM_ERR_CONVERGE;
    }
    return status;
}

int32_t qtaim_integrate_basins(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t compute_iqa,
    qtaim_atom_result *atoms_out,
    double *delta_pair_out,
    double *summary_out)
{
    /* QTAIM_SYM_MAXIMAL: in 1.7.1 every atom is integrated, as in QTAIM_SYM_C1 */
    return qtaim_integrate_basins_sym(
        ctx, wfn, n_theta, n_phi, n_rad, compute_iqa,
        QTAIM_SYM_MAXIMAL, 1, atoms_out, NULL, delta_pair_out, summary_out);
}

int32_t qtaim_integrate_basins_flat(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t compute_iqa,
    double *atoms_flat_out,
    double *summary_out4)
{
    if (!wfn || !atoms_flat_out) return QTAIM_ERR_ARG;
    qtaim_atom_result *ar = (qtaim_atom_result *)calloc((size_t)wfn->n_atoms, sizeof(qtaim_atom_result));
    if (!ar) return QTAIM_ERR_NOMEM;
    int32_t rc = qtaim_integrate_basins(ctx, wfn, n_theta, n_phi, n_rad, compute_iqa, ar, NULL, summary_out4);
    if (rc == QTAIM_OK || rc == QTAIM_ERR_CONVERGE) {
        for (int32_t a = 0; a < wfn->n_atoms; ++a) qtaim_atom_flat(&ar[a], atoms_flat_out + 14 * a);
    }
    free(ar);
    return rc;
}
