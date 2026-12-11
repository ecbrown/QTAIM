/*
 * qtaim_state_check.c - An Exported State Against the Source Program's Own Data
 *
 * A WFX file names one state: a root, a symmetry and a density kind. These checks test that the matrix the loader read
 * is that state's matrix in the source program's own output, and that a deliberately wrong matrix is rejected. They
 * compare arrays only; reading the source program's files is the caller's task. Every sum runs in a fixed serial
 * order, so repeated calls agree bit for bit.
 *
 * SPDX-License-Identifier: MIT
 */

#include "QTAIM.h"
#include "qtaim_internal.h"

static int qtaim_sc_finite(const double *a, size_t n)
{
    for (size_t i = 0; i < n; ++i) {
        if (!isfinite(a[i])) return 0;
    }
    return 1;
}

/* Element (i, j) of a source matrix in spinor order, from either form */
static void qtaim_sc_native(int32_t form, int32_t n, const double *re, const double *im, int32_t i, int32_t j,
                            double *out_re, double *out_im)
{
    if (form == QTAIM_STATE_NATIVE_SPINOR) {
        size_t ij = (size_t)i * (size_t)n + (size_t)j;
        *out_re = re[ij];
        *out_im = im ? im[ij] : 0.0;
        return;
    }
    *out_im = 0.0;
    if ((i & 1) != (j & 1)) {
        *out_re = 0.0;
        return;
    }
    size_t m = (size_t)(n / 2);
    *out_re = 0.5 * re[(size_t)(i / 2) * m + (size_t)(j / 2)];
}

int32_t qtaim_state_check_rdm(int32_t n_spinors, const double *wfx_re, const double *wfx_im, int32_t native_form,
                              const double *native_re, const double *native_im, const double *control_re,
                              const double *control_im, double tolerance, qtaim_state_rdm_report *report_out)
{
    if (!report_out) return QTAIM_ERR_ARG;
    memset(report_out, 0, sizeof *report_out);
    if (n_spinors < 1 || n_spinors > 46340 || !wfx_re || !wfx_im || !native_re || (!control_re && control_im) ||
        !isfinite(tolerance) || !(tolerance > 0.0)) {
        return QTAIM_ERR_ARG;
    }
    size_t nn = (size_t)n_spinors * (size_t)n_spinors, nn_native = nn;
    if (native_form == QTAIM_STATE_NATIVE_KRAMERS_PAIR) {
        if (n_spinors % 2 != 0 || native_im || control_im) return QTAIM_ERR_ARG;
        nn_native = (size_t)(n_spinors / 2) * (size_t)(n_spinors / 2);
    } else if (native_form != QTAIM_STATE_NATIVE_SPINOR) {
        return QTAIM_ERR_ARG;
    }
    if (!qtaim_sc_finite(wfx_re, nn) || !qtaim_sc_finite(wfx_im, nn) || !qtaim_sc_finite(native_re, nn_native) ||
        (native_im && !qtaim_sc_finite(native_im, nn_native)) ||
        (control_re && !qtaim_sc_finite(control_re, nn_native)) ||
        (control_im && !qtaim_sc_finite(control_im, nn_native))) {
        return QTAIM_ERR_ARG;
    }

    double diff = 0.0, control_diff = 0.0, wfx_herm = 0.0, native_herm = 0.0;
    double wfx_tr_re = 0.0, wfx_tr_im = 0.0, native_tr_re = 0.0, native_tr_im = 0.0;
    for (int32_t i = 0; i < n_spinors; ++i) {
        for (int32_t j = 0; j < n_spinors; ++j) {
            size_t ij = (size_t)i * (size_t)n_spinors + (size_t)j;
            size_t ji = (size_t)j * (size_t)n_spinors + (size_t)i;
            double n_re, n_im, nt_re, nt_im;
            qtaim_sc_native(native_form, n_spinors, native_re, native_im, i, j, &n_re, &n_im);
            qtaim_sc_native(native_form, n_spinors, native_re, native_im, j, i, &nt_re, &nt_im);
            double d = hypot(wfx_re[ij] - n_re, wfx_im[ij] - n_im);
            if (d > diff) diff = d;
            double hw = hypot(wfx_re[ij] - wfx_re[ji], wfx_im[ij] + wfx_im[ji]);
            if (hw > wfx_herm) wfx_herm = hw;
            double hn = hypot(n_re - nt_re, n_im + nt_im);
            if (hn > native_herm) native_herm = hn;
            if (control_re) {
                double c_re, c_im;
                qtaim_sc_native(native_form, n_spinors, control_re, control_im, i, j, &c_re, &c_im);
                double dc = hypot(wfx_re[ij] - c_re, wfx_im[ij] - c_im);
                if (dc > control_diff) control_diff = dc;
            }
            if (i == j) {
                wfx_tr_re += wfx_re[ij];
                wfx_tr_im += wfx_im[ij];
                native_tr_re += n_re;
                native_tr_im += n_im;
            }
        }
    }
    report_out->n_spinors = n_spinors;
    report_out->max_abs_difference = diff;
    report_out->matches = diff <= tolerance;
    report_out->control_supplied = control_re != NULL;
    report_out->control_max_abs_difference = control_diff;
    report_out->control_rejected = control_re != NULL && control_diff > tolerance;
    report_out->wfx_hermiticity = wfx_herm;
    report_out->native_hermiticity = native_herm;
    report_out->wfx_trace_re = wfx_tr_re;
    report_out->wfx_trace_im = wfx_tr_im;
    report_out->native_trace_re = native_tr_re;
    report_out->native_trace_im = native_tr_im;
    return QTAIM_OK;
}

int32_t qtaim_state_check_spectral(int32_t n, int32_t n_support, const double *d_re, const double *d_im,
                                   const double *v_re, const double *v_im, const double *occupations,
                                   double occupation_bound, int32_t n_weights, const double *weights,
                                   qtaim_state_spectral_report *report_out)
{
    if (!report_out) return QTAIM_ERR_ARG;
    memset(report_out, 0, sizeof *report_out);
    if (n < 1 || n > 46340 || n_support < 1 || n_support > n || !d_re || !d_im || !v_re || !v_im || !occupations ||
        !isfinite(occupation_bound) || !(occupation_bound > 0.0) || n_weights < 0 || (n_weights > 0 && !weights)) {
        return QTAIM_ERR_ARG;
    }
    size_t nn = (size_t)n * (size_t)n, nv = (size_t)n * (size_t)n_support;
    if (!qtaim_sc_finite(d_re, nn) || !qtaim_sc_finite(d_im, nn) || !qtaim_sc_finite(v_re, nv) ||
        !qtaim_sc_finite(v_im, nv) || !qtaim_sc_finite(occupations, (size_t)n_support) ||
        (n_weights > 0 && !qtaim_sc_finite(weights, (size_t)n_weights))) {
        return QTAIM_ERR_ARG;
    }

    /* the l1 norm of the negative occupations, accumulated as a positive number so that it is +0 when there are none */
    double occ_min = occupations[0], occ_max = occupations[0], negative_l1 = 0.0;
    int32_t n_negative = 0;
    for (int32_t k = 0; k < n_support; ++k) {
        double w = occupations[k];
        if (w < occ_min) occ_min = w;
        if (w > occ_max) occ_max = w;
        if (w < 0.0) {
            ++n_negative;
            negative_l1 -= w;
        }
    }
    /* the Frobenius norm as scale * sqrt(ssq), as LAPACK's dnrm2 does, so that it cannot overflow before the norm does */
    double d_scale = 0.0, residual_max = 0.0, fro_scale = 0.0, fro_ssq = 1.0;
    for (int32_t i = 0; i < n; ++i) {
        for (int32_t j = 0; j < n; ++j) {
            size_t ij = (size_t)i * (size_t)n + (size_t)j;
            double r_re = 0.0, r_im = 0.0;
            for (int32_t k = 0; k < n_support; ++k) {
                double a = v_re[(size_t)i * (size_t)n_support + (size_t)k];
                double b = v_im[(size_t)i * (size_t)n_support + (size_t)k];
                double c = v_re[(size_t)j * (size_t)n_support + (size_t)k];
                double d = v_im[(size_t)j * (size_t)n_support + (size_t)k];
                /* V(i,k) occ(k) conj(V(j,k)) */
                r_re += occupations[k] * (a * c + b * d);
                r_im += occupations[k] * (b * c - a * d);
            }
            double m = hypot(d_re[ij], d_im[ij]);
            if (m > d_scale) d_scale = m;
            double e_re = r_re - d_re[ij], e_im = r_im - d_im[ij];
            double e = hypot(e_re, e_im);
            if (e > residual_max) residual_max = e;
            const double parts[2] = {fabs(e_re), fabs(e_im)};
            for (int q = 0; q < 2; ++q) {
                if (parts[q] == 0.0) continue;
                if (fro_scale < parts[q]) {
                    fro_ssq = 1.0 + fro_ssq * (fro_scale / parts[q]) * (fro_scale / parts[q]);
                    fro_scale = parts[q];
                } else {
                    fro_ssq += (parts[q] / fro_scale) * (parts[q] / fro_scale);
                }
            }
        }
    }
    double weight_sum = 0.0;
    int32_t n_negative_weights = 0;
    for (int32_t k = 0; k < n_weights; ++k) {
        if (weights[k] < 0.0) {
            ++n_negative_weights;
            weight_sum += weights[k];
        }
    }
    double bound = 100.0 * DBL_EPSILON * (double)n * fmax(1.0, d_scale);
    double residual_frobenius = fro_scale * sqrt(fro_ssq);
    report_out->n_negative_occupations = n_negative;
    report_out->occupation_min = occ_min;
    report_out->occupation_max = occ_max;
    report_out->negative_occupation_l1 = negative_l1;
    report_out->occupations_admissible = negative_l1 <= occupation_bound && occ_min >= -occupation_bound;
    report_out->residual_max = residual_max;
    report_out->residual_frobenius = residual_frobenius;
    report_out->residual_bound = bound;
    report_out->within_bound = residual_max <= bound && residual_frobenius <= bound;
    report_out->n_negative_weights = n_negative_weights;
    report_out->negative_weight_sum = weight_sum;
    return QTAIM_OK;
}
