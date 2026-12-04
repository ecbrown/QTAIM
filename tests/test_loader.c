/*
 * test_loader.c — what the wavefunction loader may and may not turn into numbers: four-component files are refused,
 * and IQA exchange is computed only where the data determine the pair density.
 *
 * SPDX-License-Identifier: MIT
 */

#include "QTAIM.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int n_fail = 0;

#define CHECK(cond, ...)                                  \
    do {                                                  \
        if (!(cond)) {                                    \
            ++n_fail;                                     \
            fprintf(stderr, "FAIL (line %d): ", __LINE__); \
            fprintf(stderr, __VA_ARGS__);                 \
            fprintf(stderr, "\n");                        \
        }                                                 \
    } while (0)

static char *read_all(const char *path)
{
    FILE *fp = fopen(path, "rb");
    if (!fp) return NULL;
    fseek(fp, 0, SEEK_END);
    long n = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    char *s = (char *)calloc((size_t)n + 1, 1);
    if (s && fread(s, 1, (size_t)n, fp) != (size_t)n) { free(s); s = NULL; }
    fclose(fp);
    return s;
}

/* Copy of the file text with [from, to] replaced (to == NULL: only from) and tail appended; loads the copy */
static qtaim_wfn *load_edit(const char *text, const char *from, const char *to, const char *repl, const char *tail,
                            int32_t *status)
{
    const char *path = QTAIM_BINARY_DIR "/test_loader_edit.wfx";
    FILE *fp = fopen(path, "wb");
    if (!fp) return NULL;
    const char *a = from ? strstr(text, from) : NULL;
    if (from && !a) {
        fclose(fp);
        CHECK(0, "marker %s not in file", from);
        return NULL;
    }
    if (a) {
        const char *b = to ? strstr(a, to) : a;
        b += strlen(to ? to : from);
        fwrite(text, 1, (size_t)(a - text), fp);
        fputs(repl, fp);
        fputs(b, fp);
    } else {
        fputs(text, fp);
    }
    if (tail) fputs(tail, fp);
    fclose(fp);
    return qtaim_wfn_load_wfx(path, status);
}

static int32_t tier_of(const qtaim_wfn *w)
{
    int32_t t = -1;
    if (w) qtaim_wfn_xc_info(w, &t, NULL, NULL);
    return t;
}

#define NPT 4
static const double PTS[3 * NPT] = {0.13, 0.02, -0.07, 0.4, -0.3, 0.2, -0.9, 0.1, 0.5, 1.1, 1.2, -0.8};

static int32_t u_iqa(qtaim_ctx *ctx, const qtaim_wfn *w, double *u)
{
    return qtaim_eval_maxwell_fields_batch(ctx, w, NPT, PTS, 0, NULL, NULL, NULL, NULL, u);
}

static void check_same_u(qtaim_ctx *ctx, const qtaim_wfn *w, const double *ref, const char *tag)
{
    double u[NPT] = {0};
    int32_t rc = w ? u_iqa(ctx, w, u) : QTAIM_ERR_ARG;
    CHECK(rc == QTAIM_OK, "%s: IQA integrand status %d", tag, (int)rc);
    for (int i = 0; rc == QTAIM_OK && i < NPT; ++i) {
        CHECK(fabs(u[i] - ref[i]) <= 1e-9 * (fabs(ref[i]) + 1e-3), "%s: u[%d] = %.15e, expected %.15e", tag, i, u[i],
              ref[i]);
    }
}

static void check_unavailable(qtaim_ctx *ctx, qtaim_wfn *w, const char *tag)
{
    CHECK(w != NULL, "%s: not loaded", tag);
    if (!w) return;
    double u[NPT], rho[NPT];
    qtaim_atom_result ar[4];
    CHECK(tier_of(w) == QTAIM_XC_UNAVAILABLE, "%s: tier %d", tag, (int)tier_of(w));
    CHECK(u_iqa(ctx, w, u) == QTAIM_ERR_UNSUPPORTED, "%s: IQA integrand not refused", tag);
    CHECK(qtaim_integrate_basins(ctx, w, 12, 24, 24, 1, ar, NULL, NULL) == QTAIM_ERR_UNSUPPORTED,
          "%s: IQA basins not refused", tag);
    CHECK(qtaim_integrate_atom_adaptive(ctx, w, 0, 12, 24, 1e-3, 1e-2, 0, 1, ar, NULL) == QTAIM_ERR_UNSUPPORTED,
          "%s: IQA atom not refused", tag);
    double dir[3] = {0.0, 0.0, 1.0}, out[11];
    CHECK(qtaim_ray_basin_integrals(w, 0, dir, 1e-6, 1e-4, 1, out) == QTAIM_ERR_UNSUPPORTED, "%s: IQA ray not refused",
          tag);
    /* everything of the one-particle density stays available */
    CHECK(qtaim_ray_basin_integrals(w, 0, dir, 1e-6, 1e-4, 0, out) == QTAIM_OK, "%s: density ray refused", tag);
    CHECK(qtaim_eval_density_batch(ctx, w, NPT, PTS, 0, 0, rho, NULL, NULL, NULL, NULL, NULL) == QTAIM_OK && rho[0] > 0,
          "%s: density", tag);
}

/* Exchange modes written out by hand for two orbitals of the handle: lambda11, lambda22, lambda12 */
static void reference_u(qtaim_ctx *ctx, qtaim_wfn *w, const double *c1, const double *c2, double l11, double l22,
                        double l12, double *u)
{
    int nao = qtaim_wfn_nao(w);
    double *m = (double *)calloc((size_t)(3 * nao * nao), sizeof(double));
    double lam[3] = {l11, l22, l12};
    for (int i = 0; i < nao; ++i) {
        for (int j = 0; j < nao; ++j) {
            m[i * nao + j] = c1[i] * c1[j];
            m[nao * nao + i * nao + j] = c2[i] * c2[j];
            m[2 * nao * nao + i * nao + j] = sqrt(0.5) * (c1[i] * c2[j] + c2[i] * c1[j]);
        }
    }
    CHECK(qtaim_wfn_set_cumulant_modes(w, 3, lam, m) == QTAIM_OK, "reference modes");
    CHECK(u_iqa(ctx, w, u) == QTAIM_OK, "reference integrand");
    free(m);
}

/* MO coefficients of orbital im (0-based) from the text of a .wfx written by this library */
static void mo_from_wfx(const char *text, int im, int n, double *c)
{
    const char *s = strstr(text, "<Molecular Orbital Primitive Coefficients>");
    for (int k = 0; s && k <= im; ++k) s = strstr(s, "</MO Number>") + 12;
    char *e = (char *)s;
    for (int i = 0; s && i < n; ++i) c[i] = strtod(e, &e);
}

static void check_total_energy(qtaim_ctx *ctx, const qtaim_wfn *w, double e_ref, const char *tag)
{
    qtaim_atom_result ar;
    qtaim_basin_report rep;
    memset(&ar, 0, sizeof(ar));
    int32_t rc = qtaim_integrate_atom_adaptive(ctx, w, 0, 24, 48, 5e-5, 3e-4, 400000, 1, &ar, &rep);
    printf("%s: N = %.6f  E_IQA = %.7f  E_SCF = %.7f  diff = %.2e\n", tag, ar.N, ar.E_IQA, e_ref, ar.E_IQA - e_ref);
    CHECK(rc == QTAIM_OK && fabs(ar.E_IQA - e_ref) < 1e-3, "%s: E_IQA %.7f vs SCF %.7f (rc %d)", tag, ar.E_IQA, e_ref,
          (int)rc);
}

static void test_open_shells(qtaim_ctx *ctx)
{
    const char *path = QTAIM_BINARY_DIR "/test_loader_he.wfx";
    double Z[1] = {2.0}, X[3] = {0.0, 0.0, 0.0}, e = 0.0;
    int32_t st = 0;

    /* He triplet: two parallel spins, so E_IQA of the one atom is the Hartree-Fock energy */
    qtaim_wfn *he = qtaim_wfn_from_caveman(ctx, 1, Z, X, 0, 3, &e);
    CHECK(he != NULL, "He triplet SCF");
    if (!he) return;
    CHECK(tier_of(he) == QTAIM_XC_HF_EXCHANGE, "He triplet tier %d", (int)tier_of(he));
    check_total_energy(ctx, he, e, "He triplet (caveman)");
    CHECK(qtaim_wfn_write_wfx3(he, path) == QTAIM_OK, "write");
    char *text = read_all(path);
    qtaim_wfn *w = qtaim_wfn_load_wfx(path, &st);
    CHECK(w && text, "He triplet reload %d", (int)st);
    if (!w || !text) return;
    check_total_energy(ctx, w, e, "He triplet (reloaded .wfx)");

    int nao = qtaim_wfn_nao(w);
    double *c1 = (double *)calloc((size_t)nao, sizeof(double)), *c2 = (double *)calloc((size_t)nao, sizeof(double));
    mo_from_wfx(text, 0, nao, c1);
    mo_from_wfx(text, 1, nao, c2);
    double parallel[NPT], antiparallel[NPT];
    reference_u(ctx, w, c1, c2, -1.0, -1.0, -1.0, parallel);
    reference_u(ctx, w, c1, c2, -1.0, -1.0, 0.0, antiparallel);
    qtaim_wfn_destroy(w);

    const char *t0 = "<Number of Alpha Electrons>", *t1 = "</Molecular Orbital Spin Types>";
#define SPINS(na, nb, a, b)                                                                                     \
    "<Number of Alpha Electrons>\n " na "\n</Number of Alpha Electrons>\n<Number of Beta Electrons>\n " nb      \
    "\n</Number of Beta Electrons>\n<Molecular Orbital Spin Types>\n " a "\n " b "\n</Molecular Orbital Spin Types>"
    w = load_edit(text, t0, t1, SPINS("2", "0", "Alpha", "Alpha"), NULL, &st);
    check_same_u(ctx, w, parallel, "UHF labels, parallel");
    qtaim_wfn_destroy(w);
    w = load_edit(text, t0, t1, SPINS("2", "0", "Alpha and Beta", "Alpha and Beta"), NULL, &st);
    check_same_u(ctx, w, parallel, "restricted open shell, counts force parallel spins");
    qtaim_wfn_destroy(w);
    w = load_edit(text, t0, t1, SPINS("0", "2", "Alpha and Beta", "Alpha and Beta"), NULL, &st);
    check_same_u(ctx, w, parallel, "restricted open shell, beta");
    qtaim_wfn_destroy(w);
    w = load_edit(text, t0, t1, SPINS("1", "1", "Alpha", "Beta"), NULL, &st);
    check_same_u(ctx, w, antiparallel, "UHF labels, antiparallel");
    qtaim_wfn_destroy(w);
    w = load_edit(text, t0, t1, SPINS("1", "1", "Alpha and Beta", "Alpha and Beta"), NULL, &st);
    check_unavailable(ctx, w, "two unlabelled singles, Ms = 0");
    qtaim_wfn_destroy(w);
    w = load_edit(text, t0, t1, "", NULL, &st);
    check_unavailable(ctx, w, "two singles, no spin data");
    /* only a cumulant supplies a pair density; metadata does not */
    if (w) {
        CHECK(qtaim_wfn_set_xc_metadata(w, QTAIM_XC_HF_EXCHANGE, 0.0, 0.0) == QTAIM_OK, "metadata");
        check_unavailable(ctx, w, "after set_xc_metadata");
        CHECK(qtaim_wfn_set_rhf_exchange_cumulant(w) == QTAIM_ERR_UNSUPPORTED, "set_rhf accepted two singles");
        double u[NPT];
        reference_u(ctx, w, c1, c2, -1.0, -1.0, -1.0, u);
        check_same_u(ctx, w, parallel, "caller-supplied modes");
    }
    qtaim_wfn_destroy(w);
    w = load_edit(text, t0, t1, SPINS("2", "0", "Alpha", "Gamma"), NULL, &st);
    check_unavailable(ctx, w, "unreadable spin type");
    qtaim_wfn_destroy(w);

    /* DIRAC layout: spin types for the occupied orbitals only, more orbitals under <Extended MO Count> */
    {
        const char *m0 = strstr(text, "<Molecular Orbital Primitive Coefficients>");
        const char *m1 = strstr(text, "</Molecular Orbital Primitive Coefficients>");
        const char *n0 = strstr(text, "<Nuclear Charges>");
        CHECK(m0 && m1 && n0, "sections");
        size_t cap = 3 * strlen(text) + 4096;
        char *ext = (char *)calloc(cap, 1);
        m0 += strlen("<Molecular Orbital Primitive Coefficients>");
        snprintf(ext, cap,
                 "<Number of Nuclei>\n 1\n</Number of Nuclei>\n<Number of Primitives>\n %d\n</Number of Primitives>\n"
                 "<Number of Occupied Molecular Orbitals>\n 1\n</Number of Occupied Molecular Orbitals>\n"
                 "<Molecular Orbital Spin Types>\n Alpha and Beta\n</Molecular Orbital Spin Types>\n"
                 "<Molecular Orbital Occupation Numbers>\n 2.0\n</Molecular Orbital Occupation Numbers>\n"
                 "%.*s<Molecular Orbital Primitive Coefficients>%.*s</Molecular Orbital Primitive Coefficients>\n"
                 "<Extended MO Count>\n 2\n</Extended MO Count>\n"
                 "<Extended MO Primitive Coefficients>%.*s</Extended MO Primitive Coefficients>\n"
                 "<State Specific 1-RDMs>\n<RDM Block>\n 1  CI_UNRELAXED\n 2.0 0.0 0.0 0.0\n</RDM Block>\n"
                 "</State Specific 1-RDMs>\n"
                 "<Relativistic 4c and X2C Spinor Blocks>\n<Relativistic Hamiltonian>\n LEVY-LEBLOND 137.0\n"
                 "</Relativistic Hamiltonian>\n</Relativistic 4c and X2C Spinor Blocks>\n",
                 qtaim_wfn_nao(he), (int)(strstr(text, "<Molecular Orbital Occupation Numbers>") - n0), n0,
                 (int)(m1 - m0), m0, (int)(m1 - m0), m0);
        w = load_edit(ext, NULL, NULL, NULL, NULL, &st);
        CHECK(w && tier_of(w) == QTAIM_XC_HF_EXCHANGE, "extended-orbital spin-free file: status %d tier %d", (int)st,
              (int)tier_of(w));
        qtaim_wfn_destroy(w);
        free(ext);
    }

    /* classic and wide .wfn carry no spins */
    const char *wpath = QTAIM_BINARY_DIR "/test_loader_he.wfn";
    CHECK(qtaim_wfn_write_wide_wfn(he, wpath) == QTAIM_OK, "write wide");
    w = qtaim_wfn_load_file(wpath, NULL, NULL, NULL, &st);
    check_unavailable(ctx, w, ".wfn with two singles");
    qtaim_wfn_destroy(w);

    /* fractional occupations without a 2-RDM */
    w = load_edit(text, "<Molecular Orbital Occupation Numbers>", "</Molecular Orbital Occupation Numbers>",
                  "<Molecular Orbital Occupation Numbers>\n 1.9\n 0.1\n</Molecular Orbital Occupation Numbers>", NULL,
                  &st);
    check_unavailable(ctx, w, "fractional occupations");
    qtaim_wfn_destroy(w);
    /* a closed shell, and the same with a correlated pair density that cannot be read */
    char *closed = NULL;
    w = load_edit(text, "<Molecular Orbital Occupation Numbers>", "</Molecular Orbital Occupation Numbers>",
                  "<Molecular Orbital Occupation Numbers>\n 2.0\n 0.0\n</Molecular Orbital Occupation Numbers>", NULL,
                  &st);
    CHECK(w == NULL || tier_of(w) == QTAIM_XC_UNAVAILABLE, "occupation 2 labelled alpha must not be accepted");
    qtaim_wfn_destroy(w);
    qtaim_wfn_destroy(he);
    free(text);
    free(c1);
    free(c2);

    he = qtaim_wfn_from_caveman(ctx, 1, Z, X, 0, 1, &e);
    CHECK(he && tier_of(he) == QTAIM_XC_HF_EXCHANGE, "He singlet");
    if (!he) return;
    CHECK(qtaim_wfn_write_wfx3(he, path) == QTAIM_OK, "write");
    closed = read_all(path);
    w = load_edit(closed, NULL, NULL, NULL, "<Active 2-RDMs>\n 0\n</Active 2-RDMs>\n", &st);
    check_unavailable(ctx, w, "unreadable <Active 2-RDMs>");
    qtaim_wfn_destroy(w);

    /* spinor files: four-component refused in both tag families */
    static const char *four[3] = {
        "<Relativistic 4c and X2C Spinor Blocks>\n<Relativistic Hamiltonian>\n 4C-DC 137.0\n</Relativistic Hamiltonian>\n"
        "<Small Component Primitive Count>\n 7\n</Small Component Primitive Count>\n"
        "</Relativistic 4c and X2C Spinor Blocks>\n",
        "<Relativistic4cSpinorBlocks>\n<Spinor4c>\n 1\n<SmallQuaternionQ0QiQjQk>\n 0.0\n</SmallQuaternionQ0QiQjQk>\n"
        "</Spinor4c>\n</Relativistic4cSpinorBlocks>\n",
        "<Quaternion Kramers Spinor Basis>\n<Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n 0 0 0 0\n"
        "</Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n</Quaternion Kramers Spinor Basis>\n"};
    for (int k = 0; k < 3; ++k) {
        st = 0;
        w = load_edit(closed, NULL, NULL, NULL, four[k], &st);
        CHECK(!w && st == QTAIM_ERR_UNSUPPORTED, "four-component file %d: handle %p status %d", k, (void *)w, (int)st);
        qtaim_wfn_destroy(w);
    }
#define TWOC(ham)                                                                                           \
    "<Relativistic 4c and X2C Spinor Blocks>\n<Relativistic Hamiltonian>\n " ham                            \
    " 137.0\n</Relativistic Hamiltonian>\n<Small Component Primitive Count>\n 0\n"                          \
    "</Small Component Primitive Count>\n</Relativistic 4c and X2C Spinor Blocks>\n"
    w = load_edit(closed, NULL, NULL, NULL, TWOC("2C-X2C"), &st);
    check_unavailable(ctx, w, "two-component with spin-orbit coupling");
    qtaim_wfn_destroy(w);
    w = load_edit(closed, NULL, NULL, NULL, TWOC("LEVY-LEBLOND"), &st);
    CHECK(w && tier_of(w) == QTAIM_XC_HF_EXCHANGE, "spin-free closed-shell spinor file: status %d tier %d", (int)st,
          (int)tier_of(w));
    qtaim_wfn_destroy(w);

    /* a closed shell written as a one-orbital active space (P2 = 2) is the same pair density */
    double u_hf[NPT];
    CHECK(u_iqa(ctx, he, u_hf) == QTAIM_OK, "He singlet integrand");
    w = load_edit(closed, NULL, NULL, NULL, "<Active 2-RDMs>\n 1\n 1\n<2RDM Block>\n 1\n 2.0\n</2RDM Block>\n</Active 2-RDMs>\n",
                  &st);
    CHECK(w && tier_of(w) == QTAIM_XC_EXACT_2RDM, "one-orbital 2-RDM: tier %d", (int)tier_of(w));
    check_same_u(ctx, w, u_hf, "one-orbital 2-RDM");
    qtaim_wfn_destroy(w);
    /* fractional occupations with a 2-RDM block that cannot be applied: no exchange formula in its place */
    w = load_edit(closed, "<Molecular Orbital Occupation Numbers>", "</Molecular Orbital Occupation Numbers>",
                  "<Molecular Orbital Occupation Numbers>\n 1.95\n</Molecular Orbital Occupation Numbers>",
                  "<Active 2-RDMs>\n 0\n</Active 2-RDMs>\n", &st);
    check_unavailable(ctx, w, "fractional occupations, unusable 2-RDM");
    CHECK(w && fabs(qtaim_wfn_nelec(w) - 1.95) < 1e-9, "file density kept");
    qtaim_wfn_destroy(w);
    free(closed);
    qtaim_wfn_destroy(he);

    /* Li doublet: one singly occupied orbital needs no spin label */
    double Zli[1] = {3.0};
    qtaim_wfn *li = qtaim_wfn_from_caveman(ctx, 1, Zli, X, 0, 2, &e);
    CHECK(li != NULL, "Li SCF");
    if (!li) return;
    CHECK(qtaim_wfn_write_wide_wfn(li, wpath) == QTAIM_OK, "write wide");
    w = qtaim_wfn_load_file(wpath, NULL, NULL, NULL, &st);
    CHECK(w && tier_of(w) == QTAIM_XC_HF_EXCHANGE, "Li .wfn tier %d", (int)tier_of(w));
    if (w) check_total_energy(ctx, w, e, "Li doublet (.wfn)");
    qtaim_wfn_destroy(w);
    qtaim_wfn_destroy(li);
}

/* Rows that are channels of spinors, not orbitals (check_unit_mos = 0) */
static void test_raw_channels(qtaim_ctx *ctx)
{
    const double Z[1] = {2.0}, X[3] = {0.0, 0.0, 0.0}, ex[2] = {1.5, 0.4}, occ[2] = {2.0, 2.0};
    const double C[4] = {0.7, 0.2, 0.1, 0.6};
    const int32_t cen[2] = {0, 0}, type[2] = {1, 1};
    int32_t st = 0;
    qtaim_wfn *w = qtaim_wfn_create_raw_prims(1, Z, X, 2, cen, type, NULL, ex, 2, occ, C, NULL, 0, NULL, NULL, &st);
    check_unavailable(ctx, w, "raw channel rows");
    qtaim_wfn_destroy(w);
    w = qtaim_wfn_create_raw_prims(1, Z, X, 2, cen, type, NULL, ex, 2, occ, C, NULL, 1, NULL, NULL, &st);
    check_unavailable(ctx, w, "non-orthonormal rows");
    qtaim_wfn_destroy(w);
}

int main(void)
{
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, 3);
    test_open_shells(ctx);
    test_raw_channels(ctx);
    qtaim_ctx_destroy(ctx);
    printf("test_loader: %d failure(s)\n", n_fail);
    return n_fail ? 1 : 0;
}
