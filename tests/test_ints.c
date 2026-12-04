/*
 * test_ints.c — native integrals engine against stored libcint reference data and its own invariants.
 * Gate: |got - ref| <= 1e-11 max(1, |ref|).
 */
#include "ints_reference.h"

#define GATE 1e-11

static int n_fail = 0;

static void check(const char *what, double err, double tol)
{
    printf("  %-44s %.3e (gate %.0e)%s\n", what, err, tol, (err <= tol) ? "" : "  FAIL");
    if (!(err <= tol)) ++n_fail;
}

static int find_shell(const qtaim_ints *in, int32_t first_ao, int nfunc)
{
    for (int32_t s = 0; s < qtaim_ints_nshells(in); ++s) {
        int32_t nf = 0, ao[64];
        qtaim_ints_shell(in, s, NULL, &nf, NULL, ao);
        if (nf == nfunc && ao[0] == first_ao && ao[nf - 1] == first_ao + nfunc - 1) return s;
    }
    return -1;
}

static void test_reference(const char *path)
{
    FILE *fh = fopen(path, "r");
    if (!fh) { fprintf(stderr, "FAIL: cannot open %s\n", path); exit(2); }
    static ref_case c;
    static ref_quartet q;
    int n_cases = 0;
    while (ref_read_case(fh, &c)) {
        ++n_cases;
        qtaim_wfn *w = ref_wfn(&c);
        int n = c.nao;
        if (!w || qtaim_wfn_nao(w) != n) { fprintf(stderr, "FAIL: wfn %s\n", c.name); exit(2); }
        double *M = (double *)malloc(3 * (size_t)n * n * sizeof(double));
        if (qtaim_md_int1e(w, M, M + n * n, M + 2 * n * n) != QTAIM_OK) { fprintf(stderr, "FAIL: 1e\n"); exit(2); }
        const double *ref[3] = {c.S, c.T, c.V};
        const char *tag[3] = {"S", "T", "V"};
        printf("%s: nao %d, %d shell quartets\n", c.name, n, c.nquartet);
        for (int m = 0; m < 3; ++m) {
            double e = 0.0;
            int k = 0;
            for (int i = 0; i < n; ++i) {
                for (int j = i; j < n; ++j, ++k) {
                    e = fmax(e, ref_err(M[m * n * n + i * n + j], ref[m][k]));
                    e = fmax(e, ref_err(M[m * n * n + j * n + i], ref[m][k]));
                }
            }
            check(tag[m], e, GATE);
        }
        qtaim_ints *in = qtaim_ints_create(w);
        if (!in) { fprintf(stderr, "FAIL: ints handle\n"); exit(2); }
        int off[REF_MAX_SHELLS + 1] = {0};
        for (int s = 0; s < c.nshell; ++s) off[s + 1] = off[s] + ref_shell_nfunc(&c, s);
        double emax = 0.0;
        int worst[4] = {0};
        long count = 0;
        for (int iq = 0; iq < c.nquartet; ++iq) {
            ref_read_quartet(fh, &q);
            int s[4];
            for (int a = 0; a < 4; ++a) {
                s[a] = find_shell(in, off[q.sh[a]], ref_shell_nfunc(&c, q.sh[a]));
                if (s[a] < 0) { fprintf(stderr, "FAIL: shell map\n"); exit(2); }
            }
            double *blk = (double *)malloc((size_t)q.size * sizeof(double));
            if (qtaim_ints_eri_shells(in, s[0], s[1], s[2], s[3], blk) != QTAIM_OK) {
                fprintf(stderr, "FAIL: quartet\n");
                exit(2);
            }
            for (int m = 0; m < q.nsample; ++m, ++count) {
                double e = ref_err(blk[q.idx[m]], q.val[m]);
                if (!(e <= emax)) {
                    emax = e;
                    memcpy(worst, q.sh, sizeof(worst));
                }
            }
            free(blk);
        }
        char label[96];
        snprintf(label, sizeof(label), "ERI %ld samples, worst (%d %d|%d %d)", count, worst[0], worst[1], worst[2],
                 worst[3]);
        check(label, emax, GATE);
        qtaim_ints_destroy(in);
        qtaim_wfn_destroy(w);
        free(M); free(c.S); free(c.T); free(c.V);
    }
    fclose(fh);
    if (n_cases != 5) { fprintf(stderr, "FAIL: expected 5 reference cases, read %d\n", n_cases); exit(2); }
}

/* water-like test molecule with contracted s, p, d, f shells and a stretched H to make screening act */
static qtaim_wfn *test_molecule(int cart, int n_h)
{
    double Z[10] = {8}, X[30] = {0.0, 0.0, 0.0};
    int32_t sa[64], sl[64], sn[64];
    double e[128], cf[128];
    int ns = 0, ip = 0;
    static const double o_s[3] = {130.7, 23.81, 6.444}, o_sc[3] = {0.154, 0.535, 0.445};
    sa[ns] = 0; sl[ns] = 0; sn[ns] = 3;
    for (int k = 0; k < 3; ++k, ++ip) { e[ip] = o_s[k]; cf[ip] = o_sc[k]; }
    ++ns;
    static const double o_e[5] = {5.033, 1.17, 0.38, 1.2, 1.4};
    static const int o_l[5] = {0, 1, 1, 2, 3};
    for (int k = 0; k < 5; ++k, ++ns, ++ip) { sa[ns] = 0; sl[ns] = o_l[k]; sn[ns] = 1; e[ip] = o_e[k]; cf[ip] = 1.0; }
    for (int h = 1; h <= n_h; ++h) {
        Z[h] = 1;
        X[3 * h] = ((h & 1) ? 1.43 : -1.43) * (1 + 3 * ((h - 1) / 2));
        X[3 * h + 1] = 1.1 + 0.37 * (h > 2);
        X[3 * h + 2] = 0.2 * (h - 1);
        static const double h_e[3] = {3.425, 0.6239, 0.1689}, h_c[3] = {0.154, 0.535, 0.445};
        sa[ns] = h; sl[ns] = 0; sn[ns] = 3;
        for (int k = 0; k < 3; ++k, ++ip) { e[ip] = h_e[k]; cf[ip] = h_c[k]; }
        ++ns;
        sa[ns] = h; sl[ns] = 1; sn[ns] = 1; e[ip] = 1.1; cf[ip] = 1.0; ++ns; ++ip;
    }
    int nao = 0;
    for (int s = 0; s < ns; ++s) nao += cart ? (sl[s] + 1) * (sl[s] + 2) / 2 : 2 * sl[s] + 1;
    double occ[1] = {2.0};
    double *C = (double *)calloc((size_t)nao, sizeof(double));
    C[0] = 1.0;
    qtaim_wfn *w = qtaim_wfn_create_gto(n_h + 1, Z, X, ns, sa, sl, sn, e, cf, cart, 1, 1, occ, C);
    free(C);
    return w;
}

static double max_abs_diff(const double *a, const double *b, size_t n)
{
    double m = 0.0;
    for (size_t i = 0; i < n; ++i) m = fmax(m, fabs(a[i] - b[i]));
    return m;
}

static void test_dense_screening_threads(void)
{
    qtaim_wfn *w = test_molecule(0, 4);
    qtaim_ints *in = qtaim_ints_create(w);
    size_t n = (size_t)qtaim_wfn_nao(w), n4 = n * n * n * n;
    double *E0 = (double *)malloc(n4 * sizeof(double)), *E1 = (double *)malloc(n4 * sizeof(double));
    qtaim_ints_stats st;
    printf("screening and threads: nao %d\n", (int)n);
    if (qtaim_ints_eri_dense(NULL, in, 0.0, E0, &st) != QTAIM_OK || st.n_screened != 0 || st.n_prim_screened != 0) {
        check("tau = 0 screens nothing", 1.0, 0.0);
    }
    double sym = 0.0;
    for (size_t i = 0; i < n; ++i)
        for (size_t j = 0; j < n; ++j)
            for (size_t k = 0; k < n; ++k)
                for (size_t l = 0; l < n; ++l) {
                    double v = E0[((i * n + j) * n + k) * n + l];
                    sym = fmax(sym, fabs(v - E0[((k * n + l) * n + i) * n + j]));
                    sym = fmax(sym, fabs(v - E0[((j * n + i) * n + k) * n + l]));
                }
    check("8-fold symmetry (exact)", sym, 0.0);
    const double taus[3] = {1e-13, 1e-10, 1e-7};
    for (int t = 0; t < 3; ++t) {
        qtaim_ints_eri_dense(NULL, in, taus[t], E1, &st);
        char label[96];
        snprintf(label, sizeof(label), "tau %.0e: %lld/%lld quartets, %lld prim skipped", taus[t],
                 (long long)st.n_screened, (long long)st.n_quartets, (long long)st.n_prim_screened);
        check(label, max_abs_diff(E0, E1, n4), 2.0 * taus[t] + 1e-14);
    }
    /* every element obeys the shell Cauchy-Schwarz bound */
    int ns = qtaim_ints_nshells(in);
    double *Q = (double *)malloc((size_t)ns * ns * sizeof(double));
    qtaim_ints_schwarz(in, Q);
    double over = 0.0;
    for (int a = 0; a < ns; ++a)
        for (int b = 0; b < ns; ++b)
            for (int c = 0; c < ns; ++c)
                for (int d = 0; d < ns; ++d) {
                    int32_t na, nb, nc, nd, ia[64], ib[64], ic[64], id[64];
                    qtaim_ints_shell(in, a, NULL, &na, NULL, ia);
                    qtaim_ints_shell(in, b, NULL, &nb, NULL, ib);
                    qtaim_ints_shell(in, c, NULL, &nc, NULL, ic);
                    qtaim_ints_shell(in, d, NULL, &nd, NULL, id);
                    double bound = Q[a * ns + b] * Q[c * ns + d];
                    for (int i = 0; i < na; ++i)
                        for (int j = 0; j < nb; ++j)
                            for (int k = 0; k < nc; ++k)
                                for (int l = 0; l < nd; ++l)
                                    over = fmax(over, fabs(E0[(((size_t)ia[i] * n + ib[j]) * n + ic[k]) * n + id[l]]) -
                                                          bound);
                }
    check("Cauchy-Schwarz violation", over, 1e-13);
    const int backend[2] = {QTAIM_EXEC_OPENMP, QTAIM_EXEC_OSTHREAD};
    for (int b = 0; b < 2; ++b) {
        qtaim_ctx *ctx = qtaim_ctx_create(backend[b], 6);
        memset(E1, 0xff, n4 * sizeof(double));
        qtaim_ints_eri_dense(ctx, in, 0.0, E1, NULL);
        check(b ? "6 OS threads, bitwise" : "6 OpenMP threads, bitwise",
              memcmp(E0, E1, n4 * sizeof(double)) ? 1.0 : 0.0, 0.0);
        qtaim_ctx_destroy(ctx);
    }
    free(Q); free(E0); free(E1);
    qtaim_ints_destroy(in);
    qtaim_wfn_destroy(w);
}

int main(void)
{
    test_reference(QTAIM_SOURCE_DIR "/tests/data/ints_reference.txt");
    test_dense_screening_threads();
    printf(n_fail ? "test_ints: %d FAILURES\n" : "test_ints: all gates passed\n", n_fail);
    return n_fail ? 1 : 0;
}
