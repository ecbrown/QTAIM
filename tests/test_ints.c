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

int main(void)
{
    test_reference(QTAIM_SOURCE_DIR "/tests/data/ints_reference.txt");
    printf(n_fail ? "test_ints: %d FAILURES\n" : "test_ints: all gates passed\n", n_fail);
    return n_fail ? 1 : 0;
}
