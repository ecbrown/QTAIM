/*
 * fd.h -- the checks every state gets: analytic derivatives against fourth-order central differences, the values
 * against the naive formulas (naive.h), the kinetic identity, and bit-for-bit agreement between orders.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_FD_H
#define TOYLC_FD_H

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "naive.h"
#include "toylc.h"

/* largest error of fourth-order central differences against the analytic derivative, relative to the scale at r */
static void fd_state(const toylc_state *s, const double r[3], double out[8])
{
    const double h = 1e-3;
    toylc_point c, f[3][4];
    toylc_eval(s, r, 3, &c);
    const double off[4] = {-2.0, -1.0, 1.0, 2.0};
    for (int k = 0; k < 3; ++k)
        for (int m = 0; m < 4; ++m) {
            double q[3] = {r[0], r[1], r[2]};
            q[k] += off[m] * h;
            toylc_eval(s, q, 3, &f[k][m]);
        }
#define FD(member) ((f[k][0].member - 8.0 * f[k][1].member + 8.0 * f[k][2].member - f[k][3].member) / (12.0 * h))
    double e[8] = {0}, sc[8] = {0};
    sc[0] = sc[1] = sc[2] = fabs(c.J0);
    sc[3] = sc[4] = sc[5] = fabs(c.dJ0);
    sc[6] = sc[7] = fabs(c.J0);
    for (int i = 0; i < 3; ++i) {
        sc[0] = fmax(sc[0], fabs(c.g[i]));
        sc[3] = fmax(sc[3], fabs(c.dg[i]));
    }
    for (int i = 0; i < 6; ++i) {
        sc[1] = fmax(sc[1], fabs(c.H[i]));
        sc[4] = fmax(sc[4], fabs(c.dH[i]));
    }
    for (int i = 0; i < 10; ++i) {
        sc[2] = fmax(sc[2], fabs(c.T[i]));
        sc[5] = fmax(sc[5], fabs(c.dT[i]));
    }
    for (int i = 0; i < 9; ++i) {
        sc[6] = fmax(sc[6], fabs(c.Dj[i]));
        sc[7] = fmax(sc[7], fabs(c.dDj[i]));
    }
    for (int k = 0; k < 3; ++k) {
        e[0] = fmax(e[0], fabs(FD(J0) - c.g[k]));
        e[3] = fmax(e[3], fabs(FD(dJ0) - c.dg[k]));
        for (int i = 0; i < 3; ++i) {
            e[1] = fmax(e[1], fabs(FD(g[i]) - toylc_h(c.H, i, k)));
            e[4] = fmax(e[4], fabs(FD(dg[i]) - toylc_h(c.dH, i, k)));
            e[6] = fmax(e[6], fabs(FD(j[i]) - c.Dj[3 * i + k]));
            e[7] = fmax(e[7], fabs(FD(dj[i]) - c.dDj[3 * i + k]));
        }
        for (int i = 0; i < 6; ++i) {
            static const int ij[6][2] = {{0, 0}, {1, 1}, {2, 2}, {0, 1}, {0, 2}, {1, 2}};
            e[2] = fmax(e[2], fabs(FD(H[i]) - toylc_t(c.T, ij[i][0], ij[i][1], k)));
            e[5] = fmax(e[5], fabs(FD(dH[i]) - toylc_t(c.dT, ij[i][0], ij[i][1], k)));
        }
    }
#undef FD
    for (int i = 0; i < 8; ++i) out[i] = e[i] / (sc[i] > 0 ? sc[i] : 1.0);
}

static const double fd_points[5][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.18},
                                       {0.05, 0.11, 0.09}, {-1.9, -1.1, 2.2}};

static void check_state(const char *name, const toylc_state *s)
{
    printf("%s (%d primitives)\n", name, s->n_prim);
    double fd[8] = {0}, kg = 0, nv = 0, nj = 0, small = 0;
    int order = 0;
    for (int q = 0; q < 5; ++q) {
        double e[8];
        fd_state(s, fd_points[q], e);
        for (int i = 0; i < 8; ++i) fd[i] = fmax(fd[i], e[i]);
        toylc_point c, c1;
        toylc_eval(s, fd_points[q], 3, &c);
        toylc_eval(s, fd_points[q], 1, &c1);
        order += c.J0 != c1.J0 || c.dJ0 != c1.dJ0 || c.divj != c1.divj || c.rhoL != c1.rhoL || c.lapL != c1.lapL ||
                 c.GL != c1.GL || c.KL != c1.KL;
        order += memcmp(c.g, c1.g, sizeof c.g) || memcmp(c.dg, c1.dg, sizeof c.dg) || memcmp(c.j, c1.j, sizeof c.j) ||
                 memcmp(c.dj, c1.dj, sizeof c.dj) || memcmp(c.Dj, c1.Dj, sizeof c.Dj) || memcmp(c.dDj, c1.dDj, sizeof c.dDj);
        kg = fmax(kg, fabs(c.KL - c.GL + 0.25 * c.lapL) / (fabs(c.KL) + fabs(c.GL)));
        nval n = naive_eval(s, fd_points[q], 2e-4);
        nv = fmax(nv, fabs(n.J0 - c.J0) / c.J0);
        double jn = fabs(c.j[0]) + fabs(c.j[1]) + fabs(c.j[2]) + 1e-3 * c.J0;
        for (int k = 0; k < 3; ++k) nj = fmax(nj, fabs(n.j[k] - c.j[k]) / jn);
        small = fmin(small, c.J0 - c.rhoL);
    }
    static const char *what[8] = {"grad J0 vs differences", "Hessian vs differences", "third derivatives vs differences",
                                  "grad dJ0 vs differences", "Hessian dJ0 vs differences",
                                  "third derivatives dJ0 vs differences", "grad j vs differences",
                                  "grad dj vs differences"};
    for (int i = 0; i < 8; ++i) check_le(what[i], fd[i], 2e-8);
    check_le("K - G = -lap rho_L / 4 (relative)", kg, 1e-12);
    check_le("J0 vs naive formulas (relative)", nv, 1e-9);
    check_le("j (c psi^+ alpha psi) vs naive Gordon form (relative)", nj, 1e-8);
    check_true("order 1 and order 3 evaluations agree bit for bit", order == 0);
    check_true("small component is not negative", small >= -1e-15);
}

static void check_params(const char *name, const toylc_params *p)
{
    toylc_state s;
    toylc_build(p, &s);
    check_state(name, &s);
}

#endif
