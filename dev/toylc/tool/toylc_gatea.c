/*
 * toylc_gatea.c -- prints the exact gate A reference values. All numbers: clamped nuclei, coordinates as given by the
 * preset, u measured from the nuclear midpoint along the axis from A to B, atomic units.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "toylc.h"
#include "toylc_ref_gatea.h"

static void to_case(const toylc_params *p, refga_case *c)
{
    c->family = p->rad[0][0].kind == TOYLC_GAUSS ? REFGA_GAUSS : REFGA_SLATER;
    c->expo = p->rad[0][0].expo;
    memcpy(c->XA, p->X[0], sizeof c->XA);
    memcpy(c->XB, p->X[1], sizeof c->XB);
    c->wA = p->w_re[0] * p->rad[0][0].coef;
    c->wB = p->w_re[1] * p->rad[1][0].coef;
    c->epsA = p->hf_eps[0];
    c->epsB = p->hf_eps[1];
    c->c = p->c;
}

static void table(const char *name)
{
    static const char *const obs[3] = {"N = int J0", "M = int J0 u", "Q = int J0 s^2"};
    toylc_params p;
    if (toylc_preset(name, &p) != TOYLC_OK) return;
    refga_case c;
    to_case(&p, &c);
    refga_values v, v0;
    refga_change d;
    refga_case c0 = c;
    c0.epsA = c0.epsB = 0.0;
    if (refga_at(&c, &v) || refga_at(&c0, &v0) || refga_change_of(&c, &d)) {
        printf("%s: outside the reference family\n", name);
        return;
    }
    printf("\n== %s: %s functions, exponent %.17g, c = %.12g, A (%.6g %.6g %.6g), B (%.6g %.6g %.6g)\n", name,
           c.family == REFGA_GAUSS ? "Gaussian" : "point-nucleus Slater", c.expo, c.c, c.XA[0], c.XA[1], c.XA[2],
           c.XB[0], c.XB[1], c.XB[2]);
    printf("dial: eps_A = %.17e  eps_B = %.17e\n", c.epsA, c.epsB);
    printf("normalisation integral without dial %.17e\n", v0.norm);
    printf("surface on the axis: unperturbed u = %.17e, shift %.17e (first order %.17e)\n", v0.u_s, d.du_s, d.lin_du_s);
    printf("maxima on the axis: u = %.17e and %.17e\n", v.u_max[0], v.u_max[1]);
    for (int k = 0; k < 3; ++k)
        for (int a = 0; a < 2; ++a) {
            printf("%-16s atom %c  unperturbed %.17e  perturbed %.17e\n", obs[k], a ? 'B' : 'A', v0.obs[k][a], v.obs[k][a]);
            if (k == REFGA_M && c.family == REFGA_GAUSS && fabs(v0.u_s) < 1e-12)
                /* at u = 0 the closed form of the swept M cancels: 8 digits (checked in quad precision) */
                printf("    change      %+.15e = fixed region %+.15e + swept region %+.7e\n", d.d[k][a], d.fixed[k][a], d.shift[k][a]);
            else
                printf("    change      %+.15e = fixed region %+.15e + swept region %+.15e\n", d.d[k][a], d.fixed[k][a], d.shift[k][a]);
            printf("    first order %+.15e = fixed region %+.15e + surface      %+.15e\n", d.lin[k][a], d.lin_fixed[k][a],
                   d.lin_shift[k][a]);
        }
    printf("coupling scaled by 10^k: change of N_A, and change / 10^k / first order - 1\n");
    for (int k = 0; k <= 6; ++k) {
        double f = pow(10.0, k);
        refga_case ck = c;
        ck.epsA *= f;
        ck.epsB *= f;
        refga_change dk;
        if (refga_change_of(&ck, &dk)) {
            printf("  1e%d: no surface\n", k);
            continue;
        }
        printf("  1e%d  %+.15e  %+.3e\n", k, dk.d[0][0], dk.d[0][0] / f / d.lin[0][0] - 1.0);
    }
}

/* single-thread cost of one evaluation of the gate A states, and of a driven one, by order of derivatives */
static void speed(void)
{
    static const char *const names[3] = {"gatea-gauss", "gatea-slater", "drive-gauss"};
    for (int m = 0; m < 3; ++m) {
        toylc_params p;
        toylc_state s;
        toylc_preset(names[m], &p);
        toylc_build(&p, &s);
        for (int order = 0; order <= 3; ++order) {
            const int n = 200000;
            double sum = 0.0;
            clock_t t0 = clock();
            for (int i = 0; i < n; ++i) {
                double r[3] = {0.3 + 1e-6 * (i % 1000), -0.4, 0.2 + 1e-5 * (i % 97)};
                toylc_point pt;
                toylc_eval(&s, r, order, &pt);
                sum += pt.J0;
            }
            double ns = 1e9 * (double)(clock() - t0) / CLOCKS_PER_SEC / n;
            printf("%-14s order %d: %7.0f ns per evaluation (%d primitives; checksum %.6g)\n", names[m], order, ns,
                   s.n_prim, sum);
        }
        for (int order = 0; order <= TOYLC_MAX_ORDER; ++order) {
            const int n = order < 4 ? 100000 : 20000;
            double sum = 0.0;
            toylc_jet_out o;
            clock_t t0 = clock();
            for (int i = 0; i < n; ++i) {
                double r[3] = {0.3 + 1e-6 * (i % 1000), -0.4, 0.2 + 1e-5 * (i % 97)};
                toylc_eval_jet(&s, r, order, &o);
                sum += o.J0[0];
            }
            double ns = 1e9 * (double)(clock() - t0) / CLOCKS_PER_SEC / n;
            printf("%-14s jet order %d: %7.0f ns per evaluation (checksum %.6g)\n", names[m], order, ns, sum);
        }
    }
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "speed") == 0) {
        speed();
        return 0;
    }
    if (argc > 1) {
        for (int i = 1; i < argc; ++i) table(argv[i]);
        return 0;
    }
    table("gatea-gauss");
    table("gatea-gauss-tilted");
    table("gatea-slater");
    table("gatea-gauss-offset");
    table("gatea-slater-curved");
    return 0;
}
