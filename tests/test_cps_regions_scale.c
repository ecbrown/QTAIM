/*
 * test_cps_regions_scale.c -- the report of separate regions does not depend on the scale of the density.
 *   rho = C exp(-F),  F = A (x^2 - b^2)^2 + y^2 / 2 + eps (z^2 - a^2)^2
 * has four maxima, four bond points and one ring point, and above the floor C / 2 it is one ball, with a density that
 * differs between a maximum and its bond point along z by less than one rounding error. The search must list the same
 * nine points and report the same flags at C = 1, 1e-150 and 1e-300, and must not report separate regions
 * (QTAIM_CPS_SEPARATE_REGIONS): at 1e-150 and below the product of two gradients, which decides whether a step still
 * rises at rounding level, underflowed, and a path to a maximum was lost. A second density, two Gaussian maxima with
 * the floor above the bond point between them, is truly separate; it is reported so at the same scales.
 * SPDX-License-Identifier: MIT
 */
#include "QTAIM.h"

#include <math.h>
#include <stdio.h>

#define CHECK(c, ...) \
    do { if (!(c)) { fprintf(stderr, "FAIL: " __VA_ARGS__); fputc('\n', stderr); return 1; } } while (0)

typedef struct { double C, A, b, a, eps; } quartic;

static int32_t quartic_eval(void *user, const double x[3], int32_t order, double *scratch, double *rho, double g[3],
                            double H[9])
{
    (void)scratch;
    const quartic *m = (const quartic *)user;
    const double u = x[0] * x[0] - m->b * m->b, w = x[2] * x[2] - m->a * m->a;
    const double F = m->A * u * u + 0.5 * x[1] * x[1] + m->eps * w * w;
    const double r = m->C * exp(-F);
    *rho = r;
    if (order >= 2) {
        const double dF[3] = {4.0 * m->A * x[0] * u, x[1], 4.0 * m->eps * x[2] * w};
        const double d2[3] = {4.0 * m->A * (3.0 * x[0] * x[0] - m->b * m->b), 1.0,
                              4.0 * m->eps * (3.0 * x[2] * x[2] - m->a * m->a)};
        for (int i = 0; i < 3; ++i) {
            g[i] = -r * dF[i];
            for (int j = 0; j < 3; ++j) H[3 * i + j] = r * (dF[i] * dF[j] - (i == j ? d2[i] : 0.0));
        }
    }
    return QTAIM_OK;
}

/* C (exp(-|r - R1|^2) + exp(-|r - R2|^2)), R = (0, 0, -/+ 2) */
typedef struct { double C; } pair;

static int32_t pair_eval(void *user, const double x[3], int32_t order, double *scratch, double *rho, double g[3],
                         double H[9])
{
    (void)scratch;
    const double C = ((const pair *)user)->C;
    double e[2], z0[2] = {-2.0, 2.0};
    for (int k = 0; k < 2; ++k) e[k] = exp(-(x[0] * x[0] + x[1] * x[1] + (x[2] - z0[k]) * (x[2] - z0[k])));
    *rho = C * (e[0] + e[1]);
    if (order >= 2) {
        for (int i = 0; i < 3; ++i) g[i] = 0.0;
        for (int i = 0; i < 9; ++i) H[i] = 0.0;
        for (int k = 0; k < 2; ++k) {
            const double d[3] = {x[0], x[1], x[2] - z0[k]};
            for (int i = 0; i < 3; ++i) {
                g[i] += -2.0 * C * e[k] * d[i];
                for (int j = 0; j < 3; ++j) H[3 * i + j] += C * e[k] * (4.0 * d[i] * d[j] - (i == j ? 2.0 : 0.0));
            }
        }
    }
    return QTAIM_OK;
}

static int search(qtaim_ctx *ctx, qtaim_density_jet_fn fn, void *user, int32_t n_centers, const double *centers, double floor,
                  qtaim_cp_search_report *rep, qtaim_cp *cps)
{
    qtaim_density_source src = {fn, user, 0, n_centers, 0, 0, 0, centers, NULL, NULL, NULL};
    qtaim_cp_search_options opt = {floor, 0.0, 0, 0};
    return qtaim_search_critical_points_source(ctx, &src, &opt, 64, cps, rep);
}

int main(void)
{
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_SERIAL, 1);
    CHECK(ctx != NULL, "context");
    static const double scale[3] = {1.0, 1e-150, 1e-300};

    /* one ball at every scale, and the same report at every scale */
    int32_t flags_at_one = -1;
    for (int s = 0; s < 3; ++s) {
        quartic m = {scale[s], 3.125e6, 2e-4, 1e-3, 4e-5};
        double centers[27];
        int n = 0;
        for (int ix = -1; ix <= 1; ++ix)
            for (int iz = -1; iz <= 1; ++iz) {
                centers[3 * n] = ix * m.b;
                centers[3 * n + 1] = 0.0;
                centers[3 * n + 2] = iz * m.a;
                ++n;
            }
        qtaim_cp_search_report rep;
        qtaim_cp cps[64];
        const int rc = search(ctx, quartic_eval, &m, 9, centers, 0.5 * m.C, &rep, cps);
        CHECK(rc == QTAIM_OK, "scale %g: status %d", m.C, rc);
        CHECK(rep.counts_nbrc[0] == 4 && rep.counts_nbrc[1] == 4 && rep.counts_nbrc[2] == 1 && rep.counts_nbrc[3] == 0 &&
                  rep.euler == 1 && rep.n_written == 9,
              "scale %g: %d maxima, %d bond, %d ring, %d cage points, sum %d", m.C, rep.counts_nbrc[0], rep.counts_nbrc[1],
              rep.counts_nbrc[2], rep.counts_nbrc[3], rep.euler);
        CHECK((rep.status_flags & QTAIM_CPS_SEPARATE_REGIONS) == 0,
              "scale %g: a region that is one ball is reported as separate regions (flags %d)", m.C, rep.status_flags);
        if (s == 0) flags_at_one = rep.status_flags;
        CHECK(rep.status_flags == flags_at_one, "scale %g: flags %d, at scale 1 they are %d", m.C, rep.status_flags,
              flags_at_one);
    }

    /* two maxima with the floor above the bond point between them: separate regions, at every scale */
    for (int s = 0; s < 3; ++s) {
        pair m = {scale[s]};
        const double centers[6] = {0.0, 0.0, -2.0, 0.0, 0.0, 2.0};
        qtaim_cp_search_report rep;
        qtaim_cp cps[64];
        const int rc = search(ctx, pair_eval, &m, 2, centers, 0.1 * m.C, &rep, cps);
        CHECK(rc == QTAIM_ERR_CONVERGE && rep.counts_nbrc[0] == 2 && rep.counts_nbrc[1] == 0 &&
                  (rep.status_flags & QTAIM_CPS_SEPARATE_REGIONS) != 0,
              "scale %g, two maxima with no bond point above the floor: status %d, %d maxima, flags %d", m.C, rc,
              rep.counts_nbrc[0], rep.status_flags);
    }
    qtaim_ctx_destroy(ctx);
    printf("regions: one ball at scales 1, 1e-150 and 1e-300, two separate maxima at the same scales\n");
    return 0;
}
