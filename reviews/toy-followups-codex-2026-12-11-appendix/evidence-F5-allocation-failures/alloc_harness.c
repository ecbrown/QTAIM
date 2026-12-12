/*
 * alloc_harness.c -- runs check_report.c with one failed allocation. The checker's source is included here with malloc,
 * calloc, realloc and free replaced by functions that count the calls, fail the one named in the environment
 * (FAIL_ALLOC=n, counting from 1), optionally move every block that realloc returns (MOVE_REALLOC=1, so that a pointer
 * kept across a realloc is found), and keep a table of the live blocks, which is searched at the end for leaks.
 * Build: cc -std=c17 -g -fsanitize=address,undefined -DCHECKER_SOURCE='"check_report.c"' alloc_harness.c -o alloc_harness
 * Run:   FAIL_ALLOC=n MOVE_REALLOC=1 ./alloc_harness <server log> <result JSON> <console log> <browser>
 * It writes CALLS <allocations> STATUS <exit status of the checker> to standard error, and LEAK lines for blocks not freed.
 * The harness is test code, and keeps the table of live blocks in file-scope variables; the checker keeps none.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t calls, fail_at;
static int relocate;
struct entry {
    void *ptr;
    size_t size;
};
static struct entry live[8192];

static size_t slot(void *p)
{
    for (size_t i = 0; i < 8192; ++i)
        if (live[i].ptr == p) return i;
    fprintf(stderr, "allocation accounting failure\n");
    exit(99);
}

static void *a_malloc(size_t n)
{
    void *p;
    if (++calls == fail_at) return NULL;
    p = malloc(n);
    if (p) live[slot(NULL)] = (struct entry){p, n};
    return p;
}

static void *a_calloc(size_t n, size_t z)
{
    void *p = a_malloc(n * z);
    if (p) memset(p, 0, n * z);
    return p;
}

static void *a_realloc(void *p, size_t n)
{
    size_t i = slot(p), old_size = live[i].size;
    void *q;
    if (++calls == fail_at) return NULL;
    if (relocate) {
        q = malloc(n);
        if (q) {
            if (p) memcpy(q, p, old_size < n ? old_size : n);
            free(p);
        }
    } else {
        q = realloc(p, n);
    }
    if (q) live[i] = (struct entry){q, n};
    return q;
}

static void a_free(void *p)
{
    if (p) live[slot(p)] = (struct entry){NULL, 0};
    free(p);
}

#define malloc(n) a_malloc((n))
#define calloc(n, z) a_calloc((n), (z))
#define realloc(p, n) a_realloc((p), (n))
#define free(p) a_free((p))
#define main checker_main
#include CHECKER_SOURCE
#undef main
#undef free
#undef realloc
#undef calloc
#undef malloc

int main(int argc, char **argv)
{
    const char *fail_text = getenv("FAIL_ALLOC");
    const char *move_text = getenv("MOVE_REALLOC");
    int result;
    if (fail_text) fail_at = (size_t)strtoull(fail_text, NULL, 10);
    relocate = move_text && strcmp(move_text, "0") != 0;
    result = checker_main(argc, argv);
    for (size_t i = 0; i < 8192; ++i)
        if (live[i].ptr) fprintf(stderr, "LEAK %zu bytes\n", live[i].size);
    fprintf(stderr, "CALLS %zu STATUS %d\n", calls, result);
    return result;
}
