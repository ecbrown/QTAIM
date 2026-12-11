/*
 * toylc_internal.h -- shared between the toy's own translation units.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_INTERNAL_H
#define TOYLC_INTERNAL_H

#include "toylc.h"
#include "toylc_jet.h"

/* elementwise equality on double arrays, so -0.0 and +0.0 compare equal */
static inline int toylc_same_doubles(const double *a, const double *b, int n)
{
    for (int i = 0; i < n; ++i)
        if (a[i] != b[i]) return 0;
    return 1;
}

/* the large-component scalar of one primitive to order n; returns 1 if r sits on its point-nucleus cusp (then only
 * the value and the smooth terms are meaningful) */
int toylc_prim_jet(const toylc_prim *p, const double r[3], int n, tjc *f);

/* the deformation X_t of a driven state as jets about r, to order n, and those of dX/dt */
void toylc_drive_jets(const toylc_state *s, const double r[3], double t, int n, tj Y[3], tj Yt[3]);

/* out[0] = int of the unperturbed unnormalised density, out[1] = of the perturbation's part, by quadrature in prolate
 * spheroidal coordinates (of the static state: the drive conserves both integrals); estimate: difference from a rule
 * of order - 4, relative to out[0]. TOYLC_ENOMEM when its working state cannot be allocated. */
int32_t toylc_quadrature(const toylc_state *s, int32_t order, double out[2], double *estimate);

#endif
