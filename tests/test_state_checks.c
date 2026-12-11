/*
 * test_state_checks.c - The selected-state accessor and the two state checks
 *
 * Cases: accessor (the loaded 1-RDM is the file's matrix, in the file's order), rdm (the spinor 1-RDM check in both
 * source forms, with a control and a transposed source that must fail), spectral (the COSCI eigensystem check).
 *
 * SPDX-License-Identifier: MIT
 */

#include "QTAIM.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CHECK(cond, ...)                      \
    do {                                      \
        if (!(cond)) {                        \
            fprintf(stderr, "FAIL: ");        \
            fprintf(stderr, __VA_ARGS__);     \
            fprintf(stderr, "\n");            \
            return 1;                         \
        }                                     \
    } while (0)

/* Two spinors; the selected block is Hermitian with an imaginary off-diagonal pair, so a transposed copy differs */
static const char COMPLEX_D_WFX[] =
    "<Number of Nuclei>\n1\n</Number of Nuclei>\n"
    "<Number of Primitives>\n2\n</Number of Primitives>\n"
    "<Number of Electrons>\n1\n</Number of Electrons>\n"
    "<Nuclear Charges>\n1.0\n</Nuclear Charges>\n"
    "<Nuclear Cartesian Coordinates>\n0 0 0\n</Nuclear Cartesian Coordinates>\n"
    "<Primitive Centers>\n1 1\n</Primitive Centers>\n"
    "<Primitive Types>\n1 2\n</Primitive Types>\n"
    "<Primitive Exponents>\n1.0 1.0\n</Primitive Exponents>\n"
    "<Relativistic 4c and X2C Spinor Blocks>\n"
    "<Relativistic Hamiltonian>\n4C-DC 137.0\n</Relativistic Hamiltonian>\n"
    "<Small Component Primitive Count>\n1\n</Small Component Primitive Count>\n"
    "</Relativistic 4c and X2C Spinor Blocks>\n"
    "<Small Component Primitive Centers>\n1\n</Small Component Primitive Centers>\n"
    "<Small Component Primitive Types>\n1\n</Small Component Primitive Types>\n"
    "<Small Component Primitive Exponents>\n1.0\n</Small Component Primitive Exponents>\n"
    "<Kramers Spinor Count>\n2\n</Kramers Spinor Count>\n"
    "<Quaternion Kramers Spinor Basis>\n"
    "<Spinor Number>\n1\n</Spinor Number>\n"
    "<Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n1 0 0 0 0 0 0 0\n</Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n"
    "<Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n0 0 0 0\n</Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n"
    "<Spinor Number>\n2\n</Spinor Number>\n"
    "<Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n0 0 0 0 0 1 0 0\n</Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n"
    "<Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n0 0 0 0\n</Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n"
    "</Quaternion Kramers Spinor Basis>\n"
    "<Kramers State Specific Spinor 1-RDMs>\n"
    "<KRDM Block>\n1 STATE_TEST 2\n"
    "<Real Part>\n0.5 0.3 0.3 0.5\n</Real Part>\n"
    "<Imag Part>\n0 0.2 -0.2 0\n</Imag Part>\n"
    "</KRDM Block>\n</Kramers State Specific Spinor 1-RDMs>\n";

static int test_accessor(void)
{
    const char *path = QTAIM_BINARY_DIR "/test_state_checks_4c.wfx";
    FILE *fp = fopen(path, "wb");
    CHECK(fp != NULL, "open %s", path);
    size_t len = strlen(COMPLEX_D_WFX);
    int written = fwrite(COMPLEX_D_WFX, 1, len, fp) == len;
    CHECK(fclose(fp) == 0 && written, "write %s", path);

    int32_t st = 0;
    qtaim_wfx_4c_density *density = qtaim_wfx_4c_density_load_state(path, 1, "STATE_TEST", &st);
    CHECK(density != NULL && st == QTAIM_OK, "load the selected state (status %d)", (int)st);
    int32_t n = 0;
    CHECK(qtaim_wfx_4c_density_get_rdm(density, &n, 0, NULL, NULL) == QTAIM_OK && n == 2, "query n (%d)", (int)n);
    double re[4] = {0}, im[4] = {0};
    CHECK(qtaim_wfx_4c_density_get_rdm(density, &n, 3, re, im) == QTAIM_ERR_RANGE, "capacity below n * n");
    CHECK(qtaim_wfx_4c_density_get_rdm(density, &n, 4, re, NULL) == QTAIM_ERR_ARG, "one array without the other");
    CHECK(qtaim_wfx_4c_density_get_rdm(density, &n, 4, re, im) == QTAIM_OK, "copy the matrix");
    /* row-major, in the file's order: element (0, 1) is 0.3 + 0.2 i and element (1, 0) is 0.3 - 0.2 i */
    const double want_re[4] = {0.5, 0.3, 0.3, 0.5}, want_im[4] = {0.0, 0.2, -0.2, 0.0};
    for (int k = 0; k < 4; ++k) {
        CHECK(re[k] == want_re[k] && im[k] == want_im[k], "element %d: %.17g %+.17g i", k, re[k], im[k]);
    }
    qtaim_wfx_4c_density_destroy(density);
    CHECK(qtaim_wfx_4c_density_get_rdm(NULL, &n, 4, re, im) == QTAIM_ERR_ARG, "null handle");
    return 0;
}

static int test_rdm(void)
{
    qtaim_state_rdm_report r;
    /* spinor form: a 2 x 2 Hermitian matrix against itself, a control that differs in one element, and the transpose */
    const double w_re[4] = {0.5, 0.3, 0.3, 0.5}, w_im[4] = {0.0, 0.2, -0.2, 0.0};
    const double c_re[4] = {0.5, 0.3, 0.3, 0.5 + 1e-9}, c_im[4] = {0.0, 0.2, -0.2, 0.0};
    const double t_im[4] = {0.0, -0.2, 0.2, 0.0};
    CHECK(qtaim_state_check_rdm(2, w_re, w_im, QTAIM_STATE_NATIVE_SPINOR, w_re, w_im, c_re, c_im, 1e-12, &r) ==
              QTAIM_OK, "spinor form");
    CHECK(r.matches && r.max_abs_difference == 0.0 && r.control_supplied && r.control_rejected,
          "match %d (%.3g), control rejected %d (%.3g)", (int)r.matches, r.max_abs_difference,
          (int)r.control_rejected, r.control_max_abs_difference);
    CHECK(r.wfx_hermiticity == 0.0 && r.native_hermiticity == 0.0, "Hermitian inputs");
    CHECK(r.wfx_trace_re == 1.0 && r.wfx_trace_im == 0.0 && r.native_trace_re == 1.0, "traces");
    CHECK(qtaim_state_check_rdm(2, w_re, w_im, QTAIM_STATE_NATIVE_SPINOR, w_re, t_im, NULL, NULL, 1e-12, &r) ==
              QTAIM_OK, "transposed source");
    CHECK(!r.matches && fabs(r.max_abs_difference - 0.4) < 1e-15 && !r.control_supplied,
          "a transposed source must fail (difference %.17g)", r.max_abs_difference);

    /* Kramers-pair form: P (2 x 2, real) against the 4 x 4 spinor matrix of the documented expansion */
    const double p[4] = {1.9, 0.1, 0.1, 0.1};
    double s_re[16] = {0}, s_im[16] = {0}, bad[16] = {0};
    for (int a = 0; a < 2; ++a) {
        for (int b = 0; b < 2; ++b) {
            s_re[(2 * a) * 4 + 2 * b] = p[a * 2 + b] / 2.0;
            s_re[(2 * a + 1) * 4 + 2 * b + 1] = p[a * 2 + b] / 2.0;
            bad[(2 * a) * 4 + 2 * b + 1] = p[a * 2 + b] / 2.0; /* the pair placed in the alpha-beta block */
            bad[(2 * a + 1) * 4 + 2 * b] = p[a * 2 + b] / 2.0;
        }
    }
    const double control_p[4] = {1.8, 0.1, 0.1, 0.2};
    CHECK(qtaim_state_check_rdm(4, s_re, s_im, QTAIM_STATE_NATIVE_KRAMERS_PAIR, p, NULL, control_p, NULL, 1e-15, &r) ==
              QTAIM_OK, "Kramers-pair form");
    CHECK(r.matches && r.max_abs_difference == 0.0 && r.control_rejected, "expansion %.3g, control %.3g",
          r.max_abs_difference, r.control_max_abs_difference);
    CHECK(fabs(r.native_trace_re - 2.0) < 1e-15 && fabs(r.wfx_trace_re - 2.0) < 1e-15, "pair trace %.17g",
          r.native_trace_re);
    CHECK(qtaim_state_check_rdm(4, bad, s_im, QTAIM_STATE_NATIVE_KRAMERS_PAIR, p, NULL, NULL, NULL, 1e-15, &r) ==
              QTAIM_OK && !r.matches, "a pair matrix in the wrong block must fail");

    /* a non-Hermitian WFX matrix: the report measures it and the comparison stays separate */
    const double h_im[4] = {0.0, 0.2, 0.1, 0.0};
    CHECK(qtaim_state_check_rdm(2, w_re, h_im, QTAIM_STATE_NATIVE_SPINOR, w_re, h_im, NULL, NULL, 1e-12, &r) ==
              QTAIM_OK && r.matches && fabs(r.wfx_hermiticity - 0.3) < 1e-15, "Hermiticity %.17g", r.wfx_hermiticity);

    /* invalid input */
    const double nan_re[4] = {0.5, NAN, 0.3, 0.5};
    CHECK(qtaim_state_check_rdm(2, nan_re, w_im, QTAIM_STATE_NATIVE_SPINOR, w_re, w_im, NULL, NULL, 1e-12, &r) ==
              QTAIM_ERR_ARG, "non-finite input");
    CHECK(qtaim_state_check_rdm(3, s_re, s_im, QTAIM_STATE_NATIVE_KRAMERS_PAIR, p, NULL, NULL, NULL, 1e-12, &r) ==
              QTAIM_ERR_ARG, "odd dimension in the Kramers-pair form");
    CHECK(qtaim_state_check_rdm(4, s_re, s_im, QTAIM_STATE_NATIVE_KRAMERS_PAIR, p, p, NULL, NULL, 1e-12, &r) ==
              QTAIM_ERR_ARG, "imaginary part in the Kramers-pair form");
    CHECK(qtaim_state_check_rdm(2, w_re, w_im, 3, w_re, w_im, NULL, NULL, 1e-12, &r) == QTAIM_ERR_ARG, "unknown form");
    CHECK(qtaim_state_check_rdm(2, w_re, w_im, QTAIM_STATE_NATIVE_SPINOR, w_re, w_im, NULL, NULL, 0.0, &r) ==
              QTAIM_ERR_ARG, "zero tolerance");
    CHECK(qtaim_state_check_rdm(2, w_re, w_im, QTAIM_STATE_NATIVE_SPINOR, w_re, w_im, NULL, c_im, 1e-12, &r) ==
              QTAIM_ERR_ARG, "control imaginary part without its real part");
    return 0;
}

static int test_spectral(void)
{
    qtaim_state_spectral_report r;
    /* D = 1.5 v1 v1^H + 0.5 v2 v2^H with v1 = (1, i)/sqrt 2 and v2 = (1, -i)/sqrt 2, so D = [[1, -i/2], [i/2, 1]] */
    const double h = sqrt(0.5);
    const double v_re[4] = {h, h, 0.0, 0.0}, v_im[4] = {0.0, 0.0, h, -h};
    const double d_re[4] = {1.0, 0.0, 0.0, 1.0}, d_im[4] = {0.0, -0.5, 0.5, 0.0};
    const double occ[2] = {1.5, 0.5};
    const double weights[4] = {0.7, -0.2, 0.5, -0.05};
    CHECK(qtaim_state_check_spectral(2, 2, d_re, d_im, v_re, v_im, occ, 1e-12, 4, weights, &r) == QTAIM_OK,
          "spectral check");
    CHECK(r.within_bound && r.residual_max <= 1e-15 && r.residual_frobenius <= 1e-15,
          "rebuild residual %.3g (Frobenius %.3g) against the bound %.3g", r.residual_max, r.residual_frobenius,
          r.residual_bound);
    CHECK(r.residual_bound == 100.0 * DBL_EPSILON * 2.0, "bound %.17g", r.residual_bound);
    CHECK(r.occupations_admissible && r.n_negative_occupations == 0 && r.occupation_min == 0.5 &&
              r.occupation_max == 1.5 && r.negative_occupation_l1 == 0.0, "occupations");
    CHECK(r.n_negative_weights == 2 && fabs(r.negative_weight_sum + 0.25) < 1e-15, "negative weights %d, %.17g",
          (int)r.n_negative_weights, r.negative_weight_sum);

    /* a source matrix that the eigensystem does not rebuild */
    const double d_off[4] = {1.0, 1e-10, 1e-10, 1.0};
    CHECK(qtaim_state_check_spectral(2, 2, d_off, d_im, v_re, v_im, occ, 1e-12, 0, NULL, &r) == QTAIM_OK &&
              !r.within_bound, "a perturbed source must fail (residual %.3g)", r.residual_max);

    /* a negative occupation beyond roundoff */
    const double occ_neg[2] = {2.1, -0.1};
    CHECK(qtaim_state_check_spectral(2, 2, d_re, d_im, v_re, v_im, occ_neg, 1e-12, 0, NULL, &r) == QTAIM_OK &&
              !r.occupations_admissible && r.n_negative_occupations == 1 && r.occupation_min == -0.1 &&
              r.negative_occupation_l1 == 0.1, "negative occupation");

    /* no negative occupation gives +0, not -0 */
    CHECK(qtaim_state_check_spectral(2, 2, d_re, d_im, v_re, v_im, occ, 1e-12, 0, NULL, &r) == QTAIM_OK &&
              r.negative_occupation_l1 == 0.0 && !signbit(r.negative_occupation_l1), "sign of a zero l1 norm");

    /* entries near 1e170: the Frobenius norm must not overflow before the norm itself does */
    const double big_d[1] = {1e170}, big_zero[1] = {0.0}, big_v[1] = {1.0}, big_occ[1] = {1.000000000000001e170};
    CHECK(qtaim_state_check_spectral(1, 1, big_d, big_zero, big_v, big_zero, big_occ, 1e-12, 0, NULL, &r) == QTAIM_OK &&
              isfinite(r.residual_frobenius) && r.within_bound && r.residual_frobenius <= r.residual_bound,
          "large entries: Frobenius %.3g, bound %.3g", r.residual_frobenius, r.residual_bound);

    /* invalid input */
    CHECK(qtaim_state_check_spectral(2, 3, d_re, d_im, v_re, v_im, occ, 1e-12, 0, NULL, &r) == QTAIM_ERR_ARG,
          "support larger than the dimension");
    CHECK(qtaim_state_check_spectral(2, 2, d_re, d_im, v_re, v_im, occ, 0.0, 0, NULL, &r) == QTAIM_ERR_ARG,
          "zero occupation bound");
    CHECK(qtaim_state_check_spectral(2, 2, d_re, d_im, v_re, v_im, occ, 1e-12, 2, NULL, &r) == QTAIM_ERR_ARG,
          "weights missing");
    return 0;
}

/* With no argument every case runs in turn; with the name of a case only that one runs, which is how CTest runs them. */
int main(int argc, char **argv)
{
    const char *only = argc > 1 ? argv[1] : NULL;
    int rc = 0, ran = 0;
#define CASE(label, call)                                                \
    do {                                                                 \
        if (rc == 0 && (only == NULL || strcmp(only, (label)) == 0)) {   \
            ++ran;                                                       \
            rc = (call);                                                 \
        }                                                                \
    } while (0)
    CASE("accessor", test_accessor());
    CASE("rdm", test_rdm());
    CASE("spectral", test_spectral());
#undef CASE
    CHECK(ran > 0, "no case named %s", only);
    if (rc == 0) printf("PASS: state checks (%s)\n", only ? only : "every case");
    return rc;
}
