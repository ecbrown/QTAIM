/*
 * test_guards.c -- what toylc_build and the evaluation refuse and what they do not. A parameter that the chosen model
 * does not use is not refused for its size; the same parameter, where it acts, is. A result that overflows is an error,
 * not a number.
 * SPDX-License-Identifier: MIT
 */
#include <float.h>
#include <math.h>
#include <stdio.h>

#include "check.h"
#include "states.h"
#include "toylc.h"

/* the status of building the parameters */
static int32_t built(const toylc_params *p)
{
    toylc_state s;
    return toylc_build(p, &s);
}

/* built (a smoothed Slater has no closed-form norm: TOYLC_ENORM is a state too), and the density at a point near the
 * first nucleus is a finite number */
static int usable(const toylc_params *p)
{
    toylc_state s;
    toylc_point pt;
    const double r[3] = {0.1, 0.05, -0.07};
    int32_t st = toylc_build(p, &s);
    return (st == TOYLC_OK || st == TOYLC_ENORM) && toylc_eval(&s, r, 0, &pt) == TOYLC_OK && isfinite(pt.J0);
}

/* the number of entries of the jets that are not finite */
static int not_finite(const toylc_jet_out *o)
{
    int n = 0;
    for (int k = 0; k < TOYLC_NDERIV; ++k) {
        n += !isfinite(o->J0[k]) + !isfinite(o->dJ0[k]);
        for (int i = 0; i < 3; ++i) n += !isfinite(o->j[i][k]) + !isfinite(o->dj[i][k]);
    }
    return n;
}

static void test_drive_parameters(void)
{
    printf("\n== the drive: a field that the mode does not use is not refused for its size\n");
    toylc_params p;

    state_gauss_contracted(&p);
    p.n_drive = 1;
    p.drive[0] = (toylc_drive){TOYLC_DRIVE_ROTATE, {0.1, -0.2, 0.3}, 1.0, {0.0, 0.0, 1.0},
                               {0.0, 0.0, 0.0, DBL_MAX, 0.0, 0.0}, 0.0, 0.8, 0.2};
    check_true("a rotation: the strain tensor S (unused) with an entry DBL_MAX is accepted", usable(&p));
    p.drive[0].S[3] = NAN;
    check_true("a rotation: an entry of S that is NaN is refused", built(&p) == TOYLC_EINVAL);

    state_gauss_contracted(&p);
    p.n_drive = 1;
    p.drive[0] = (toylc_drive){TOYLC_DRIVE_STRAIN, {0.2, 0.1, -0.1}, HUGE_VAL, {DBL_MAX, DBL_MAX, DBL_MAX},
                               {0.5, -0.4, 0.3, 0.2, 0.1, -0.15}, 0.1, 0.8, 0.2};
    check_true("a strain: the direction u (unused) with entries DBL_MAX is accepted", usable(&p));
    p.drive[0].u[1] = INFINITY;
    check_true("a strain: an entry of u that is infinite is refused", built(&p) == TOYLC_EINVAL);

    state_gauss_contracted(&p);
    p.n_drive = 1;
    p.drive[0] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0.0, 0.0, 0.0}, 1.0, {DBL_MAX, DBL_MAX, DBL_MAX},
                               {0.0}, 0.1, 0.8, 0.2};
    check_true("a shift: the direction u (used) with entries DBL_MAX is refused", built(&p) == TOYLC_EINVAL);

    state_gauss_contracted(&p);
    p.n_drive = 1;
    p.drive[0] = (toylc_drive){TOYLC_DRIVE_STRAIN, {0.2, 0.1, -0.1}, HUGE_VAL, {0.0, 0.0, 0.0},
                               {DBL_MAX, 0.0, 0.0, 0.0, 0.0, 0.0}, 0.1, 0.8, 0.2};
    check_true("a strain: the tensor S (used) with an entry DBL_MAX is refused", built(&p) == TOYLC_EINVAL);
}

static void test_smoothing_lengths(void)
{
    printf("\n== a smoothing length is refused where it is squared, and not where it is not\n");
    toylc_params p;

    state_gauss_contracted(&p);
    p.smooth[0] = 1e200;
    check_true("Gaussians: a smoothing length of 1e200 (unused; its square overflows) is accepted", usable(&p));
    p.smooth[0] = NAN;
    check_true("Gaussians: a smoothing length that is NaN is refused", built(&p) == TOYLC_EINVAL);

    state_slater_spin(&p, 0.2, 3.0);
    check_true("Slaters: a smoothing length of 0.2 is accepted", usable(&p));
    state_slater_spin(&p, 1e200, 3.0);
    check_true("Slaters: a smoothing length of 1e200 (used squared; its square overflows) is refused",
               built(&p) == TOYLC_EINVAL);

    state_slater_spin(&p, 0.0, 3.0);
    p.vp_smooth = 1e200;
    check_true("no vector potential acts: vp_smooth of 1e200 (unused; its square overflows) is accepted", usable(&p));
    p.hf_moment[0][2] = 1.0;
    check_true("a hyperfine vector potential acts: vp_smooth of 1e200 is refused", built(&p) == TOYLC_EINVAL);
    p.hf_moment[0][2] = 0.0;
    p.vp_smooth = INFINITY;
    check_true("no vector potential acts: a vp_smooth that is infinite is refused", built(&p) == TOYLC_EINVAL);
}

static void test_overflowing_jets(void)
{
    printf("\n== a result that overflows is an error, not a number\n");
    static toylc_jet_out out;
    toylc_params p;
    toylc_state s;

    toylc_params_default(&p);
    p.n_rad[1] = 0;
    p.c = HUGE_VAL;
    int32_t st = toylc_build(&p, &s);
    int32_t sj = toylc_eval_jet(&s, p.X[0], 6, &out);
    check_true("a one-centre Gaussian state: the jets of order 6 are returned and all finite",
               st == TOYLC_OK && sj == TOYLC_OK && not_finite(&out) == 0);

    p.rad[0][0].expo = 1e70;
    st = toylc_build(&p, &s);
    sj = toylc_eval_jet(&s, p.X[0], 6, &out);
    printf("  (exponent 1e70: build %d, toylc_eval_jet %d, %d entries not finite)\n", (int)st, (int)sj,
           not_finite(&out));
    check_true("exponent 1e70: the state is built", st == TOYLC_OK);
    check_true("exponent 1e70: the jets of order 6, of which entries overflow, are TOYLC_EINVAL", sj == TOYLC_EINVAL);
}

int main(void)
{
    test_drive_parameters();
    test_smoothing_lengths();
    test_overflowing_jets();
    return check_report("test_guards");
}
