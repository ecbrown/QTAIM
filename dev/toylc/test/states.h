/*
 * states.h -- models shared by the tests, chosen to exercise every code path of the current dials.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_STATES_H
#define TOYLC_STATES_H

#include <math.h>
#include <string.h>

#include "toylc.h"

/* point-nucleus or smoothed Slaters at finite c, tilted spin, complex weights, a large hyperfine dial */
static inline void state_slater_spin(toylc_params *p, double smooth, double c)
{
    toylc_params_default(p);
    p->c = c;
    for (int n = 0; n < 2; ++n) {
        p->rad[n][0] = (toylc_radial){TOYLC_SLATER, 1.1, 1.0};
        p->smooth[n] = smooth;
    }
    p->X[0][0] = -0.2;
    p->w_re[1] = 0.7 * cos(0.4);
    p->w_im[1] = 0.7 * sin(0.4);
    p->chi_re[0] = 0.8;
    p->chi_re[1] = 0.3;
    p->chi_im[1] = 0.5;
    p->hf_eps[0] = -0.013;
    p->hf_eps[1] = 0.004;
}

/* contracted Gaussians, complex weights, tilted spin, a small c so that the small component is large */
static inline void state_gauss_contracted(toylc_params *p)
{
    toylc_params_default(p);
    p->c = 3.0;
    for (int n = 0; n < 2; ++n) {
        p->n_rad[n] = 2;
        p->rad[n][0] = (toylc_radial){TOYLC_GAUSS, 0.45, 0.8};
        p->rad[n][1] = (toylc_radial){TOYLC_GAUSS, 2.1, 0.35};
    }
    p->X[1][0] = 0.15;
    p->X[1][1] = -0.1;
    p->w_re[0] = 1.1;
    p->w_re[1] = 0.6;
    p->w_im[1] = -0.5;
    p->chi_re[0] = 0.6;
    p->chi_im[0] = -0.2;
    p->chi_re[1] = -0.4;
    p->chi_im[1] = 0.65;
    p->hf_eps[0] = 0.02;
    p->hf_eps[1] = -0.007;
}

#endif
