/*
 * QTAIM.c — Stack 1 Core: Contexts, Parallel Pool, Solid Harmonics (s..i),
 *           Analytic Density/Kinetic Jets, Certified Critical Points,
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

qtaim_ctx *qtaim_ctx_create(int32_t backend, int32_t n_threads)
{
    if (backend < QTAIM_EXEC_SERIAL || backend > QTAIM_EXEC_CUSTOM) {
        return NULL;
    }
    qtaim_ctx *ctx = (qtaim_ctx *)calloc(1, sizeof(qtaim_ctx));
    if (!ctx) {
        return NULL;
    }
    int32_t nt = (n_threads <= 0) ? 4 : n_threads;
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
    return ctx;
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
    free(ctx);
}

typedef struct qtaim_ostask {
    qtaim_int      begin;
    qtaim_int      end;
    int32_t        tid;
    qtaim_range_fn fn;
    void          *arg;
} qtaim_ostask;

#if defined(_WIN32)
static unsigned __stdcall qtaim_win32_worker(void *p)
{
    qtaim_ostask *t = (qtaim_ostask *)p;
    if (t->end > t->begin) {
        t->fn(t->begin, t->end, t->tid, t->arg);
    }
    return 0;
}
#else
static void *qtaim_posix_worker(void *p)
{
    qtaim_ostask *t = (qtaim_ostask *)p;
    if (t->end > t->begin) {
        t->fn(t->begin, t->end, t->tid, t->arg);
    }
    return NULL;
}
#endif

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
#pragma omp parallel num_threads(nt)
        {
            int tid = omp_get_thread_num();
            int nteam = omp_get_num_threads();
            qtaim_int chunk = (n_items + nteam - 1) / nteam;
            qtaim_int b = (qtaim_int)tid * chunk;
            qtaim_int e = b + chunk;
            if (e > n_items) e = n_items;
            if (b < e) fn(b, e, (int32_t)tid, arg);
        }
        return;
    }
#endif

    if (backend == QTAIM_EXEC_OSTHREAD) {
        qtaim_ostask *tasks = (qtaim_ostask *)calloc((size_t)nt, sizeof(qtaim_ostask));
        if (!tasks) {
            fn(0, n_items, 0, arg);
            return;
        }
        qtaim_int chunk = (n_items + nt - 1) / nt;
        for (int32_t t = 0; t < nt; ++t) {
            qtaim_int b = (qtaim_int)t * chunk;
            qtaim_int e = b + chunk;
            if (e > n_items) e = n_items;
            tasks[t].begin = b;
            tasks[t].end = e;
            tasks[t].tid = t;
            tasks[t].fn = fn;
            tasks[t].arg = arg;
        }
#if defined(_WIN32)
        HANDLE *handles = (HANDLE *)calloc((size_t)(nt - 1), sizeof(HANDLE));
        int32_t spawned = 0;
        if (handles) {
            for (int32_t t = 1; t < nt; ++t) {
                uintptr_t h = _beginthreadex(NULL, 0, qtaim_win32_worker, &tasks[t], 0, NULL);
                if (h != 0) handles[spawned++] = (HANDLE)h;
                else qtaim_win32_worker(&tasks[t]);
            }
            qtaim_win32_worker(&tasks[0]);
            if (spawned > 0) {
                WaitForMultipleObjects((DWORD)spawned, handles, TRUE, INFINITE);
                for (int32_t j = 0; j < spawned; ++j) CloseHandle(handles[j]);
            }
            free(handles);
        } else {
            fn(0, n_items, 0, arg);
        }
#else
        pthread_t *th = (pthread_t *)calloc((size_t)(nt - 1), sizeof(pthread_t));
        int32_t *ok = (int32_t *)calloc((size_t)(nt - 1), sizeof(int32_t));
        if (th && ok) {
            for (int32_t t = 1; t < nt; ++t) {
                if (pthread_create(&th[t - 1], NULL, qtaim_posix_worker, &tasks[t]) == 0) ok[t - 1] = 1;
                else qtaim_posix_worker(&tasks[t]);
            }
            qtaim_posix_worker(&tasks[0]);
            for (int32_t t = 1; t < nt; ++t) {
                if (ok[t - 1]) pthread_join(th[t - 1], NULL);
            }
        } else {
            fn(0, n_items, 0, arg);
        }
        free(th);
        free(ok);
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

QTAIM_INTERNAL void qtaim_hermite_coulomb_R0(
    int L_top, double p, double X_PC, double Y_PC, double Z_PC, double *R0_out)
{
    double F[QTAIM_MAX_LPAIR + 3];
    double R2 = X_PC * X_PC + Y_PC * Y_PC + Z_PC * Z_PC;
    qtaim_boys_vec(L_top, p * R2, F);

    double Rz[QTAIM_MAX_LPAIR + 2][QTAIM_MAX_LPAIR + 2];
    double pref = QTAIM_TWO_PI / p;
    double m2p = 1.0;
    for (int n = 0; n <= L_top; ++n) {
        Rz[n][0] = pref * m2p * F[n];
        m2p *= (-2.0 * p);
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

QTAIM_INTERNAL void qtaim_md_1d_gen(
    int la, int lb, double p, double PA, double PB, double kab, double E[7][7][14])
{
    memset(E, 0, sizeof(double) * 7 * 7 * 14);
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
    int32_t cap = 64;
    qtaim_hermite_ctr *ctrs = (qtaim_hermite_ctr *)calloc((size_t)cap, sizeof(qtaim_hermite_ctr));
    if (!ctrs) return QTAIM_ERR_NOMEM;
    int32_t n_ctrs = 0;

    int32_t n_terms_all = wfn->ao_term_off[nao];
    for (int32_t ia = 0; ia < n_terms_all; ++ia) {
        const qtaim_prim_term *ta = &wfn->terms[ia];
        int la_tot = ta->exp_xyz[0] + ta->exp_xyz[1] + ta->exp_xyz[2];
        for (int32_t ib = ia; ib < n_terms_all; ++ib) {
            const qtaim_prim_term *tb = &wfn->terms[ib];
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

    int32_t nao = 0;
    int32_t total_terms = 0;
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
        for (int k = 0; k < nc; ++k) {
            total_terms += np * polys[k].n_terms;
        }
    }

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
    size_t max_modes = (size_t)n_occ * ((size_t)n_occ + 1) / 2;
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
            lams[m_idx] = -(double)shared;
            double *M = mats + (size_t)m_idx * nao * nao;
            for (size_t mu = 0; mu < nao; ++mu) {
                for (size_t nu = 0; nu < nao; ++nu) {
                    M[mu * nao + nu] = 0.5 * fac * (
                        wfn->no_C[(size_t)ia * nao + mu] * wfn->no_C[(size_t)ib * nao + nu] +
                        wfn->no_C[(size_t)ib * nao + mu] * wfn->no_C[(size_t)ia * nao + nu]);
                }
            }
            ++m_idx;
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
    wfn->xc_tier = QTAIM_XC_EXACT_2RDM;
    wfn->xc_trunc_residual = 0.0;
    const double *C_mo = ref_mo_C ? ref_mo_C : wfn->no_C;
    size_t nao = (size_t)wfn->nao;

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
    free(wfn);
}

/* -------------------------------------------------------------------------
 * 4. Analytic Density, Gradient, Hessian, Kinetic (G, K), & <EDF> Jets
 * ------------------------------------------------------------------------- */

static inline void qtaim_monom_jet1d(int k, double a, double x, double out[3])
{
    double e = exp(-a * x * x);
    double xk = (k == 0) ? 1.0 : pow(x, (double)k);
    double km1 = (k == 0) ? 0.0 : ((k == 1) ? 1.0 : (double)k * pow(x, (double)(k - 1)));
    double km2 = (k <= 1) ? 0.0 : ((k == 2) ? 2.0 : (double)(k * (k - 1)) * pow(x, (double)(k - 2)));
    out[0] = xk * e;
    out[1] = (km1 - 2.0 * a * x * xk) * e;
    out[2] = (km2 - 2.0 * a * (double)(2 * k + 1) * xk + 4.0 * a * a * x * x * xk) * e;
}

int32_t qtaim_eval_ao_jet(const qtaim_wfn *wfn, const double *xyz, int32_t deriv_order, double *ao_out)
{
    if (!wfn || !xyz || !ao_out || deriv_order < 0 || deriv_order > 2) {
        return QTAIM_ERR_ARG;
    }
    int32_t nao = wfn->nao;
    int n_comp = (deriv_order == 0) ? 1 : ((deriv_order == 1) ? 4 : 10);
    memset(ao_out, 0, (size_t)(n_comp * nao) * sizeof(double));

    double jx[3], jy[3], jz[3];
    for (int32_t mu = 0; mu < nao; ++mu) {
        double acc[10] = {0.0};
        for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
            const qtaim_prim_term *trm = &wfn->terms[it];
            qtaim_monom_jet1d(trm->exp_xyz[0], trm->alpha, xyz[0] - trm->center[0], jx);
            qtaim_monom_jet1d(trm->exp_xyz[1], trm->alpha, xyz[1] - trm->center[1], jy);
            qtaim_monom_jet1d(trm->exp_xyz[2], trm->alpha, xyz[2] - trm->center[2], jz);
            double wt = trm->weight;
            acc[0] += wt * jx[0] * jy[0] * jz[0];
            if (n_comp >= 4) {
                acc[1] += wt * jx[1] * jy[0] * jz[0];
                acc[2] += wt * jx[0] * jy[1] * jz[0];
                acc[3] += wt * jx[0] * jy[0] * jz[1];
            }
            if (n_comp >= 10) {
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
        if (fabs(occ) < 1e-16) continue;
        const double *ci = wfn->no_C + (size_t)i * (size_t)nao;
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

    /* Add <EDF> inner-shell core electron density terms when present (ECP core restoration) */
    if (wfn->n_edf > 0 && wfn->edf_terms) {
        double jx[3], jy[3], jz[3];
        for (int32_t k = 0; k < wfn->n_edf; ++k) {
            const qtaim_edf_term *et = &wfn->edf_terms[k];
            qtaim_monom_jet1d(et->exp_xyz[0], et->alpha, xyz[0] - et->center[0], jx);
            qtaim_monom_jet1d(et->exp_xyz[1], et->alpha, xyz[1] - et->center[1], jy);
            qtaim_monom_jet1d(et->exp_xyz[2], et->alpha, xyz[2] - et->center[2], jz);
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
} qtaim_dens_job;

static void qtaim_dens_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_dens_job *jb = (qtaim_dens_job *)arg;
    double *scratch = (double *)malloc((size_t)(10 * jb->wfn->nao) * sizeof(double));
    if (!scratch) return;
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
    qtaim_dens_job jb = {
        wfn, xyz_pts, deriv_order, need_kin,
        (need_kin && deriv_order < 2) ? 2 : deriv_order,
        rho_out, grad_out, hess_out, lap_out, G_out, K_out
    };
    qtaim_parallel_for(ctx, n_pts, qtaim_dens_worker, &jb);
    return QTAIM_OK;
}

/* -------------------------------------------------------------------------
 * 5. Small Jacobi Helper, Certified Critical Points, & 4D Sylvester Inertia
 * ------------------------------------------------------------------------- */

QTAIM_INTERNAL void qtaim_jacobi_sym(int n, const double *A_in, double *evals, double *evecs)
{
    double A[16] = {0.0};
    double V[16] = {0.0};
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            A[i * n + j] = 0.5 * (A_in[i * n + j] + A_in[j * n + i]);
            V[i * n + j] = (i == j) ? 1.0 : 0.0;
        }
    }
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
    for (int i = 0; i < n; ++i) evals[i] = A[i * n + i];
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

int32_t qtaim_refine_and_certify_cp(
    const qtaim_wfn *wfn, const double *seed_xyz, double krawczyk_box_halfwidth, qtaim_cp *cp_out)
{
    if (!wfn || !seed_xyz || !cp_out) return QTAIM_ERR_ARG;
    double *scratch = (double *)malloc((size_t)(10 * wfn->nao) * sizeof(double));
    if (!scratch) return QTAIM_ERR_NOMEM;

    double x[3] = {seed_xyz[0], seed_xyz[1], seed_xyz[2]};
    double rho = 0.0, g[3] = {0.0}, H[9] = {0.0}, invH[9] = {0.0};
    for (int it = 0; it < 35; ++it) {
        qtaim_eval_density_point_buf(wfn, x, 2, scratch, &rho, g, H, NULL, NULL, NULL);
        double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
        if (gn < 1e-13) break;
        if (qtaim_inv3x3(H, invH) != 0) break;
        double sx = invH[0] * g[0] + invH[1] * g[1] + invH[2] * g[2];
        double sy = invH[3] * g[0] + invH[4] * g[1] + invH[5] * g[2];
        double sz = invH[6] * g[0] + invH[7] * g[1] + invH[8] * g[2];
        double sn = sqrt(sx * sx + sy * sy + sz * sz);
        if (sn > 0.25) { double sc = 0.25 / sn; sx *= sc; sy *= sc; sz *= sc; }
        x[0] -= sx; x[1] -= sy; x[2] -= sz;
    }

    qtaim_eval_density_point_buf(wfn, x, 2, scratch, &rho, g, H, NULL, NULL, NULL);
    double eigs[3];
    qtaim_jacobi_sym(3, H, eigs, NULL);

    double max_eig = fabs(eigs[0]);
    if (fabs(eigs[1]) > max_eig) max_eig = fabs(eigs[1]);
    if (fabs(eigs[2]) > max_eig) max_eig = fabs(eigs[2]);
    double eig_cut = 1e-10 * ((max_eig > 0.0) ? max_eig : 1.0);

    int32_t rank = 0, sig = 0;
    for (int k = 0; k < 3; ++k) {
        if (fabs(eigs[k]) > eig_cut && max_eig > 1e-12) {
            ++rank;
            sig += (eigs[k] > 0.0) ? 1 : -1;
        }
    }
    int32_t ctype = QTAIM_CP_DEGENERATE;
    if (rank == 3) {
        if (sig == -3) ctype = QTAIM_CP_ATTRACTOR;
        else if (sig == -1) ctype = QTAIM_CP_BOND;
        else if (sig == 1)  ctype = QTAIM_CP_RING;
        else if (sig == 3)  ctype = QTAIM_CP_CAGE;
    }

    int32_t certified = 0;
    double k_rad = -1.0;
    double rad = (krawczyk_box_halfwidth > 0.0) ? krawczyk_box_halfwidth : 1e-4;
    if (rank == 3 && qtaim_inv3x3(H, invH) == 0) {
        double y0 = fabs(invH[0] * g[0] + invH[1] * g[1] + invH[2] * g[2]);
        double y1 = fabs(invH[3] * g[0] + invH[4] * g[1] + invH[5] * g[2]);
        double y2 = fabs(invH[6] * g[0] + invH[7] * g[1] + invH[8] * g[2]);
        double y_inf = (y0 > y1) ? ((y0 > y2) ? y0 : y2) : ((y1 > y2) ? y1 : y2);

        double max_norm = 0.0;
        double Hc[9];
        for (int ix = -1; ix <= 1; ++ix) {
            for (int iy = -1; iy <= 1; ++iy) {
                for (int iz = -1; iz <= 1; ++iz) {
                    double pt[3] = {x[0] + ix * rad, x[1] + iy * rad, x[2] + iz * rad};
                    qtaim_eval_density_point_buf(wfn, pt, 2, scratch, NULL, NULL, Hc, NULL, NULL, NULL);
                    double dH[9];
                    for (int m = 0; m < 9; ++m) dH[m] = Hc[m] - H[m];
                    for (int r = 0; r < 3; ++r) {
                        double rsum = 0.0;
                        for (int c = 0; c < 3; ++c) {
                            double entry = 0.0;
                            for (int q = 0; q < 3; ++q) entry += invH[3 * r + q] * dH[3 * q + c];
                            rsum += fabs(entry);
                        }
                        if (rsum > max_norm) max_norm = rsum;
                    }
                }
            }
        }
        k_rad = y_inf + 1.25 * max_norm * rad;
        if (k_rad < rad && 1.25 * max_norm < 1.0 && rho > 1e-12) certified = 1;
    }

    free(scratch);
    cp_out->xyz[0] = x[0]; cp_out->xyz[1] = x[1]; cp_out->xyz[2] = x[2];
    cp_out->rho = rho;
    cp_out->grad_norm = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
    cp_out->hess_eig[0] = eigs[0]; cp_out->hess_eig[1] = eigs[1]; cp_out->hess_eig[2] = eigs[2];
    cp_out->laplacian = eigs[0] + eigs[1] + eigs[2];
    cp_out->krawczyk_radius = k_rad;
    cp_out->rank = rank;
    cp_out->signature = sig;
    cp_out->type = ctype;
    cp_out->certified = certified;
    return QTAIM_OK;
}

int32_t qtaim_certify_cp_flat(
    const qtaim_wfn *wfn, const double *seed_xyz, double krawczyk_box_halfwidth, double *out_buf14)
{
    if (!out_buf14) return QTAIM_ERR_ARG;
    qtaim_cp cp;
    int32_t rc = qtaim_refine_and_certify_cp(wfn, seed_xyz, krawczyk_box_halfwidth, &cp);
    if (rc != QTAIM_OK) return rc;
    out_buf14[0]  = cp.xyz[0];
    out_buf14[1]  = cp.xyz[1];
    out_buf14[2]  = cp.xyz[2];
    out_buf14[3]  = cp.rho;
    out_buf14[4]  = cp.grad_norm;
    out_buf14[5]  = cp.hess_eig[0];
    out_buf14[6]  = cp.hess_eig[1];
    out_buf14[7]  = cp.hess_eig[2];
    out_buf14[8]  = cp.laplacian;
    out_buf14[9]  = cp.krawczyk_radius;
    out_buf14[10] = (double)cp.rank;
    out_buf14[11] = (double)cp.signature;
    out_buf14[12] = (double)cp.type;
    out_buf14[13] = (double)cp.certified;
    return QTAIM_OK;
}

int32_t qtaim_find_critical_points(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t max_cps,
    qtaim_cp *cps_out,
    int32_t *counts_nbrc_out,
    int32_t *euler_out)
{
    (void)ctx;
    if (!wfn || max_cps <= 0 || !cps_out) return QTAIM_ERR_ARG;
    int32_t n_found = 0;
    int32_t n_seeds = wfn->n_atoms + (wfn->n_atoms * (wfn->n_atoms - 1)) / 2 * 5 + 1;
    double *seeds = (double *)calloc((size_t)(n_seeds * 3), sizeof(double));
    if (!seeds) return QTAIM_ERR_NOMEM;

    int32_t ns = 0;
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        seeds[3 * ns + 0] = wfn->atom_xyz[3 * a + 0];
        seeds[3 * ns + 1] = wfn->atom_xyz[3 * a + 1];
        seeds[3 * ns + 2] = wfn->atom_xyz[3 * a + 2];
        ++ns;
    }
    static const double fracs[5] = {0.25, 0.38, 0.50, 0.62, 0.75};
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        for (int32_t b = a + 1; b < wfn->n_atoms; ++b) {
            for (int f = 0; f < 5; ++f) {
                double t = fracs[f];
                seeds[3 * ns + 0] = (1.0 - t) * wfn->atom_xyz[3 * a + 0] + t * wfn->atom_xyz[3 * b + 0];
                seeds[3 * ns + 1] = (1.0 - t) * wfn->atom_xyz[3 * a + 1] + t * wfn->atom_xyz[3 * b + 1];
                seeds[3 * ns + 2] = (1.0 - t) * wfn->atom_xyz[3 * a + 2] + t * wfn->atom_xyz[3 * b + 2];
                ++ns;
            }
        }
    }
    if (wfn->n_atoms >= 3) {
        for (int32_t a = 0; a < wfn->n_atoms; ++a) {
            seeds[3 * ns + 0] += wfn->atom_xyz[3 * a + 0] / (double)wfn->n_atoms;
            seeds[3 * ns + 1] += wfn->atom_xyz[3 * a + 1] / (double)wfn->n_atoms;
            seeds[3 * ns + 2] += wfn->atom_xyz[3 * a + 2] / (double)wfn->n_atoms;
        }
        ++ns;
    }

    for (int32_t is = 0; is < ns && n_found < max_cps; ++is) {
        qtaim_cp cand;
        if (qtaim_refine_and_certify_cp(wfn, &seeds[3 * is], 1e-4, &cand) != QTAIM_OK) continue;
        if (cand.grad_norm > 1e-9 || cand.rho < 1e-10 || cand.rank < 3) continue;
        int dup = 0;
        for (int32_t j = 0; j < n_found; ++j) {
            double dx = cand.xyz[0] - cps_out[j].xyz[0];
            double dy = cand.xyz[1] - cps_out[j].xyz[1];
            double dz = cand.xyz[2] - cps_out[j].xyz[2];
            if (dx * dx + dy * dy + dz * dz < 1e-6) { dup = 1; break; }
        }
        if (!dup) cps_out[n_found++] = cand;
    }
    free(seeds);

    int32_t nbrc[4] = {0, 0, 0, 0};
    for (int32_t j = 0; j < n_found; ++j) {
        if (cps_out[j].type >= QTAIM_CP_ATTRACTOR && cps_out[j].type <= QTAIM_CP_CAGE) {
            nbrc[cps_out[j].type - 1] += 1;
        }
    }
    if (counts_nbrc_out) memcpy(counts_nbrc_out, nbrc, 4 * sizeof(int32_t));
    if (euler_out) *euler_out = nbrc[0] - nbrc[1] + nbrc[2] - nbrc[3];
    return n_found;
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

int32_t qtaim_spacetime_sylvester_4d(
    const double *hess4x4_rowmajor, double eig_tol, int32_t *rank_sig_out)
{
    if (!hess4x4_rowmajor || !rank_sig_out) return QTAIM_ERR_ARG;
    double eigs[4];
    qtaim_jacobi_sym(4, hess4x4_rowmajor, eigs, NULL);
    double s_max = 0.0;
    for (int k = 0; k < 4; ++k) if (fabs(eigs[k]) > s_max) s_max = fabs(eigs[k]);
    double tol = ((eig_tol > 0.0) ? eig_tol : 1e-10) * ((s_max > 0.0) ? s_max : 1.0);
    int32_t n_pos = 0, n_neg = 0;
    if (s_max > 0.0) {
        for (int k = 0; k < 4; ++k) {
            if (eigs[k] > tol) ++n_pos;
            else if (eigs[k] < -tol) ++n_neg;
        }
    }
    rank_sig_out[0] = n_pos + n_neg;
    rank_sig_out[1] = n_pos - n_neg;
    return QTAIM_OK;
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
} qtaim_maxwell_job;

static void qtaim_maxwell_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_maxwell_job *jb = (qtaim_maxwell_job *)arg;
    double *mscratch = (double *)malloc((size_t)(4 * (1 + jb->wfn->n_xc_modes)) * sizeof(double));
    if (!mscratch) return;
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
    return QTAIM_OK;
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

/* Locate true (3,-3) electron-density attractors (accounting for inward proton shifts in X-H bonds)
 * with mirror-plane bit-symmetrization and bond-adaptive capture radii. */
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
        if (leash > 0.25) leash = 0.25;
        if (leash < 0.005) leash = 0.005;

        double cur[3] = {nuc[0], nuc[1], nuc[2]};
        double rho_c = 0.0, g[3] = {0.0};
        qtaim_eval_density_point_buf(wfn, cur, 1, scratch, &rho_c, g, NULL, NULL, NULL, NULL);
        double h = (0.25 * leash < 0.015) ? (0.25 * leash) : 0.015;
        for (int it = 0; it < 120; ++it) {
            double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
            if (gn < 1e-12 || h < 1e-6) break;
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

    /* Enforce exact mirror-plane symmetry on partner attractors (Principle 1: Sym == C1) */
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
        if (r_cap > 0.04) r_cap = 0.04;
        if (r_cap < 0.008) r_cap = 0.008;
        att_cap[a] = r_cap;
    }

    free(scratch);
}

static inline int qtaim_crossed_any_mirror(const qtaim_wfn *wfn, const double pt_in[3], const double cand[3])
{
    for (int32_t im = 0; im < wfn->n_mirror_planes; ++im) {
        const double *nm = wfn->mirror_normals[im];
        double s0 = (pt_in[0] - wfn->mirror_cbar[0]) * nm[0]
                  + (pt_in[1] - wfn->mirror_cbar[1]) * nm[1]
                  + (pt_in[2] - wfn->mirror_cbar[2]) * nm[2];
        if (fabs(s0) > 1e-13) {
            double sc = (cand[0] - wfn->mirror_cbar[0]) * nm[0]
                      + (cand[1] - wfn->mirror_cbar[1]) * nm[1]
                      + (cand[2] - wfn->mirror_cbar[2]) * nm[2];
            if (s0 * sc <= 0.0) return 1;
        }
    }
    return 0;
}

/* ln(rho) and grad(rho)/rho, finite far into the vacuum where rho itself underflows: every Gaussian is
 * evaluated with the factor exp(+shift), shift = the smallest alpha |r - A|^2 of any primitive, which cancels in
 * the ratio and is subtracted from the logarithm. Returns 0 where the density vanishes (a node). */
static int qtaim_eval_logdensity(const qtaim_wfn *wfn, const double *x, double *scratch, double *ln_rho, double g[3])
{
    int32_t nao = wfn->nao;
    double shift = 1e300;
    for (int32_t it = 0; it < wfn->ao_term_off[nao]; ++it) {
        const qtaim_prim_term *t = &wfn->terms[it];
        double dx = x[0] - t->center[0], dy = x[1] - t->center[1], dz = x[2] - t->center[2];
        double e = t->alpha * (dx * dx + dy * dy + dz * dz);
        if (e < shift) shift = e;
    }
    memset(scratch, 0, (size_t)(4 * nao) * sizeof(double));
    for (int32_t mu = 0; mu < nao; ++mu) {
        for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
            const qtaim_prim_term *t = &wfn->terms[it];
            double d[3] = {x[0] - t->center[0], x[1] - t->center[1], x[2] - t->center[2]};
            double ex = t->alpha * (d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) - shift;
            if (ex > 700.0) continue;
            double v[3], dv[3], e = t->weight * exp(-ex);
            for (int k = 0; k < 3; ++k) {
                int n = t->exp_xyz[k];
                double pm = 1.0;
                for (int i = 1; i < n; ++i) pm *= d[k];
                v[k] = n ? pm * d[k] : 1.0;
                dv[k] = (n ? (double)n * pm : 0.0) - 2.0 * t->alpha * d[k] * v[k];
            }
            scratch[mu] += e * v[0] * v[1] * v[2];
            scratch[nao + mu] += e * dv[0] * v[1] * v[2];
            scratch[2 * nao + mu] += e * v[0] * dv[1] * v[2];
            scratch[3 * nao + mu] += e * v[0] * v[1] * dv[2];
        }
    }
    double rho = 0.0, gx = 0.0, gy = 0.0, gz = 0.0;
    for (int32_t i = 0; i < wfn->n_no; ++i) {
        double occ = wfn->no_occ[i];
        if (fabs(occ) < 1e-16) continue;
        const double *ci = wfn->no_C + (size_t)i * (size_t)nao;
        double p0 = 0.0, px = 0.0, py = 0.0, pz = 0.0;
        for (int32_t mu = 0; mu < nao; ++mu) {
            p0 += ci[mu] * scratch[mu];
            px += ci[mu] * scratch[nao + mu];
            py += ci[mu] * scratch[2 * nao + mu];
            pz += ci[mu] * scratch[3 * nao + mu];
        }
        rho += occ * p0 * p0;
        gx += 2.0 * occ * p0 * px;
        gy += 2.0 * occ * p0 * py;
        gz += 2.0 * occ * p0 * pz;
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

/* Adaptive 3rd-order Bogacki-Shampine RK23 (FSAL) steepest-ascent basin owner
 * with embedded 2nd-order curvature/lateral error control, Pin(4,4) mirror guards,
 * and scale-proportional vacuum tail acceleration. */
QTAIM_INTERNAL int32_t qtaim_basin_owner(
    const qtaim_wfn *wfn,
    const double *att_xyz,
    const double *att_cap,
    const double pt_in[3],
    double lat_tol,
    double *ao_scratch)
{
    if (wfn->n_atoms <= 1) return 0;
    double cur[3] = {pt_in[0], pt_in[1], pt_in[2]};
    double rho_cur = 0.0, g1[3] = {0.0}; /* ln(rho), grad(rho)/rho */
    qtaim_eval_logdensity(wfn, cur, ao_scratch, &rho_cur, g1);

    /* Start cautiously near probed IAS points; grow smoothly in straight funnels */
    double h = 0.035;

    for (int step = 0; step < 6000; ++step) {
        double d1 = 1e30;
        int32_t min_a = 0;
        for (int32_t a = 0; a < wfn->n_atoms; ++a) {
            double dx = cur[0] - att_xyz[3 * a + 0];
            double dy = cur[1] - att_xyz[3 * a + 1];
            double dz = cur[2] - att_xyz[3 * a + 2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < d1) { d1 = d; min_a = a; }
        }
        if (d1 < att_cap[min_a]) return min_a;

        double gn1 = sqrt(g1[0] * g1[0] + g1[1] * g1[1] + g1[2] * g1[2]);
        if (gn1 < 1e-14) return min_a;
        double k1[3] = {g1[0] / gn1, g1[1] / gn1, g1[2] / gn1};

        double h_max = (d1 > 4.0)
            ? 0.18 * d1
            : ((0.35 * d1 < 0.22) ? (0.35 * d1) : 0.22);
        double step_tol = (d1 > 4.0) ? (lat_tol * 0.25 * d1) : lat_tol;
        double sl = (h < h_max) ? h : h_max;

        int accepted = 0;
        for (int bt = 0; bt < 24; ++bt) {
            double p2[3] = {cur[0] + 0.5 * sl * k1[0], cur[1] + 0.5 * sl * k1[1], cur[2] + 0.5 * sl * k1[2]};
            if (qtaim_crossed_any_mirror(wfn, pt_in, p2) && sl > 1e-6) {
                sl *= 0.45; h = sl; continue;
            }
            double g2[3] = {0.0};
            double ln_p2;
            qtaim_eval_logdensity(wfn, p2, ao_scratch, &ln_p2, g2);
            double gn2 = sqrt(g2[0] * g2[0] + g2[1] * g2[1] + g2[2] * g2[2]);
            if ((gn2 < 1e-14 || (g2[0] * k1[0] + g2[1] * k1[1] + g2[2] * k1[2]) < 0.25 * gn2) && sl > 1e-4) {
                sl *= 0.45; h = sl; continue;
            }
            double k2[3] = {
                (gn2 > 1e-14) ? (g2[0] / gn2) : k1[0],
                (gn2 > 1e-14) ? (g2[1] / gn2) : k1[1],
                (gn2 > 1e-14) ? (g2[2] / gn2) : k1[2]
            };

            double p3[3] = {cur[0] + 0.75 * sl * k2[0], cur[1] + 0.75 * sl * k2[1], cur[2] + 0.75 * sl * k2[2]};
            if (qtaim_crossed_any_mirror(wfn, pt_in, p3) && sl > 1e-6) {
                sl *= 0.45; h = sl; continue;
            }
            double g3[3] = {0.0};
            double ln_p3;
            qtaim_eval_logdensity(wfn, p3, ao_scratch, &ln_p3, g3);
            double gn3 = sqrt(g3[0] * g3[0] + g3[1] * g3[1] + g3[2] * g3[2]);
            double k3[3] = {
                (gn3 > 1e-14) ? (g3[0] / gn3) : k2[0],
                (gn3 > 1e-14) ? (g3[1] / gn3) : k2[1],
                (gn3 > 1e-14) ? (g3[2] / gn3) : k2[2]
            };

            double dx = (2.0 * k1[0] + 3.0 * k2[0] + 4.0 * k3[0]) / 9.0;
            double dy = (2.0 * k1[1] + 3.0 * k2[1] + 4.0 * k3[1]) / 9.0;
            double dz = (2.0 * k1[2] + 3.0 * k2[2] + 4.0 * k3[2]) / 9.0;
            double cand[3] = {cur[0] + sl * dx, cur[1] + sl * dy, cur[2] + sl * dz};
            if (qtaim_crossed_any_mirror(wfn, pt_in, cand)) {
                sl *= 0.45; h = sl; continue;
            }

            double rho_cand = 0.0, g4[3] = {0.0};
            qtaim_eval_logdensity(wfn, cand, ao_scratch, &rho_cand, g4);
            double gn4 = sqrt(g4[0] * g4[0] + g4[1] * g4[1] + g4[2] * g4[2]);
            double k4[3] = {
                (gn4 > 1e-14) ? (g4[0] / gn4) : k3[0],
                (gn4 > 1e-14) ? (g4[1] / gn4) : k3[1],
                (gn4 > 1e-14) ? (g4[2] / gn4) : k3[2]
            };

            double ex = sl * (-5.0 * k1[0] + 6.0 * k2[0] + 8.0 * k3[0] - 9.0 * k4[0]) / 72.0;
            double ey = sl * (-5.0 * k1[1] + 6.0 * k2[1] + 8.0 * k3[1] - 9.0 * k4[1]) / 72.0;
            double ez = sl * (-5.0 * k1[2] + 6.0 * k2[2] + 8.0 * k3[2] - 9.0 * k4[2]) / 72.0;
            double err = sqrt(ex * ex + ey * ey + ez * ez);

            double g_proj = g4[0] * dx + g4[1] * dy + g4[2] * dz;
            int mono_ok = rho_cand > rho_cur; /* rho_cur, rho_cand are ln(rho) */
            if (mono_ok && g_proj >= 0.0 && (err <= step_tol || sl <= 1e-4)) {
                cur[0] = cand[0]; cur[1] = cand[1]; cur[2] = cand[2];
                rho_cur = rho_cand;
                g1[0] = g4[0]; g1[1] = g4[1]; g1[2] = g4[2];
                if (err < 1e-12) {
                    h = (sl * 2.2 < h_max) ? (sl * 2.2) : h_max;
                } else {
                    double fac = 0.88 * cbrt(step_tol / err);
                    if (fac < 0.8) fac = 0.8;
                    if (fac > 2.2) fac = 2.2;
                    h = (sl * fac < h_max) ? (sl * fac) : h_max;
                }
                accepted = 1;
                break;
            }
            if (err > step_tol && sl > 1e-4) {
                double fac = 0.85 * cbrt(step_tol / err);
                if (fac < 0.25) fac = 0.25;
                if (fac > 0.70) fac = 0.70;
                sl *= fac;
                h = sl;
                continue;
            }
            if (sl <= 2e-4) {
                double ce[3] = {cur[0] + 0.5 * sl * k1[0], cur[1] + 0.5 * sl * k1[1], cur[2] + 0.5 * sl * k1[2]};
                if (!qtaim_crossed_any_mirror(wfn, pt_in, ce)) {
                    double rce = 0.0, gce[3] = {0.0};
                    qtaim_eval_logdensity(wfn, ce, ao_scratch, &rce, gce);
                    if (rce > rho_cur) {
                        cur[0] = ce[0]; cur[1] = ce[1]; cur[2] = ce[2];
                        rho_cur = rce;
                        g1[0] = gce[0]; g1[1] = gce[1]; g1[2] = gce[2];
                        h = 0.5 * sl;
                        accepted = 1;
                        break;
                    }
                }
            }
            sl *= 0.5;
            h = sl;
        }
        if (!accepted) return min_a;
    }

    double min_d = 1e30;
    int32_t min_a = 0;
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        double dx = cur[0] - att_xyz[3 * a + 0];
        double dy = cur[1] - att_xyz[3 * a + 1];
        double dz = cur[2] - att_xyz[3 * a + 2];
        double d = dx * dx + dy * dy + dz * dz;
        if (d < min_d) { min_d = d; min_a = a; }
    }
    return min_a;
}

/* ---- all segments of one ray that lie in the basin of its nucleus ----
 * Ownership is probed outwards (0.3 bohr steps to 8 bohr, then geometric with ratio 1.3 up to QTAIM_RAY_FAR) and
 * every change is bisected. A ray that is still inside at the last probe is inside to infinity: that far out the
 * steepest-ascent partition depends on the direction only. Without IQA, probing stops beyond 4 bohr once the density
 * falls below QTAIM_RAY_EMPTY. A segment shorter than the probe spacing can be missed. */
#define QTAIM_RAY_FAR      1e4
#define QTAIM_RAY_NSEG     16
#define QTAIM_RAY_EMPTY    1e-10
#define QTAIM_BOUNDARY_TOL 3e-7 /* lateral error of one ascent step that places a surface crossing, bohr */
#define QTAIM_PROBE_TOL    1.2e-4 /* the same, for probes and brackets wider than 0.02 bohr */

static int qtaim_ray_inside(const qtaim_wfn *wfn, const double *att_xyz, const double *att_cap, int32_t a_idx,
                            const double dir[3], double r, double lat_tol, double *ao_scratch)
{
    const double *ctr = &wfn->atom_xyz[3 * a_idx];
    double pt[3] = {ctr[0] + r * dir[0], ctr[1] + r * dir[1], ctr[2] + r * dir[2]};
    return qtaim_basin_owner(wfn, att_xyz, att_cap, pt, lat_tol, ao_scratch) == a_idx;
}

/* seg[2 k], seg[2 k + 1]: start and end of segment k; an end < 0 means infinity. Returns the number of segments. */
static int qtaim_ray_segments(const qtaim_wfn *wfn, const double *att_xyz, const double *att_cap, int32_t a_idx,
                              const double dir[3], int32_t compute_iqa, double *ao_scratch, double *seg, int *overflow)
{
    seg[0] = 0.0;
    seg[1] = -1.0;
    *overflow = 0;
    if (wfn->n_atoms <= 1) return 1;
    double prev = (0.5 * att_cap[a_idx] < 0.04) ? (0.5 * att_cap[a_idx]) : 0.04;
    int inside = 1, n = 0;
    double r = 0.12;
    while (prev < QTAIM_RAY_FAR) {
        if (r > QTAIM_RAY_FAR) r = QTAIM_RAY_FAR;
        if (!compute_iqa && r > 4.0) {
            /* without the field energy only the density matters: ownership of the empty tail is not probed */
            const double *ctr = &wfn->atom_xyz[3 * a_idx];
            double pt[3] = {ctr[0] + r * dir[0], ctr[1] + r * dir[1], ctr[2] + r * dir[2]}, rho = 0.0;
            qtaim_eval_density_point_buf(wfn, pt, 0, ao_scratch, &rho, NULL, NULL, NULL, NULL, NULL);
            if (rho < QTAIM_RAY_EMPTY) break;
        }
        int now = qtaim_ray_inside(wfn, att_xyz, att_cap, a_idx, dir, r, QTAIM_PROBE_TOL, ao_scratch);
        if (now != inside) {
            double lo = prev, hi = r;
            for (int it = 0; it < 40 && hi - lo > 2e-6 * (1.0 + lo * lo / 16.0); ++it) {
                double mid = 0.5 * (lo + hi);
                double tol = (hi - lo > 0.02) ? QTAIM_PROBE_TOL : QTAIM_BOUNDARY_TOL;
                if (qtaim_ray_inside(wfn, att_xyz, att_cap, a_idx, dir, mid, tol, ao_scratch) == inside) lo = mid;
                else hi = mid;
            }
            double edge = 0.5 * (lo + hi);
            if (inside) {
                seg[2 * n + 1] = edge;
                ++n;
            } else if (n < QTAIM_RAY_NSEG) {
                seg[2 * n] = edge;
                seg[2 * n + 1] = -1.0;
            } else {
                *overflow = 1;
                return n;
            }
            inside = now;
        }
        prev = r;
        r = (r < 0.3) ? 0.3 : ((r < 8.0) ? r + 0.3 : r * 1.3);
    }
    return inside ? n + 1 : n;
}

typedef struct qtaim_ray_accum {
    double N;
    double dip[3];
    double vol;
    double G;
    double K;
    double V_IQA;
    double err_N;      /* radial error estimates: sum of |Kronrod - Gauss| over accepted panels */
    double err_L;
    double err_V;
    int64_t n_points;
    int32_t n_unconverged;
} qtaim_ray_accum;

typedef struct qtaim_basin_job {
    const qtaim_wfn *wfn;
    int32_t          a_idx;
    int32_t          n_theta;
    int32_t          n_phi;
    int32_t          compute_iqa;
    const double    *att_xyz;
    const double    *att_cap;
    const double    *x_th;
    const double    *w_th;
    double           tol_N;  /* requested radial tolerance of one atom: electrons */
    double           tol_L;  /* and hartree for the Lagrangian int (K - G) */
    double           tol_E;  /* and hartree for G + V_IQA */
    int              idx_xp1[560];
    int              idx_yp1[560];
    int              idx_zp1[560];
    qtaim_ray_accum *ray_out;
} qtaim_basin_job;

/* ---- composite adaptive radial quadrature of one ray (Gauss-Kronrod 7/15) ----
 * Panels: logarithmic in r from QTAIM_RAY_RMIN to 2/Z (the nuclear core, break points scaled by 1/Z), linear
 * above (logarithmic again beyond 7 bohr), and for an unbounded segment a last panel r = r0 + s v/(1 - v) with
 * s = max(2, r0), which maps the algebraic r^-4 tail of the IQA field energy onto a smooth integrand. A panel is
 * bisected until the Kronrod and Gauss values of the population, of the Lagrangian int (K - G) and, with IQA, of
 * G + V_IQA agree to its share of the tolerance. */
#define QTAIM_RAY_RMIN  1e-8
#define QTAIM_RAY_DEPTH 14

/* default tolerances per atom of the entry points that take none */
#define QTAIM_BASIN_TOL_N 5e-5
#define QTAIM_BASIN_TOL_L 1e-5
#define QTAIM_BASIN_TOL_E 3e-3
#define QTAIM_BASIN_MAX_RAYS 400000

typedef struct qtaim_rpanel {
    double  a, b;
    double  r0;       /* offset of the unbounded map */
    int32_t kind;     /* 0: variable ln r, 1: r, 2: unbounded */
    int32_t depth;
} qtaim_rpanel;

static void qtaim_ray_panel(const qtaim_basin_job *jb, const double *ctr, const double *dir, const qtaim_rpanel *pn,
                            double *ao_scratch, double *m_scratch, qtaim_ray_accum *k_out, double *dN, double *dL,
                            double *dV)
{
    static const double xk[8] = {0.991455371120812639206854697526329, 0.949107912342758524526189684047851,
                                 0.864864423359769072789712788640926, 0.741531185599394439863864773280788,
                                 0.586087235467691130294144845693013, 0.405845151377397166906606412076961,
                                 0.207784955007898467600689403773245, 0.000000000000000000000000000000000};
    static const double wk[8] = {0.022935322010529224963732008058970, 0.063092092629978553290700663189204,
                                 0.104790010322250183839876322541518, 0.140653259715525918745189590510238,
                                 0.169004726639267902826583426598550, 0.190350578064785409913256402421014,
                                 0.204432940075298892414161999234649, 0.209482141084727828012999174891714};
    static const double wg[4] = {0.129484966168869693270611432679082, 0.279705391489276667901467771423780,
                                 0.381830050505118944950369775488975, 0.417959183673469387755102040816327};
    qtaim_ray_accum acc;
    memset(&acc, 0, sizeof(acc));
    double gN = 0.0, gL = 0.0, gE = 0.0, mid = 0.5 * (pn->a + pn->b), half = 0.5 * (pn->b - pn->a);
    for (int i = 0; i < 15; ++i) {
        int m = i < 8 ? i : 14 - i;
        double v = mid + (i < 8 ? -half : half) * xk[m];
        double rv, drdv;
        if (pn->kind == 0) {
            rv = exp(v);
            drdv = rv;
        } else if (pn->kind == 1) {
            rv = v;
            drdv = 1.0;
        } else {
            double om = 1.0 - v;
            double sc = pn->r0 > 2.0 ? pn->r0 : 2.0;
            rv = pn->r0 + sc * v / om;
            drdv = sc / (om * om);
        }
        if (!(rv < 1e12)) continue;
        double pt[3] = {ctr[0] + rv * dir[0], ctr[1] + rv * dir[1], ctr[2] + rv * dir[2]};
        double jac = half * drdv * rv * rv;
        double w = wk[m] * jac;
        double rho_v = 0.0, g_v = 0.0, k_v = 0.0;
        qtaim_eval_density_point_buf(jb->wfn, pt, 2, ao_scratch, &rho_v, NULL, NULL, NULL, &g_v, &k_v);
        acc.N += w * rho_v;
        acc.dip[0] -= w * (rv * dir[0]) * rho_v;
        acc.dip[1] -= w * (rv * dir[1]) * rho_v;
        acc.dip[2] -= w * (rv * dir[2]) * rho_v;
        if (rho_v >= 0.001) acc.vol += w;
        acc.G += w * g_v;
        acc.K += w * k_v;
        double u_iqa = 0.0;
        if (jb->compute_iqa) {
            qtaim_eval_maxwell_point(
                jb->wfn, pt, jb->a_idx, jb->idx_xp1, jb->idx_yp1, jb->idx_zp1,
                m_scratch, NULL, NULL, NULL, NULL, &u_iqa);
            acc.V_IQA += w * u_iqa;
        }
        if (m % 2 == 1) { /* the embedded 7-point Gauss rule */
            double q = wg[m / 2] * jac;
            gN += q * rho_v;
            gL += q * (k_v - g_v);
            if (jb->compute_iqa) gE += q * (g_v + u_iqa);
        }
    }
    acc.n_points = 15;
    *dN = fabs(acc.N - gN);
    *dL = fabs((acc.K - acc.G) - gL);
    *dV = jb->compute_iqa ? fabs((acc.G + acc.V_IQA) - gE) : 0.0;
    *k_out = acc;
}

static void qtaim_ray_accum_add(qtaim_ray_accum *t, const qtaim_ray_accum *k, double w)
{
    t->N += w * k->N;
    for (int q = 0; q < 3; ++q) t->dip[q] += w * k->dip[q];
    t->vol += w * k->vol;
    t->G += w * k->G;
    t->K += w * k->K;
    t->V_IQA += w * k->V_IQA;
    t->err_N += fabs(w) * k->err_N;
    t->err_L += fabs(w) * k->err_L;
    t->err_V += fabs(w) * k->err_V;
    t->n_points += k->n_points;
    t->n_unconverged += k->n_unconverged;
}

/* adds the integrals over [r0, r1] of one ray to tot (r1 < 0: to infinity) */
static void qtaim_ray_radial(const qtaim_basin_job *jb, const double *ctr, const double *dir, double r0, double r1,
                             double *ao_scratch, double *m_scratch, qtaim_ray_accum *tot)
{
    double Z = jb->wfn->atomic_Z[jb->a_idx];
    if (!(Z > 1.0)) Z = 1.0;
    double r_end = r1 < 0.0 ? 1e300 : r1;
    qtaim_rpanel stack[16];
    int n0 = 0;
    const double brk[9] = {1e-3 / Z, 1e-2 / Z, 0.1 / Z, 0.5 / Z, 2.0 / Z, 8.0 / Z < 1.5 ? 8.0 / Z : 1.5, 1.5, 3.5, 7.0};
    double lo = r0 > QTAIM_RAY_RMIN ? r0 : QTAIM_RAY_RMIN;
    for (int i = 0; i < 9 && lo < r_end; ++i) {
        double hi = brk[i] > r_end ? r_end : brk[i];
        if (hi > lo) {
            qtaim_rpanel p = {lo, hi, 0.0, 1, 0};
            if (i < 5) { p.a = log(lo); p.b = log(hi); p.kind = 0; }
            stack[n0++] = p;
            lo = hi;
        }
    }
    if (lo < r_end) {
        if (r1 < 0.0) {
            qtaim_rpanel p = {0.0, 1.0, lo, 2, 0};
            stack[n0++] = p;
        } else {
            qtaim_rpanel p = {log(lo), log(r_end), 0.0, 0, 0};
            stack[n0++] = p;
        }
    }
    /* each initial panel gets an equal share of the per-steradian tolerance */
    double per = 1.0 / (4.0 * QTAIM_PI) / 8.0;
    double share_N = jb->tol_N * per, share_L = jb->tol_L * per, share_E = jb->tol_E * per;
    for (int ip = 0; ip < n0; ++ip) {
        qtaim_rpanel work[QTAIM_RAY_DEPTH + 2];
        int sp = 0;
        work[sp++] = stack[ip];
        while (sp > 0) {
            qtaim_rpanel p = work[--sp];
            qtaim_ray_accum k;
            double dN, dL, dV;
            qtaim_ray_panel(jb, ctr, dir, &p, ao_scratch, m_scratch, &k, &dN, &dL, &dV);
            double scale = ldexp(1.0, -p.depth);
            int good = dN <= share_N * scale && dL <= share_L * scale && dV <= share_E * scale;
            if (!good && p.depth < QTAIM_RAY_DEPTH) {
                tot->n_points += k.n_points;
                double c = 0.5 * (p.a + p.b);
                qtaim_rpanel right = p, left = p;
                right.a = c; left.b = c;
                right.depth = left.depth = p.depth + 1;
                work[sp++] = right;
                work[sp++] = left;
                continue;
            }
            k.err_N = dN;
            k.err_L = dL;
            k.err_V = dV;
            k.n_unconverged = good ? 0 : 1;
            qtaim_ray_accum_add(tot, &k, 1.0);
        }
    }
}

/* ---- adaptive cubature over the directions from one nucleus ----
 * The direction sphere is the rectangle (u = cos theta, phi). A cell is integrated with the 4 x 4 Gauss-Lobatto rule. Every
 * leaf also holds the two halvings of itself, in u and in phi; |cell - sum of halves| in the two directions is its
 * error estimate, and the halving that differs more supplies its value. Leaves are halved along that direction,
 * largest errors first, until the summed estimates meet the tolerances or the ray budget is spent. Rays of one round
 * run in parallel; every decision and sum follows the fixed leaf order, so the result is schedule independent. */
#define QTAIM_NQ_CELL 16

typedef struct qtaim_acell {
    double u0, u1, p0, p1;
    qtaim_ray_accum self;
    qtaim_ray_accum half[2][2]; /* [direction: 0 u, 1 phi][child] */
    double err_N, err_E;
    int32_t split;              /* direction of the halving that supplies the value */
    int32_t level_u, level_p;
} qtaim_acell;

typedef struct qtaim_ray_job {
    const qtaim_basin_job *jb;
    const double          *dirw; /* [n * 4]: unit vector and weight */
    qtaim_ray_accum       *out;
} qtaim_ray_job;

static void qtaim_basin_ray_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_ray_job *rj = (qtaim_ray_job *)arg;
    const qtaim_basin_job *jb = rj->jb;
    const qtaim_wfn *wfn = jb->wfn;
    double *ao_scratch = (double *)malloc((size_t)(10 * wfn->nao) * sizeof(double));
    double *m_scratch  = (double *)malloc((size_t)(4 * (1 + wfn->n_xc_modes)) * sizeof(double));
    if (!ao_scratch || !m_scratch) { free(ao_scratch); free(m_scratch); return; }
    const double *ctr = &wfn->atom_xyz[3 * jb->a_idx];

    for (qtaim_int r = begin; r < end; ++r) {
        const double *d = &rj->dirw[4 * r];
        double seg[2 * QTAIM_RAY_NSEG + 2];
        int overflow = 0;
        int ns = qtaim_ray_segments(wfn, jb->att_xyz, jb->att_cap, jb->a_idx, d, jb->compute_iqa, ao_scratch, seg,
                                    &overflow);
        qtaim_ray_accum acc;
        memset(&acc, 0, sizeof(acc));
        for (int k = 0; k < ns; ++k) {
            qtaim_ray_radial(jb, ctr, d, seg[2 * k], seg[2 * k + 1], ao_scratch, m_scratch, &acc);
        }
        acc.n_unconverged += overflow;
        qtaim_ray_accum *o = &rj->out[r];
        memset(o, 0, sizeof(*o));
        qtaim_ray_accum_add(o, &acc, d[3]);
        o->n_unconverged = acc.n_unconverged;
    }

    free(ao_scratch);
    free(m_scratch);
}

/* the 16 directions of the cell [u0, u1] x [p0, p1]: 4 x 4 Gauss-Lobatto. The nodes include the cell edges: an open
 * rule and its halvings can both step over a kink of the integrand that lies just inside an edge, and then agree.
 * The end nodes sit 2e-8 of the half width inside: the ray exactly along a bond axis or in a symmetry plane can run
 * into a saddle of the density and then differs from all its neighbours. */
static void qtaim_cell_rays(double u0, double u1, double p0, double p1, double *dirw)
{
    static const double x[4] = {-0.99999998, -0.447213595499957939281834733746, 0.447213595499957939281834733746, 0.99999998};
    static const double w[4] = {1.0 / 6.0, 5.0 / 6.0, 5.0 / 6.0, 1.0 / 6.0};
    for (int i = 0; i < 4; ++i) {
        double u = 0.5 * (u0 + u1) + 0.5 * (u1 - u0) * x[i];
        double st = sqrt(1.0 - u * u > 0.0 ? 1.0 - u * u : 0.0);
        for (int j = 0; j < 4; ++j) {
            double phi = 0.5 * (p0 + p1) + 0.5 * (p1 - p0) * x[j];
            double *d = &dirw[4 * (4 * i + j)];
            d[0] = st * cos(phi);
            d[1] = st * sin(phi);
            d[2] = u;
            d[3] = 0.25 * (u1 - u0) * (p1 - p0) * w[i] * w[j];
        }
    }
}

/* bounds of child c of the halving of cell q in direction s */
static void qtaim_cell_half(const qtaim_acell *q, int s, int c, double b[4])
{
    b[0] = q->u0; b[1] = q->u1; b[2] = q->p0; b[3] = q->p1;
    int lo = s ? 2 : 0;
    double mid = 0.5 * (b[lo] + b[lo + 1]);
    if (c) b[lo] = mid; else b[lo + 1] = mid;
}

/* evaluates the halves (and, for the cells of the first mesh, the cell itself) of cells[idx[0..n-1]] */
static int32_t qtaim_cells_evaluate(qtaim_ctx *ctx, const qtaim_basin_job *jb, qtaim_acell *cells, const int32_t *idx,
                                    int32_t n, int with_self, int64_t *n_rays)
{
    int nc = with_self ? 5 : 4;
    qtaim_int stride = (qtaim_int)nc * QTAIM_NQ_CELL;
    qtaim_int nr = (qtaim_int)n * stride;
    double *dirw = (double *)malloc((size_t)nr * 4u * sizeof(double));
    qtaim_ray_accum *out = (qtaim_ray_accum *)calloc((size_t)nr, sizeof(qtaim_ray_accum));
    if (!dirw || !out) { free(dirw); free(out); return QTAIM_ERR_NOMEM; }
    for (int32_t k = 0; k < n; ++k) {
        const qtaim_acell *q = &cells[idx[k]];
        for (int c = 0; c < nc; ++c) {
            double b[4] = {q->u0, q->u1, q->p0, q->p1};
            if (c < 4) qtaim_cell_half(q, c / 2, c % 2, b);
            qtaim_cell_rays(b[0], b[1], b[2], b[3], &dirw[4 * (stride * k + QTAIM_NQ_CELL * c)]);
        }
    }
    qtaim_ray_job rj = {jb, dirw, out};
    for (qtaim_int r = 0; r < nr; ++r) out[r].n_points = -1;
    qtaim_parallel_for(ctx, nr, qtaim_basin_ray_worker, &rj);
    int32_t status = QTAIM_OK;
    for (qtaim_int r = 0; r < nr; ++r) {
        if (out[r].n_points < 0) status = QTAIM_ERR_NOMEM;
    }
    for (int32_t k = 0; k < n && status == QTAIM_OK; ++k) {
        qtaim_acell *q = &cells[idx[k]];
        for (int c = 0; c < nc; ++c) {
            qtaim_ray_accum *t = c < 4 ? &q->half[c / 2][c % 2] : &q->self;
            memset(t, 0, sizeof(*t));
            for (int m = 0; m < QTAIM_NQ_CELL; ++m) {
                qtaim_ray_accum_add(t, &out[stride * k + QTAIM_NQ_CELL * c + m], 1.0);
            }
        }
        double eN[2], eE[2];
        for (int d = 0; d < 2; ++d) {
            const qtaim_ray_accum *a = &q->half[d][0], *b = &q->half[d][1];
            eN[d] = fabs(q->self.N - a->N - b->N);
            eE[d] = jb->compute_iqa ? fabs((q->self.G + q->self.V_IQA) - (a->G + a->V_IQA) - (b->G + b->V_IQA)) : 0.0;
        }
        q->err_N = eN[0] + eN[1];
        q->err_E = eE[0] + eE[1];
        double s0 = eN[0] / jb->tol_N + (jb->compute_iqa ? eE[0] / jb->tol_E : 0.0);
        double s1 = eN[1] / jb->tol_N + (jb->compute_iqa ? eE[1] / jb->tol_E : 0.0);
        q->split = (s1 > s0 || (s1 == s0 && q->level_p < q->level_u)) ? 1 : 0;
    }
    if (status == QTAIM_OK) *n_rays += nr;
    free(dirw);
    free(out);
    return status;
}

typedef struct qtaim_rank {
    double  score;
    int32_t idx;
} qtaim_rank;

static int qtaim_rank_cmp(const void *a, const void *b)
{
    const qtaim_rank *x = (const qtaim_rank *)a, *y = (const qtaim_rank *)b;
    if (x->score != y->score) return x->score > y->score ? -1 : 1;
    return x->idx - y->idx;
}

static void qtaim_basin_job_init(qtaim_basin_job *jb, const qtaim_wfn *wfn, int32_t a_idx, double tol_N,
                                 double tol_L, double tol_E, int32_t compute_iqa, const double *att_xyz,
                                 const double *att_cap)
{
    jb->wfn = wfn;
    jb->a_idx = a_idx;
    jb->tol_N = tol_N;
    jb->tol_L = tol_L;
    jb->tol_E = tol_E;
    jb->compute_iqa = compute_iqa;
    jb->att_xyz = att_xyz;
    jb->att_cap = att_cap;
    for (int s = 0; s <= 12; ++s) {
        for (int t = s; t >= 0; --t) {
            for (int u = s - t; u >= 0; --u) {
                int v = s - t - u;
                int id0 = qtaim_tuv_idx(t, u, v);
                jb->idx_xp1[id0] = qtaim_tuv_idx(t + 1, u, v);
                jb->idx_yp1[id0] = qtaim_tuv_idx(t, u + 1, v);
                jb->idx_zp1[id0] = qtaim_tuv_idx(t, u, v + 1);
            }
        }
    }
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
    size_t  nat_sz  = (wfn->n_atoms > 0) ? (size_t)wfn->n_atoms : 1u;
    double *att_xyz = (double *)malloc(3u * nat_sz * sizeof(double));
    double *att_cap = (double *)malloc(nat_sz * sizeof(double));
    /* first mesh: one cell per 12 points of the requested resolution in each angle */
    int32_t nu = (n_theta + 11) / 12, np = (n_phi + 11) / 12;
    int32_t nu_min = compute_iqa ? 8 : 4; /* coarser meshes can fool the nested estimate */
    if (nu < nu_min) nu = nu_min;
    if (nu % 2) ++nu;
    if (np < 2 * nu_min) np = 2 * nu_min;
    int32_t n_cells = nu * np, cap = 4 * n_cells;
    qtaim_acell *cells = (qtaim_acell *)calloc((size_t)cap, sizeof(qtaim_acell));
    int32_t *idx = (int32_t *)malloc((size_t)cap * sizeof(int32_t));
    qtaim_rank *rank = (qtaim_rank *)malloc((size_t)cap * sizeof(qtaim_rank));
    int32_t status = QTAIM_OK;
    if (!att_xyz || !att_cap || !cells || !idx || !rank) {
        status = QTAIM_ERR_NOMEM;
        goto done;
    }

    qtaim_find_basin_attractors(wfn, att_xyz, att_cap);

    qtaim_basin_job jb;
    memset(&jb, 0, sizeof(jb));
    qtaim_basin_job_init(&jb, wfn, a_idx, tol_N, tol_L, tol_E, compute_iqa, att_xyz, att_cap);

    for (int32_t i = 0; i < nu; ++i) {
        for (int32_t j = 0; j < np; ++j) {
            qtaim_acell *q = &cells[i * np + j];
            q->u0 = -1.0 + 2.0 * i / nu;
            q->u1 = -1.0 + 2.0 * (i + 1) / nu;
            q->p0 = QTAIM_TWO_PI * j / np;
            q->p1 = QTAIM_TWO_PI * (j + 1) / np;
            idx[i * np + j] = i * np + j;
        }
    }
    int64_t n_rays = 0;
    status = qtaim_cells_evaluate(ctx, &jb, cells, idx, n_cells, 1, &n_rays);

    int converged = 0;
    while (status == QTAIM_OK) {
        double eN = 0.0, eE = 0.0;
        for (int32_t c = 0; c < n_cells; ++c) {
            eN += cells[c].err_N;
            eE += cells[c].err_E;
        }
        converged = eN <= tol_N && (!compute_iqa || eE <= tol_E);
        if (converged) break;
        int32_t nr = 0;
        double total = 0.0;
        for (int32_t c = 0; c < n_cells; ++c) {
            const qtaim_acell *q = &cells[c];
            if (q->level_u + q->level_p >= 40) continue;
            double sc = q->err_N / tol_N + (compute_iqa ? q->err_E / tol_E : 0.0);
            if (sc > 0.0) {
                rank[nr].score = sc;
                rank[nr].idx = c;
                total += sc;
                ++nr;
            }
        }
        qsort(rank, (size_t)nr, sizeof(qtaim_rank), qtaim_rank_cmp);
        /* halve the worst leaves that together carry 70 percent of the estimate */
        int32_t take = 0;
        double acc = 0.0;
        while (take < nr && acc < 0.7 * total) acc += rank[take++].score;
        int64_t room = (max_rays - n_rays) / (2 * 4 * QTAIM_NQ_CELL);
        if (take > room) take = room > 0 ? (int32_t)room : 0;
        if (take == 0) break;
        if (n_cells + take > cap) {
            cap = 2 * (n_cells + take);
            qtaim_acell *c2 = (qtaim_acell *)realloc(cells, (size_t)cap * sizeof(qtaim_acell));
            if (c2) cells = c2;
            int32_t *i2 = (int32_t *)realloc(idx, 2u * (size_t)cap * sizeof(int32_t));
            if (i2) idx = i2;
            qtaim_rank *r2 = (qtaim_rank *)realloc(rank, (size_t)cap * sizeof(qtaim_rank));
            if (r2) rank = r2;
            if (!c2 || !i2 || !r2) { status = QTAIM_ERR_NOMEM; break; }
        }
        int32_t *i3 = (int32_t *)realloc(idx, 2u * (size_t)cap * sizeof(int32_t));
        if (!i3) { status = QTAIM_ERR_NOMEM; break; }
        idx = i3;
        for (int32_t k = 0; k < take; ++k) {
            int32_t c = rank[k].idx;
            qtaim_acell parent = cells[c];
            for (int h = 0; h < 2; ++h) {
                int32_t at = h ? n_cells + k : c;
                qtaim_acell *q = &cells[at];
                double b[4];
                qtaim_cell_half(&parent, parent.split, h, b);
                memset(q, 0, sizeof(*q));
                q->u0 = b[0]; q->u1 = b[1]; q->p0 = b[2]; q->p1 = b[3];
                q->self = parent.half[parent.split][h];
                q->level_u = parent.level_u + (parent.split == 0);
                q->level_p = parent.level_p + (parent.split == 1);
                idx[2 * k + h] = at;
            }
        }
        n_cells += take;
        status = qtaim_cells_evaluate(ctx, &jb, cells, idx, 2 * take, 0, &n_rays);
    }
    if (status != QTAIM_OK) goto done;

    /* Strictly deterministic sequential reduction over the leaves in their fixed order */
    qtaim_ray_accum tot;
    memset(&tot, 0, sizeof(tot));
    double ang_N = 0.0, ang_E = 0.0;
    for (int32_t c = 0; c < n_cells; ++c) {
        const qtaim_acell *q = &cells[c];
        qtaim_ray_accum_add(&tot, &q->half[q->split][0], 1.0);
        qtaim_ray_accum_add(&tot, &q->half[q->split][1], 1.0);
        ang_N += q->err_N;
        ang_E += q->err_E;
    }

    memset(ar_out, 0, sizeof(*ar_out));
    ar_out->atom_index = a_idx;
    ar_out->nuclear_charge = wfn->atomic_Z[a_idx];
    ar_out->center[0] = wfn->atom_xyz[3 * a_idx + 0];
    ar_out->center[1] = wfn->atom_xyz[3 * a_idx + 1];
    ar_out->center[2] = wfn->atom_xyz[3 * a_idx + 2];
    ar_out->N = tot.N;
    ar_out->q = wfn->atomic_Z[a_idx] - tot.N;
    ar_out->dipole[0] = tot.dip[0];
    ar_out->dipole[1] = tot.dip[1];
    ar_out->dipole[2] = tot.dip[2];
    ar_out->volume = tot.vol;
    ar_out->G = tot.G;
    ar_out->K = tot.K;
    ar_out->L = tot.K - tot.G;
    ar_out->E_virial = -tot.G;
    ar_out->V_IQA = tot.V_IQA;
    ar_out->E_IQA = compute_iqa ? tot.G + tot.V_IQA : tot.G;
    ar_out->dV_surf = 0.0;
    ar_out->lambda_loc = (fabs(wfn->nelec - 1.0) < 1e-12) ? 0.0 : tot.N;
    if (rep_out) {
        rep_out->radial_error_N = tot.err_N;
        rep_out->radial_error_L = tot.err_L;
        rep_out->radial_error_E = tot.err_V;
        rep_out->angular_error_N = ang_N;
        rep_out->angular_error_E = ang_E;
        rep_out->n_rays = n_rays;
        rep_out->n_points = tot.n_points;
        rep_out->n_unconverged_panels = tot.n_unconverged;
        rep_out->converged = converged;
    }

done:
    free(att_xyz); free(att_cap); free(cells); free(idx); free(rank);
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
    return qtaim_integrate_atom_tol(ctx, wfn, a_idx, n_theta, n_phi, QTAIM_BASIN_TOL_N, QTAIM_BASIN_TOL_L,
                                    QTAIM_BASIN_TOL_E, QTAIM_BASIN_MAX_RAYS, compute_iqa, ar_out, NULL);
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
    double *att_xyz = (double *)malloc(3u * (size_t)wfn->n_atoms * sizeof(double));
    double *att_cap = (double *)malloc((size_t)wfn->n_atoms * sizeof(double));
    if (!att_xyz || !att_cap) { free(att_xyz); free(att_cap); return QTAIM_ERR_NOMEM; }
    qtaim_find_basin_attractors(wfn, att_xyz, att_cap);
    qtaim_basin_job jb;
    memset(&jb, 0, sizeof(jb));
    qtaim_basin_job_init(&jb, wfn, atom, tol_N, tol_N < QTAIM_BASIN_TOL_L ? tol_N : QTAIM_BASIN_TOL_L, tol_E,
                         compute_iqa, att_xyz, att_cap);
    double dirw[4] = {dir3[0], dir3[1], dir3[2], 1.0};
    qtaim_ray_accum a;
    a.n_points = -1;
    qtaim_ray_job rj = {&jb, dirw, &a};
    qtaim_basin_ray_worker(0, 1, 0, &rj);
    free(att_xyz); free(att_cap);
    if (a.n_points < 0) return QTAIM_ERR_NOMEM;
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
    report_out9[0] = r.radial_error_N;
    report_out9[1] = r.radial_error_L;
    report_out9[2] = r.radial_error_E;
    report_out9[3] = r.angular_error_N;
    report_out9[4] = r.angular_error_E;
    report_out9[5] = (double)r.n_rays;
    report_out9[6] = (double)r.n_points;
    report_out9[7] = (double)r.n_unconverged_panels;
    report_out9[8] = (double)r.converged;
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
    }
    return QTAIM_OK;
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
    /* Principle 1: default to maximal symmetry projection with full-orbit unfolding */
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
    if (rc == QTAIM_OK) {
        for (int32_t a = 0; a < wfn->n_atoms; ++a) qtaim_atom_flat(&ar[a], atoms_flat_out + 14 * a);
    }
    free(ar);
    return rc;
}
