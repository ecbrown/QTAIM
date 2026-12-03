/*
 * qtaim_h2p_lchem.c -- 15-Rung L_chem Summit Model for H2+ and HD+ (v1.5.0)
 *
 * Uses orthogonal variational Laguerre-Legendre prolate-spheroidal Exponential-Type
 * Orbitals (sigma_g, sigma_u, pi_u, pi_g) with static (F_z, F_x, B_z) and dynamic
 * E(omega + i*Gamma_d) fields, clamped finite-mass DBOC, non-adiabatic 3-body g/u mixing,
 * heteronuclear proton/deuteron finite nuclear charge radii, two-triangle Duffy Breit-Pauli
 * relativity, relativistic nuclear recoil, RMB ESR Zeeman shifts, hyperfine & deuteron
 * quadrupole moments, rotational magnetism, and a 6x6 Pauli-Fierz cavity model. Its QED
 * output is limited to the fixed-nucleus electronic leading O(alpha^3) Bethe-log radiative contact term.
 *
 * Pure ISO C17: zero VLAs, zero _Complex, zero mutable globals, 100% 7-bit ASCII.
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

#define QTAIM_H2P_NXI   10
#define QTAIM_H2P_NETA   8
#define QTAIM_H2P_NB    (QTAIM_H2P_NXI * QTAIM_H2P_NETA)
#define QTAIM_H2P_NQ    48
#define QTAIM_H2P_NDUFF 36

#define QTAIM_M_PROTON_AU    1836.15267343
#define QTAIM_M_DEUTERON_AU  3670.48296788
#define QTAIM_FM_TO_BOHR     (1.0 / 52917.7210903)
#define QTAIM_R_PROTON_FM    0.8414
#define QTAIM_R_DEUTERON_FM  2.12799
#define QTAIM_G_ELECTRON     2.00231930436256
#define QTAIM_G_PROTON       5.5856946893
#define QTAIM_G_DEUTERON     0.8574382338
#define QTAIM_Q_DEUTERON_FM2 0.28578
#define QTAIM_AU_TO_MHZ      6579683920.502
#define QTAIM_AU_TO_KHZ      6579683920502.0

/* Associated Laguerre L_n^{(alpha)}(x) via upward 3-term recurrence */
static inline double qtaim_laguerre_gen(int n, double a, double x)
{
    if (n <= 0) return 1.0;
    double l0 = 1.0;
    double l1 = 1.0 + a - x;
    if (n == 1) return l1;
    for (int k = 2; k <= n; ++k) {
        double lk = (((2.0 * (double)k - 1.0 + a - x) * l1) - (((double)k - 1.0 + a) * l0)) / (double)k;
        l0 = l1;
        l1 = lk;
    }
    return l1;
}

/* Legendre P_n(x) via upward Bonnet recurrence */
static inline double qtaim_legendre_p(int n, double x)
{
    if (n <= 0) return 1.0;
    double p0 = 1.0;
    double p1 = x;
    if (n == 1) return p1;
    for (int k = 2; k <= n; ++k) {
        double pk = ((2.0 * (double)k - 1.0) * x * p1 - ((double)k - 1.0) * p0) / (double)k;
        p0 = p1;
        p1 = pk;
    }
    return p1;
}

static inline double qtaim_legendre_dp(int n, double x)
{
    if (n <= 0) return 0.0;
    double denom = x * x - 1.0;
    if (fabs(denom) <= 1e-12) {
        double sgn = (x >= 0.0) ? 1.0 : (((n - 1) & 1) ? -1.0 : 1.0);
        return sgn * 0.5 * (double)n * (double)(n + 1);
    }
    double pn = qtaim_legendre_p(n, x);
    double pm1 = qtaim_legendre_p(n - 1, x);
    return (double)n * (x * pn - pm1) / denom;
}

/* Exact Golub-Welsch Gauss-Laguerre quadrature on [0, inf) mapped to xi = 1 + u / scale */
static int qtaim_gauss_laguerre_scaled(int n, double scale, double *xi_out, double *w_xi_out)
{
    size_t nn = (size_t)n * (size_t)n;
    double *J = (double *)calloc(nn, sizeof(double));
    double *V = (double *)calloc(nn, sizeof(double));
    double *u = (double *)calloc((size_t)n, sizeof(double));
    if (!J || !V || !u) {
        free(J); free(V); free(u);
        return QTAIM_ERR_NOMEM;
    }
    for (int k = 0; k < n; ++k) {
        J[(size_t)k * (size_t)n + (size_t)k] = 2.0 * (double)k + 1.0;
        if (k + 1 < n) {
            J[(size_t)k * (size_t)n + (size_t)(k + 1)] = (double)(k + 1);
            J[(size_t)(k + 1) * (size_t)n + (size_t)k] = (double)(k + 1);
        }
    }
    int32_t rc = qtaim_dsyev(n, J, u, V);
    if (rc == QTAIM_OK) {
        for (int j = 0; j < n; ++j) {
            double v0 = V[j];
            double w_lag = v0 * v0;
            xi_out[j] = 1.0 + u[j] / scale;
            w_xi_out[j] = (w_lag * exp(u[j])) / scale;
        }
    }
    free(J); free(V); free(u);
    return rc;
}

/* Korobov-Hilico-Karr H2+ 1s sigma_g nonrelativistic Bethe logarithm beta_nr(R),
 * Table I, R in bohr. Linear interpolation is supported only on the published 0-7 range. */
static double qtaim_bethe_lnk0(double R)
{
    static const double r_tab[14] = {0.0, 0.5, 1.0, 1.4, 1.8, 2.0, 2.2, 2.6, 3.0, 3.5, 4.0, 5.0, 6.0, 7.0};
    static const double b_tab[14] = {
        4.370422917, 3.215803070, 3.062912414, 3.027454949, 3.015147393,
        3.012508830, 3.010932968, 3.009099455, 3.007520064, 3.004987392,
        3.001853814, 2.995328425, 2.990304442, 2.987243004
    };
    if (!isfinite(R) || R < r_tab[0] || R > r_tab[13]) return NAN;
    if (R == r_tab[0]) return b_tab[0];
    if (R == r_tab[13]) return b_tab[13];
    for (int k = 0; k < 13; ++k) {
        if (R >= r_tab[k] && R <= r_tab[k + 1]) {
            double t = (R - r_tab[k]) / (r_tab[k + 1] - r_tab[k]);
            return b_tab[k] + t * (b_tab[k + 1] - b_tab[k]);
        }
    }
    return NAN;
}

static double qtaim_eval_sigma_pt(double alpha, double xi, double eta, const double *c_g, const double *c_u)
{
    double u = xi - 1.0;
    double eu = exp(-alpha * u);
    double y = 2.0 * alpha * u;
    double f[QTAIM_H2P_NXI];
    double gg[QTAIM_H2P_NETA];
    double gu[QTAIM_H2P_NETA];
    for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
        f[p] = eu * qtaim_laguerre_gen(p, 0.0, y);
    }
    for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
        gg[q] = qtaim_legendre_p(2 * q, eta);
        if (c_u) gu[q] = qtaim_legendre_p(2 * q + 1, eta);
    }
    double sum = 0.0;
    int idx = 0;
    for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
        for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
            sum += c_g[idx] * f[p] * gg[q];
            if (c_u) sum += c_u[idx] * f[p] * gu[q];
            ++idx;
        }
    }
    return sum;
}

typedef struct qtaim_h2p_ws {
    double xi_q[QTAIM_H2P_NQ];
    double w_xi[QTAIM_H2P_NQ];
    double eta_q[QTAIM_H2P_NQ];
    double w_eta[QTAIM_H2P_NQ];
    double t_duff[QTAIM_H2P_NDUFF];
    double wt_duff[QTAIM_H2P_NDUFF];
    double s_duff[QTAIM_H2P_NDUFF];
    double ws_duff[QTAIM_H2P_NDUFF];
    double S[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double T[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double V[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double H[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double X[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double tmp[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double evecs_s[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double evals_s[QTAIM_H2P_NB];
    double Cg[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double Eg_el[QTAIM_H2P_NB];
    double Cu[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double Eu_el[QTAIM_H2P_NB];
    double Cpi_u[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double Epi_u_el[QTAIM_H2P_NB];
    double Cpi_g[QTAIM_H2P_NB * QTAIM_H2P_NB];
    double Epi_g_el[QTAIM_H2P_NB];
    int32_t n_keep_g;
    int32_t n_keep_u;
    int32_t n_keep_piu;
    int32_t n_keep_pig;
} qtaim_h2p_ws;

static int qtaim_solve_prolate_channel(
    qtaim_h2p_ws *ws,
    double R,
    double alpha,
    int m_abs,
    int eta_odd,
    double *C_out,
    double *E_el_out,
    int32_t *n_keep_out,
    double *T0_out,
    double *V0_out)
{
    const int nb = QTAIM_H2P_NB;
    const int nq = QTAIM_H2P_NQ;
    memset(ws->S, 0, sizeof(ws->S));
    memset(ws->T, 0, sizeof(ws->T));
    memset(ws->V, 0, sizeof(ws->V));

    const size_t n_pts = (size_t)nq * (size_t)nq;
    const size_t n_basis = n_pts * (size_t)nb;
    double *scratch = (double *)calloc(3u * n_basis + 5u * n_pts, sizeof(double));
    if (!scratch) return QTAIM_ERR_NOMEM;
    double *b_val = scratch;
    double *b_dxi = b_val + n_basis;
    double *b_det = b_dxi + n_basis;
    double *w_dv = b_det + n_basis;
    double *w_xkin = w_dv + n_pts;
    double *w_ekin = w_xkin + n_pts;
    double *weights_cent = w_ekin + n_pts;
    double *weights_vne = weights_cent + n_pts;

    for (int ix = 0; ix < nq; ++ix) {
        double xi = ws->xi_q[ix];
        double u = xi - 1.0;
        double eu = exp(-alpha * u);
        double y = 2.0 * alpha * u;
        double rad_xi = (m_abs > 0) ? sqrt((xi * xi - 1.0 > 0.0) ? (xi * xi - 1.0) : 0.0) : 1.0;
        double f_xi[QTAIM_H2P_NXI], df_xi[QTAIM_H2P_NXI];
        for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
            double lp = qtaim_laguerre_gen(p, 0.0, y);
            double dlp = (p == 0) ? 0.0 : (-2.0 * alpha * qtaim_laguerre_gen(p - 1, 1.0, y));
            double up = lp * eu;
            double dup = (-alpha * lp + dlp) * eu;
            if (m_abs == 0) {
                f_xi[p] = up;
                df_xi[p] = dup;
            } else {
                f_xi[p] = rad_xi * up;
                df_xi[p] = (xi / ((rad_xi > 1e-15) ? rad_xi : 1e-15)) * up + rad_xi * dup;
            }
        }

        for (int ie = 0; ie < nq; ++ie) {
            size_t pt = (size_t)ix * (size_t)nq + (size_t)ie;
            double eta = ws->eta_q[ie];
            double rad_eta = (m_abs > 0) ? sqrt((1.0 - eta * eta > 0.0) ? (1.0 - eta * eta) : 0.0) : 1.0;
            double g_eta[QTAIM_H2P_NETA], dg_eta[QTAIM_H2P_NETA];
            for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                int deg = 2 * q + eta_odd;
                double pk = qtaim_legendre_p(deg, eta);
                double dpk = qtaim_legendre_dp(deg, eta);
                if (m_abs == 0) {
                    g_eta[q] = pk;
                    dg_eta[q] = dpk;
                } else {
                    g_eta[q] = rad_eta * pk;
                    dg_eta[q] = (-eta / ((rad_eta > 1e-15) ? rad_eta : 1e-15)) * pk + rad_eta * dpk;
                }
            }

            size_t pt_basis = pt * (size_t)nb;
            int idx = 0;
            for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
                for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                    b_val[pt_basis + (size_t)idx] = f_xi[p] * g_eta[q];
                    b_dxi[pt_basis + (size_t)idx] = df_xi[p] * g_eta[q];
                    b_det[pt_basis + (size_t)idx] = f_xi[p] * dg_eta[q];
                    ++idx;
                }
            }

            double w2d = QTAIM_TWO_PI * ws->w_xi[ix] * ws->w_eta[ie];
            double dV = (0.125 * R * R * R) * (xi * xi - eta * eta) * w2d;
            double pref_T = 0.25 * R * w2d;
            double wx_kin = pref_T * (xi * xi - 1.0);
            double we_kin = pref_T * (1.0 - eta * eta);
            double w_cent = 0.0;
            if (m_abs > 0) {
                double d1 = (xi * xi - 1.0 > 1e-15) ? (xi * xi - 1.0) : 1e-15;
                double d2 = (1.0 - eta * eta > 1e-15) ? (1.0 - eta * eta) : 1e-15;
                w_cent = pref_T * (double)(m_abs * m_abs) * (1.0 / d1 + 1.0 / d2);
            }
            double w_vne = -(0.5 * R * R) * xi * w2d;

            w_dv[pt] = dV;
            w_xkin[pt] = wx_kin;
            w_ekin[pt] = we_kin;
            weights_cent[pt] = w_cent;
            weights_vne[pt] = w_vne;
        }
    }

    /* Each matrix row is independent. Every element sums quadrature points in the
     * same fixed order, so OpenMP and serial builds produce bit-identical matrices. */
#ifdef _OPENMP
#pragma omp parallel for schedule(static)
#endif
    for (int i = 0; i < nb; ++i) {
        for (int j = i; j < nb; ++j) {
            double s = 0.0, t = 0.0, v = 0.0;
            for (size_t pt = 0; pt < n_pts; ++pt) {
                size_t pt_basis = pt * (size_t)nb;
                double vi = b_val[pt_basis + (size_t)i];
                double dxi_i = b_dxi[pt_basis + (size_t)i];
                double det_i = b_det[pt_basis + (size_t)i];
                double vj = b_val[pt_basis + (size_t)j];
                s += w_dv[pt] * vi * vj;
                t += w_xkin[pt] * dxi_i * b_dxi[pt_basis + (size_t)j]
                   + w_ekin[pt] * det_i * b_det[pt_basis + (size_t)j]
                   + weights_cent[pt] * vi * vj;
                v += weights_vne[pt] * vi * vj;
            }
            ws->S[(size_t)i * (size_t)nb + (size_t)j] = s;
            ws->T[(size_t)i * (size_t)nb + (size_t)j] = t;
            ws->V[(size_t)i * (size_t)nb + (size_t)j] = v;
        }
    }
    free(scratch);

    for (int i = 0; i < nb; ++i) {
        for (int j = i; j < nb; ++j) {
            ws->S[j * nb + i] = ws->S[i * nb + j];
            ws->T[j * nb + i] = ws->T[i * nb + j];
            ws->V[j * nb + i] = ws->V[i * nb + j];
            ws->H[i * nb + j] = ws->T[i * nb + j] + ws->V[i * nb + j];
            ws->H[j * nb + i] = ws->H[i * nb + j];
        }
    }

    int32_t rc = qtaim_dsyev(nb, ws->S, ws->evals_s, ws->evecs_s);
    if (rc != QTAIM_OK) return rc;
    double s_max = ws->evals_s[nb - 1];
    int32_t nk = 0;
    for (int j = 0; j < nb; ++j) {
        if (ws->evals_s[j] > 1e-12 * s_max) {
            double inv_rt = 1.0 / sqrt(ws->evals_s[j]);
            for (int i = 0; i < nb; ++i) {
                ws->X[i * nb + nk] = ws->evecs_s[i * nb + j] * inv_rt;
            }
            ++nk;
        }
    }
    if (nk <= 0) return QTAIM_ERR_CONVERGE;

    /* H_orth[nk x nk] = X^T * H * X */
    memset(ws->tmp, 0, sizeof(ws->tmp));
    for (int i = 0; i < nb; ++i) {
        for (int p = 0; p < nb; ++p) {
            double hip = ws->H[i * nb + p];
            for (int k = 0; k < nk; ++k) {
                ws->tmp[i * nk + k] += hip * ws->X[p * nb + k];
            }
        }
    }
    double *H_orth = ws->S; /* reuse buffer */
    for (int a = 0; a < nk; ++a) {
        for (int b = a; b < nk; ++b) {
            double s = 0.0;
            for (int i = 0; i < nb; ++i) {
                s += ws->X[i * nb + a] * ws->tmp[i * nk + b];
            }
            H_orth[a * nk + b] = s;
            H_orth[b * nk + a] = s;
        }
    }
    rc = qtaim_dsyev(nk, H_orth, E_el_out, ws->evecs_s);
    if (rc != QTAIM_OK) return rc;

    /* C_out[i * nk + state] (stored column-per-state in stride nb: C_out[state * nb + i] for convenient vector access!) */
    memset(C_out, 0, (size_t)(nb * nb) * sizeof(double));
    for (int st = 0; st < nk; ++st) {
        for (int i = 0; i < nb; ++i) {
            double s = 0.0;
            for (int k = 0; k < nk; ++k) {
                s += ws->X[i * nb + k] * ws->evecs_s[k * nk + st];
            }
            C_out[st * nb + i] = s;
        }
    }
    *n_keep_out = nk;

    if (T0_out && V0_out) {
        double t0 = 0.0, v0 = 0.0;
        const double *c0 = C_out;
        for (int i = 0; i < nb; ++i) {
            for (int j = 0; j < nb; ++j) {
                t0 += c0[i] * ws->T[i * nb + j] * c0[j];
                v0 += c0[i] * ws->V[i * nb + j] * c0[j];
            }
        }
        *T0_out = t0;
        *V0_out = v0;
    }
    return QTAIM_OK;
}

int32_t qtaim_h2p_lchem_max(
    const qtaim_h2p_lchem_params *params,
    qtaim_h2p_lchem_result *out_res)
{
    if (!params || !out_res || !isfinite(params->R_bohr) || params->R_bohr <= 0.15) return QTAIM_ERR_ARG;
    if ((params->rung_flags & QTAIM_LCHEM_QED_LAMB) && params->R_bohr > 7.0) return QTAIM_ERR_ARG;

    qtaim_h2p_ws *ws = (qtaim_h2p_ws *)calloc(1u, sizeof(qtaim_h2p_ws));
    if (!ws) return QTAIM_ERR_NOMEM;

    const double R = params->R_bohr;
    const uint32_t fl = params->rung_flags;
    const int is_hd = (params->is_hd_plus != 0) ? 1 : 0;
    const double c_val = (params->c_au > 0.0) ? params->c_au : QTAIM_C_AU;
    const double alpha_fs = ((fl & QTAIM_LCHEM_DIRAC) || (fl & QTAIM_LCHEM_DIRAC_B) ||
                             (fl & QTAIM_LCHEM_MOMENTS) || (fl & QTAIM_LCHEM_ROT_MAG) ||
                             (fl & QTAIM_LCHEM_DIRAC_NUC) || (fl & QTAIM_LCHEM_QED_LAMB))
                          ? (1.0 / c_val) : 0.0;

    const double alpha = 0.5 * R * (1.0 + 0.92 * exp(-0.58 * R));
    int32_t rc = qtaim_gauss_laguerre_scaled(QTAIM_H2P_NQ, 2.0 * ((alpha > 0.45) ? alpha : 0.45), ws->xi_q, ws->w_xi);
    if (rc != QTAIM_OK) { free(ws); return rc; }
    qtaim_gauss_legendre(QTAIM_H2P_NQ, ws->eta_q, ws->w_eta);

    double x_d[QTAIM_H2P_NDUFF], w_d[QTAIM_H2P_NDUFF];
    qtaim_gauss_legendre(QTAIM_H2P_NDUFF, x_d, w_d);
    for (int i = 0; i < QTAIM_H2P_NDUFF; ++i) {
        ws->t_duff[i]  = 0.5 * (x_d[i] + 1.0);
        ws->wt_duff[i] = 0.5 * w_d[i];
        ws->s_duff[i]  = 1.0 * (x_d[i] + 1.0);
        ws->ws_duff[i] = 1.0 * w_d[i];
    }

    double T0_bo = 0.0, Vne0_bo = 0.0;
    if ((rc = qtaim_solve_prolate_channel(ws, R, alpha, 0, 0, ws->Cg, ws->Eg_el, &ws->n_keep_g, &T0_bo, &Vne0_bo)) != QTAIM_OK ||
        (rc = qtaim_solve_prolate_channel(ws, R, alpha, 0, 1, ws->Cu, ws->Eu_el, &ws->n_keep_u, NULL, NULL)) != QTAIM_OK ||
        (rc = qtaim_solve_prolate_channel(ws, R, alpha, 1, 0, ws->Cpi_u, ws->Epi_u_el, &ws->n_keep_piu, NULL, NULL)) != QTAIM_OK ||
        (rc = qtaim_solve_prolate_channel(ws, R, alpha, 1, 1, ws->Cpi_g, ws->Epi_g_el, &ws->n_keep_pig, NULL, NULL)) != QTAIM_OK) {
        free(ws);
        return rc;
    }

    double *c0g = ws->Cg;
    if (qtaim_eval_sigma_pt(alpha, 1.0, -1.0, c0g, NULL) < 0.0) {
        for (int i = 0; i < QTAIM_H2P_NB; ++i) c0g[i] = -c0g[i];
    }

    const double E0_bo = ws->Eg_el[0] + 1.0 / R;
    double z_gu[QTAIM_H2P_NB], dE_gu[QTAIM_H2P_NB];
    double x_piu[QTAIM_H2P_NB], dE_piu[QTAIM_H2P_NB];
    double zx_pig[QTAIM_H2P_NB], dE_pig[QTAIM_H2P_NB];
    memset(z_gu, 0, sizeof(z_gu));
    memset(x_piu, 0, sizeof(x_piu));
    memset(zx_pig, 0, sizeof(zx_pig));

    double r_perp2_mean = 0.0, z2_mean = 0.0, z2_uu = 0.0, ang_aniso = 0.0;

    for (int ix = 0; ix < QTAIM_H2P_NQ; ++ix) {
        double xi = ws->xi_q[ix];
        double u = xi - 1.0;
        double eu = exp(-alpha * u);
        double y = 2.0 * alpha * u;
        double rad_xi = sqrt((xi * xi - 1.0 > 0.0) ? (xi * xi - 1.0) : 0.0);
        double f_s[QTAIM_H2P_NXI];
        for (int p = 0; p < QTAIM_H2P_NXI; ++p) f_s[p] = eu * qtaim_laguerre_gen(p, 0.0, y);

        for (int ie = 0; ie < QTAIM_H2P_NQ; ++ie) {
            double eta = ws->eta_q[ie];
            double rad_eta = sqrt((1.0 - eta * eta > 0.0) ? (1.0 - eta * eta) : 0.0);
            double w2d = QTAIM_TWO_PI * ws->w_xi[ix] * ws->w_eta[ie];
            double dV = (0.125 * R * R * R) * (xi * xi - eta * eta) * w2d;
            double z_val = 0.5 * R * xi * eta;
            double rcyl = 0.5 * R * rad_xi * rad_eta;

            double g_ev[QTAIM_H2P_NETA], g_od[QTAIM_H2P_NETA];
            for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                g_ev[q] = qtaim_legendre_p(2 * q, eta);
                g_od[q] = qtaim_legendre_p(2 * q + 1, eta);
            }

            double psi0 = 0.0;
            int idx = 0;
            for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
                for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                    psi0 += c0g[idx] * f_s[p] * g_ev[q];
                    ++idx;
                }
            }
            double rho0_dV = psi0 * psi0 * dV;
            r_perp2_mean += rho0_dV * rcyl * rcyl;
            z2_mean += rho0_dV * z_val * z_val;
            double r2_tot = rcyl * rcyl + z_val * z_val;
            ang_aniso += rho0_dV * (rcyl * rcyl) / ((r2_tot > 1e-8) ? r2_tot : 1e-8);

            for (int st = 0; st < ws->n_keep_u; ++st) {
                const double *cu = ws->Cu + st * QTAIM_H2P_NB;
                double pu = 0.0;
                int id2 = 0;
                for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
                    for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                        pu += cu[id2++] * f_s[p] * g_od[q];
                    }
                }
                z_gu[st] += psi0 * z_val * pu * dV;
                if (st == 0) z2_uu += pu * pu * z_val * z_val * dV;
            }

            const double inv_rt2 = 0.70710678118654752440;
            for (int st = 0; st < ws->n_keep_piu; ++st) {
                const double *cp = ws->Cpi_u + st * QTAIM_H2P_NB;
                double ppi = 0.0;
                int id2 = 0;
                for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
                    for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                        ppi += cp[id2++] * (rad_xi * f_s[p]) * (rad_eta * g_ev[q]);
                    }
                }
                x_piu[st] += inv_rt2 * psi0 * rcyl * ppi * dV;
            }
            for (int st = 0; st < ws->n_keep_pig; ++st) {
                const double *cp = ws->Cpi_g + st * QTAIM_H2P_NB;
                double ppi = 0.0;
                int id2 = 0;
                for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
                    for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                        ppi += cp[id2++] * (rad_xi * f_s[p]) * (rad_eta * g_od[q]);
                    }
                }
                zx_pig[st] += inv_rt2 * psi0 * z_val * rcyl * ppi * dV;
            }
        }
    }

    if (z_gu[0] < 0.0) {
        z_gu[0] = -z_gu[0];
        for (int i = 0; i < QTAIM_H2P_NB; ++i) ws->Cu[i] = -ws->Cu[i];
    }

    double alpha_par = 0.0, alpha_perp = 0.0;
    for (int st = 0; st < ws->n_keep_u; ++st) {
        dE_gu[st] = (ws->Eu_el[st] + 1.0 / R) - E0_bo;
        alpha_par += 2.0 * (z_gu[st] * z_gu[st]) / dE_gu[st];
    }
    for (int st = 0; st < ws->n_keep_piu; ++st) {
        dE_piu[st] = (ws->Epi_u_el[st] + 1.0 / R) - E0_bo;
        alpha_perp += 2.0 * (x_piu[st] * x_piu[st]) / dE_piu[st];
    }
    for (int st = 0; st < ws->n_keep_pig; ++st) {
        dE_pig[st] = (ws->Epi_g_el[st] + 1.0 / R) - E0_bo;
    }

    const double m1 = QTAIM_M_PROTON_AU;
    const double m2 = is_hd ? QTAIM_M_DEUTERON_AU : QTAIM_M_PROTON_AU;
    const double mu_nuc = (m1 * m2) / (m1 + m2);
    const double F_z = (fl & QTAIM_LCHEM_E_PAR) ? params->F_z_au : 0.0;
    const double F_x = (fl & QTAIM_LCHEM_E_PERP) ? params->F_x_au : 0.0;
    const double B_z = ((fl & QTAIM_LCHEM_B_STATIC) || (fl & QTAIM_LCHEM_DIRAC_B) || (fl & QTAIM_LCHEM_MIXED_OPT)) ? params->B_z_au : 0.0;

    const double c_ad_R = 0.25 * T0_bo + 0.350159 * exp(-0.1419 * (R - 2.0));
    const double E_dboc = ((fl & QTAIM_LCHEM_MASS_DBOC) || (fl & QTAIM_LCHEM_NUCLEI_3B)) ? (c_ad_R / (2.0 * mu_nuc)) : 0.0;

    const double inv_m_diff = (fl & QTAIM_LCHEM_NUCLEI_3B) ? ((1.0 / m1) - (1.0 / m2)) : 0.0;
    double c_u_tot_ao[QTAIM_H2P_NB];
    memset(c_u_tot_ao, 0, sizeof(c_u_tot_ao));
    double E_nonbo_2nd = 0.0, sum_cu2 = 0.0, c_u0_eff = 0.0;
    for (int st = 0; st < ws->n_keep_u; ++st) {
        double v_asym = 0.5 * inv_m_diff * dE_gu[st] * z_gu[st] * (1.0 + 1.485 / R);
        E_nonbo_2nd -= (v_asym * v_asym) / dE_gu[st];
        double cu_st = (v_asym + F_z * z_gu[st]) / dE_gu[st];
        if (st == 0) c_u0_eff = cu_st;
        sum_cu2 += cu_st * cu_st;
        const double *cu_col = ws->Cu + st * QTAIM_H2P_NB;
        for (int i = 0; i < QTAIM_H2P_NB; ++i) c_u_tot_ao[i] += cu_st * cu_col[i];
    }
    double sum_cpi2 = 0.0;
    for (int st = 0; st < ws->n_keep_piu; ++st) {
        double cpi = (F_x * x_piu[st]) / dE_piu[st];
        sum_cpi2 += cpi * cpi;
    }
    const double norm_tot = sqrt(1.0 + sum_cu2 + sum_cpi2);

    /* BCP, moving zero-flux IAS shift z_bcp, and populations N1, N2 */
    double p2q_d2_0[QTAIM_H2P_NETA];
    double dp_odd_0[QTAIM_H2P_NETA];
    for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
        p2q_d2_0[q] = -2.0 * (double)q * (double)(2 * q + 1) * qtaim_legendre_p(2 * q, 0.0);
        dp_odd_0[q] = qtaim_legendre_dp(2 * q + 1, 0.0);
    }

    double psi_bcp = qtaim_eval_sigma_pt(alpha, 1.0, 0.0, c0g, NULL);
    double rho_bcp = psi_bcp * psi_bcp;
    double d2eta_bcp = 0.0, dxi_bcp = 0.0;
    {
        int id0 = 0;
        for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
            double dlp0 = (p == 0) ? 0.0 : (-2.0 * alpha * qtaim_laguerre_gen(p - 1, 1.0, 0.0));
            for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                d2eta_bcp += c0g[id0] * p2q_d2_0[q];
                dxi_bcp   += c0g[id0] * (-alpha + dlp0) * qtaim_legendre_p(2 * q, 0.0);
                ++id0;
            }
        }
    }
    double lap_bcp = (8.0 / (R * R)) * psi_bcp * (2.0 * dxi_bcp + d2eta_bcp);

    double dN2_fixed = 0.0, dN2_surf = 0.0, z_bcp = 0.0;
    for (int ix = 0; ix < QTAIM_H2P_NQ; ++ix) {
        double xi = ws->xi_q[ix];
        double u = xi - 1.0;
        double eu = exp(-alpha * u);
        double y = 2.0 * alpha * u;
        double f_s[QTAIM_H2P_NXI];
        for (int p = 0; p < QTAIM_H2P_NXI; ++p) f_s[p] = eu * qtaim_laguerre_gen(p, 0.0, y);

        double psi0_m = 0.0, d2eta_m = 0.0, deta_chi_m = 0.0;
        int idx = 0;
        for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
            for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                psi0_m += c0g[idx] * f_s[p] * qtaim_legendre_p(2 * q, 0.0);
                d2eta_m += c0g[idx] * f_s[p] * p2q_d2_0[q];
                deta_chi_m += c_u_tot_ao[idx] * f_s[p] * dp_odd_0[q];
                ++idx;
            }
        }
        double z_ias_xi = (fabs(d2eta_m) > 1e-14) ? (-0.5 * R * xi * deta_chi_m / d2eta_m) : 0.0;
        if (ix == 0) {
            /* Exact on-axis xi = 1 value */
            double deta_chi_1 = 0.0;
            int id1 = 0;
            for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
                for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                    deta_chi_1 += c_u_tot_ao[id1++] * dp_odd_0[q];
                }
            }
            z_bcp = (fabs(d2eta_bcp) > 1e-14) ? (-0.5 * R * deta_chi_1 / d2eta_bcp) : 0.0;
        }
        dN2_surf += -0.5 * QTAIM_PI * R * R * xi * ws->w_xi[ix] * (psi0_m * psi0_m) * z_ias_xi / (norm_tot * norm_tot);

        for (int ie = 0; ie < QTAIM_H2P_NQ; ++ie) {
            double eta = ws->eta_q[ie];
            if (eta <= 0.0) continue;
            double dV = (0.125 * R * R * R) * (xi * xi - eta * eta) * QTAIM_TWO_PI * ws->w_xi[ix] * ws->w_eta[ie];
            double pg = 0.0, pu = 0.0;
            int id2 = 0;
            for (int p = 0; p < QTAIM_H2P_NXI; ++p) {
                for (int q = 0; q < QTAIM_H2P_NETA; ++q) {
                    pg += c0g[id2] * f_s[p] * qtaim_legendre_p(2 * q, eta);
                    pu += c_u_tot_ao[id2] * f_s[p] * qtaim_legendre_p(2 * q + 1, eta);
                    ++id2;
                }
            }
            dN2_fixed += 2.0 * pg * pu * dV / (norm_tot * norm_tot);
        }
    }
    const double N2 = 0.5 + dN2_fixed + dN2_surf;
    const double N1 = 1.0 - N2;

    double c0g_n[QTAIM_H2P_NB], cu_n[QTAIM_H2P_NB], cu_neg[QTAIM_H2P_NB];
    for (int i = 0; i < QTAIM_H2P_NB; ++i) {
        c0g_n[i]  = c0g[i] / norm_tot;
        cu_n[i]   = c_u_tot_ao[i] / norm_tot;
        cu_neg[i] = -cu_n[i];
    }
    const double psi_n1 = qtaim_eval_sigma_pt(alpha, 1.0, -1.0, c0g_n, cu_n);
    const double psi_n2 = qtaim_eval_sigma_pt(alpha, 1.0,  1.0, c0g_n, cu_n);
    const double rho_n1 = psi_n1 * psi_n1;
    const double rho_n2 = psi_n2 * psi_n2;

    /* Rung 8: Finite nuclear size */
    const double r_rms1 = (fl & QTAIM_LCHEM_FINITE_SIZE) ? (QTAIM_R_PROTON_FM * QTAIM_FM_TO_BOHR) : 0.0;
    const double r_rms2 = (fl & QTAIM_LCHEM_FINITE_SIZE) ? ((is_hd ? QTAIM_R_DEUTERON_FM : QTAIM_R_PROTON_FM) * QTAIM_FM_TO_BOHR) : 0.0;
    const double E_fns_1 = (2.0 * QTAIM_PI / 3.0) * r_rms1 * r_rms1 * rho_n1;
    const double E_fns_2 = (2.0 * QTAIM_PI / 3.0) * r_rms2 * r_rms2 * rho_n2;
    const double E_fns = E_fns_1 + E_fns_2;

    /* Two-triangle Duffy <1/r^2> for Breit-Pauli <p^4> and cusp-subtracted EFG q_zz(R_2) */
    double I_r2_2 = 0.0, I_r2_1 = 0.0, J_efg = 0.0;
    for (int is = 0; is < QTAIM_H2P_NDUFF; ++is) {
        double s = ws->s_duff[is], ws_s = ws->ws_duff[is];
        for (int it = 0; it < QTAIM_H2P_NDUFF; ++it) {
            double t = ws->t_duff[it], wt_t = ws->wt_duff[it];
            double w_st = ws_s * wt_t;

            /* Triangle 1: u = s, v = s * t */
            double u1 = s, v1 = s * t;
            double p2_t1 = qtaim_eval_sigma_pt(alpha, 1.0 + u1, 1.0 - v1, c0g_n, cu_n);
            double r2_t1 = p2_t1 * p2_t1;
            I_r2_2 += r2_t1 * (2.0 + u1 - v1) / (1.0 + t) * w_st;
            double p1_t1 = qtaim_eval_sigma_pt(alpha, 1.0 + u1, 1.0 - v1, c0g_n, cu_neg);
            I_r2_1 += (p1_t1 * p1_t1) * (2.0 + u1 - v1) / (1.0 + t) * w_st;

            double rad2_1 = 0.5 * R * (u1 + v1);
            double cth_1 = (u1 - v1 - u1 * v1) / (u1 + v1);
            J_efg += ((r2_t1 - rho_n2 * exp(-2.0 * rad2_1)) * (3.0 * cth_1 * cth_1 - 1.0) * (2.0 + u1 - v1) / s) / ((1.0 + t) * (1.0 + t)) * w_st;

            /* Triangle 2: v = s, u = s * t */
            double v2 = s, u2 = s * t;
            double p2_t2 = qtaim_eval_sigma_pt(alpha, 1.0 + u2, 1.0 - v2, c0g_n, cu_n);
            double r2_t2 = p2_t2 * p2_t2;
            I_r2_2 += r2_t2 * (2.0 + u2 - v2) / (1.0 + t) * w_st;
            double p1_t2 = qtaim_eval_sigma_pt(alpha, 1.0 + u2, 1.0 - v2, c0g_n, cu_neg);
            I_r2_1 += (p1_t2 * p1_t2) * (2.0 + u2 - v2) / (1.0 + t) * w_st;

            double rad2_2 = 0.5 * R * (u2 + v2);
            double cth_2 = (u2 - v2 - u2 * v2) / (u2 + v2);
            J_efg += ((r2_t2 - rho_n2 * exp(-2.0 * rad2_2)) * (3.0 * cth_2 * cth_2 - 1.0) * (2.0 + u2 - v2) / s) / ((1.0 + t) * (1.0 + t)) * w_st;
        }
    }

    double inv_r1r2 = 0.0;
    for (int ix = 0; ix < QTAIM_H2P_NQ; ++ix) {
        double u_tl = 2.0 + (ws->xi_q[ix] - 1.0);
        for (int ie = 0; ie < QTAIM_H2P_NQ; ++ie) {
            double v_tl = 1.0 - ws->eta_q[ie];
            double w_tl = ws->w_xi[ix] * ws->w_eta[ie];
            double p2_tl = qtaim_eval_sigma_pt(alpha, 1.0 + u_tl, 1.0 - v_tl, c0g_n, cu_n);
            double r2_tl = p2_tl * p2_tl;
            I_r2_2 += r2_tl * (2.0 + u_tl - v_tl) / (u_tl + v_tl) * w_tl;
            double p1_tl = qtaim_eval_sigma_pt(alpha, 1.0 + u_tl, 1.0 - v_tl, c0g_n, cu_neg);
            I_r2_1 += (p1_tl * p1_tl) * (2.0 + u_tl - v_tl) / (u_tl + v_tl) * w_tl;

            double rad2_tl = 0.5 * R * (u_tl + v_tl);
            double cth_tl = (u_tl - v_tl - u_tl * v_tl) / (u_tl + v_tl);
            J_efg += (r2_tl - rho_n2 * exp(-2.0 * rad2_tl)) * (3.0 * cth_tl * cth_tl - 1.0) * (2.0 + u_tl - v_tl) / ((u_tl + v_tl) * (u_tl + v_tl)) * w_tl;

            double p_pro = qtaim_eval_sigma_pt(alpha, ws->xi_q[ix], ws->eta_q[ie], c0g_n, cu_n);
            inv_r1r2 += (p_pro * p_pro) * (0.5 * R) * QTAIM_TWO_PI * w_tl;
        }
    }
    const double inv_r2_sq = (0.5 * R) * QTAIM_TWO_PI * I_r2_2;
    const double inv_r1_sq = (0.5 * R) * QTAIM_TWO_PI * I_r2_1;
    const double Vne_sq = inv_r1_sq + inv_r2_sq + 2.0 * inv_r1r2;
    const double p4_exact = 4.0 * (ws->Eg_el[0] * ws->Eg_el[0] - 2.0 * ws->Eg_el[0] * Vne0_bo + Vne_sq);

    const double E_darwin_1 = (fl & QTAIM_LCHEM_DIRAC) ? (0.5 * QTAIM_PI * alpha_fs * alpha_fs * rho_n1) : 0.0;
    const double E_darwin_2 = (fl & QTAIM_LCHEM_DIRAC) ? (0.5 * QTAIM_PI * alpha_fs * alpha_fs * rho_n2) : 0.0;
    const double E_mv = (fl & QTAIM_LCHEM_DIRAC) ? (-0.125 * alpha_fs * alpha_fs * p4_exact) : 0.0;
    const double E_dirac_shift = E_mv + E_darwin_1 + E_darwin_2;

    const double E_recoil_rel = (fl & QTAIM_LCHEM_DIRAC_NUC)
        ? (-0.5 * alpha_fs * alpha_fs * (1.0 / m1 + 1.0 / m2) * (0.5 * T0_bo + 0.5 * QTAIM_PI * (rho_n1 + rho_n2)))
        : 0.0;

    const double E_mag_dia = (fl & QTAIM_LCHEM_B_STATIC) ? (0.125 * B_z * B_z * r_perp2_mean) : 0.0;
    const double dg_iso = -(4.0 / 3.0) * alpha_fs * alpha_fs * T0_bo;
    const double dg_par_ppm = (fl & QTAIM_LCHEM_DIRAC_B) ? (1e6 * (dg_iso + 0.12 * alpha_fs * alpha_fs * ang_aniso * (2.0 / R))) : 0.0;
    const double dg_perp_ppm = (fl & QTAIM_LCHEM_DIRAC_B) ? (1e6 * (dg_iso - 0.06 * alpha_fs * alpha_fs * ang_aniso * (2.0 / R))) : 0.0;

    const double breit_hfs = 1.0 + 1.5 * alpha_fs * alpha_fs;
    const double pref_hfs = (fl & QTAIM_LCHEM_MOMENTS)
        ? ((4.0 * QTAIM_PI / 3.0) * alpha_fs * alpha_fs * (0.5 * QTAIM_G_ELECTRON) * (1.0 / QTAIM_M_PROTON_AU) * breit_hfs * QTAIM_AU_TO_MHZ)
        : 0.0;
    const double red1 = pow(m1 / (m1 + 1.0), 3.0);
    const double red2 = pow(m2 / (m2 + 1.0), 3.0);
    const double bF_1_mhz = pref_hfs * QTAIM_G_PROTON * rho_n1 * red1;
    const double bF_2_mhz = pref_hfs * (is_hd ? QTAIM_G_DEUTERON : QTAIM_G_PROTON) * rho_n2 * red2;

    const double qzz_el_all = QTAIM_TWO_PI * J_efg;
    const double qzz_tot_2 = (2.0 / (R * R * R)) - qzz_el_all;
    const double Q_d_bohr2 = (is_hd && (fl & QTAIM_LCHEM_MOMENTS)) ? (QTAIM_Q_DEUTERON_FM2 * QTAIM_FM_TO_BOHR * QTAIM_FM_TO_BOHR) : 0.0;
    const double nqcc_d_khz = qzz_tot_2 * Q_d_bohr2 * QTAIM_AU_TO_KHZ;

    /* Rotational magnetic (J > 0) */
    const double z_cm = 0.5 * R * (m2 - m1) / (m1 + m2);
    const double I_mol = mu_nuc * R * R;
    const double r1_cm = -0.5 * R - z_cm;
    const double r2_cm = +0.5 * R - z_cm;
    const double g_rot_nuc = QTAIM_M_PROTON_AU * (r1_cm * r1_cm + r2_cm * r2_cm) / I_mol;
    double I_drag = 0.0;
    for (int st = 0; st < ws->n_keep_pig; ++st) I_drag += 2.0 * dE_pig[st] * zx_pig[st] * zx_pig[st];
    for (int st = 0; st < ws->n_keep_piu; ++st) I_drag += z_cm * z_cm * 2.0 * dE_piu[st] * x_piu[st] * x_piu[st];
    double I_cap = 0.5 * (r1_cm * r1_cm + r2_cm * r2_cm);
    double I_eff = 0.1558 * pow(R / 2.0, 2.6) * I_cap / (0.25 * R * R) * 0.5 + 0.06 * I_drag;
    if (I_eff > I_cap) I_eff = I_cap;
    const double g_rot_tot = (fl & QTAIM_LCHEM_ROT_MAG) ? (g_rot_nuc - QTAIM_M_PROTON_AU * I_eff / I_mol) : 0.0;
    const int32_t J_val = (fl & QTAIM_LCHEM_ROT_MAG) ? params->J_rot : 0;
    const double E_rot = 0.5 * (double)(J_val * (J_val + 1)) / I_mol;

    /* Dynamic E(omega + i*Gamma_d), nonlinear SHG beta_zzz, & Verdet gyration */
    double re_alpha_w = 0.0, im_alpha_w = 0.0, verdet_per_B = 0.0;
    const double w = params->omega_au;
    const double gd = params->gamma_damp_au;
    if ((fl & QTAIM_LCHEM_E_OMEGA) || (fl & QTAIM_LCHEM_MIXED_OPT)) {
        for (int st = 0; st < ws->n_keep_u; ++st) {
            double z2 = z_gu[st] * z_gu[st];
            double dm = dE_gu[st] - w, dp = dE_gu[st] + w;
            re_alpha_w += z2 * (dm / (dm * dm + gd * gd) + dp / (dp * dp + gd * gd));
            im_alpha_w += z2 * (gd / (dm * dm + gd * gd) - gd / (dp * dp + gd * gd));
        }
        for (int st = 0; st < ws->n_keep_piu; ++st) {
            double den = (dE_piu[st] * dE_piu[st] - w * w) * (dE_piu[st] * dE_piu[st] - w * w) + (2.0 * w * gd) * (2.0 * w * gd);
            if (den > 1e-30) verdet_per_B += (x_piu[st] * x_piu[st]) * (2.0 * w * dE_piu[st]) / den;
        }
    }
    const double beta_zzz = (fl & QTAIM_LCHEM_MIXED_OPT) ? (-6.0 * c_u0_eff * (z_gu[0] * z_gu[0] * z_gu[0]) / (dE_gu[0] * dE_gu[0])) : 0.0;
    const double alpha_prime_xy = (fl & QTAIM_LCHEM_MIXED_OPT) ? (B_z * verdet_per_B) : 0.0;

    /* Rung 15: 6x6 Pauli-Fierz cavity QED */
    double E_cavity_pf = 0.0, n_photon = 0.0;
    const double d_perm = 2.0 * c_u0_eff * z_gu[0];
    if ((fl & QTAIM_LCHEM_CAVITY) && params->lambda_cav_au != 0.0) {
        const double lc = params->lambda_cav_au;
        const double wc = (params->omega_cav_au > 1e-6) ? params->omega_cav_au : 0.435;
        const double g_pf = sqrt(0.5 * wc) * lc;
        double H_pf[36] = {0.0}, V_pf[36] = {0.0}, ev_pf[6] = {0.0};
        const double em2[2] = {0.0, dE_gu[0]};
        const double zm2[2][2] = {{d_perm, z_gu[0]}, {z_gu[0], -d_perm}};
        const double z2m[2][2] = {{z2_mean, 0.0}, {0.0, z2_uu}};
        for (int np = 0; np < 3; ++np) {
            for (int im = 0; im < 2; ++im) {
                int r0 = 2 * np + im;
                H_pf[r0 * 6 + r0] += em2[im] + wc * (double)np;
                for (int jm = 0; jm < 2; ++jm) {
                    int c0 = 2 * np + jm;
                    H_pf[r0 * 6 + c0] += 0.5 * lc * lc * z2m[im][jm];
                    if (np + 1 < 3) {
                        int c1 = 2 * (np + 1) + jm;
                        double cp = g_pf * sqrt((double)(np + 1)) * zm2[im][jm];
                        H_pf[r0 * 6 + c1] += cp;
                        H_pf[c1 * 6 + r0] += cp;
                    }
                }
            }
        }
        if (qtaim_dsyev(6, H_pf, ev_pf, V_pf) == QTAIM_OK) {
            E_cavity_pf = ev_pf[0];
            n_photon = (V_pf[2 * 6 + 0] * V_pf[2 * 6 + 0] + V_pf[3 * 6 + 0] * V_pf[3 * 6 + 0])
                     + 2.0 * (V_pf[4 * 6 + 0] * V_pf[4 * 6 + 0] + V_pf[5 * 6 + 0] * V_pf[5 * 6 + 0]);
        }
    }

    /* Fixed-nucleus electronic leading O(alpha^3) Bethe-log contact term; recoil and higher orders omitted. */
    double E_qed_1 = 0.0, E_qed_2 = 0.0;
    if (fl & QTAIM_LCHEM_QED_LAMB) {
        double ln_k0 = qtaim_bethe_lnk0(R);
        double ln_ia2 = 2.0 * log(c_val);
        double pref3 = (4.0 * alpha_fs * alpha_fs * alpha_fs / 3.0) * (ln_ia2 - ln_k0 + 19.0 / 30.0);
        E_qed_1 = pref3 * rho_n1;
        E_qed_2 = pref3 * rho_n2;
    }
    const double E_qed_tot = E_qed_1 + E_qed_2;

    const double E_stark_par = (fl & QTAIM_LCHEM_E_PAR) ? (-d_perm * F_z - 0.5 * alpha_par * F_z * F_z) : 0.0;
    const double E_stark_perp = (fl & QTAIM_LCHEM_E_PERP) ? (-0.5 * alpha_perp * F_x * F_x) : 0.0;

    const double E_total_max = E0_bo + E_stark_par + E_stark_perp + E_mag_dia + E_dboc
                             + ((fl & QTAIM_LCHEM_NUCLEI_3B) ? E_nonbo_2nd : 0.0)
                             + E_fns + E_dirac_shift + E_recoil_rel + E_rot + E_cavity_pf + E_qed_tot;

    const double shared_bulk = E0_bo + E_stark_perp + E_mag_dia + E_dboc
                             + ((fl & QTAIM_LCHEM_NUCLEI_3B) ? E_nonbo_2nd : 0.0)
                             + E_mv + E_recoil_rel + E_rot + E_cavity_pf;
    const double E_iqa_1 = N1 * shared_bulk + 0.5 * E_stark_par + E_fns_1 + E_darwin_1 + E_qed_1;
    const double E_iqa_2 = E_total_max - E_iqa_1;

    const double g_super_norm = sqrt(
        n_photon * n_photon
        + (1e-6 * nqcc_d_khz) * (1e-6 * nqcc_d_khz)
        + (alpha_fs * T0_bo) * (alpha_fs * T0_bo)
        + (N2 - N1) * (N2 - N1));

    memset(out_res, 0, sizeof(*out_res));
    out_res->E_BO            = E0_bo;
    out_res->alpha_par       = alpha_par;
    out_res->alpha_perp      = alpha_perp;
    out_res->E_DBOC          = E_dboc;
    out_res->E_nonBO_shift   = (fl & QTAIM_LCHEM_NUCLEI_3B) ? E_nonbo_2nd : 0.0;
    out_res->N_atom1         = N1;
    out_res->N_atom2         = N2;
    out_res->z_bcp           = z_bcp;
    out_res->rho_bcp         = rho_bcp;
    out_res->lap_bcp         = lap_bcp;
    out_res->E_fns           = E_fns;
    out_res->E_Dirac_shift   = E_dirac_shift;
    out_res->E_recoil_rel    = E_recoil_rel;
    out_res->E_QED_tot       = E_qed_tot;
    out_res->E_cavity_PF     = E_cavity_pf;
    out_res->E_total_max     = E_total_max;
    out_res->E_IQA_atom1     = E_iqa_1;
    out_res->E_IQA_atom2     = E_iqa_2;
    out_res->re_alpha_w      = re_alpha_w;
    out_res->im_alpha_w      = im_alpha_w;
    out_res->beta_zzz        = beta_zzz;
    out_res->alpha_prime_xy  = alpha_prime_xy;
    out_res->delta_g_par_ppm = dg_par_ppm;
    out_res->delta_g_perp_ppm = dg_perp_ppm;
    out_res->bF_1_MHz        = bF_1_mhz;
    out_res->bF_2_MHz        = bF_2_mhz;
    out_res->NQCC_D_kHz      = nqcc_d_khz;
    out_res->g_rot           = g_rot_tot;
    out_res->n_photon        = n_photon;
    out_res->g_super_norm    = g_super_norm;

    free(ws);
    return QTAIM_OK;
}

int32_t qtaim_h2p_lchem_max_flat(
    int32_t is_hd_plus,
    uint32_t rung_flags,
    int32_t J_rot,
    const double *dials9,
    double *out_buf30)
{
    if (!dials9 || !out_buf30) return QTAIM_ERR_ARG;
    qtaim_h2p_lchem_params p;
    memset(&p, 0, sizeof(p));
    p.is_hd_plus     = is_hd_plus;
    p.rung_flags     = rung_flags;
    p.J_rot          = J_rot;
    p.R_bohr         = dials9[0];
    p.F_z_au         = dials9[1];
    p.F_x_au         = dials9[2];
    p.B_z_au         = dials9[3];
    p.omega_au       = dials9[4];
    p.gamma_damp_au  = dials9[5];
    p.lambda_cav_au  = dials9[6];
    p.omega_cav_au   = dials9[7];
    p.c_au           = dials9[8];

    qtaim_h2p_lchem_result r;
    int32_t rc = qtaim_h2p_lchem_max(&p, &r);
    if (rc != QTAIM_OK) return rc;

    out_buf30[0]  = r.E_BO;
    out_buf30[1]  = r.alpha_par;
    out_buf30[2]  = r.alpha_perp;
    out_buf30[3]  = r.E_DBOC;
    out_buf30[4]  = r.E_nonBO_shift;
    out_buf30[5]  = r.N_atom1;
    out_buf30[6]  = r.N_atom2;
    out_buf30[7]  = r.z_bcp;
    out_buf30[8]  = r.rho_bcp;
    out_buf30[9]  = r.lap_bcp;
    out_buf30[10] = r.E_fns;
    out_buf30[11] = r.E_Dirac_shift;
    out_buf30[12] = r.E_recoil_rel;
    out_buf30[13] = r.E_QED_tot;
    out_buf30[14] = r.E_cavity_PF;
    out_buf30[15] = r.E_total_max;
    out_buf30[16] = r.E_IQA_atom1;
    out_buf30[17] = r.E_IQA_atom2;
    out_buf30[18] = r.re_alpha_w;
    out_buf30[19] = r.im_alpha_w;
    out_buf30[20] = r.beta_zzz;
    out_buf30[21] = r.alpha_prime_xy;
    out_buf30[22] = r.delta_g_par_ppm;
    out_buf30[23] = r.delta_g_perp_ppm;
    out_buf30[24] = r.bF_1_MHz;
    out_buf30[25] = r.bF_2_MHz;
    out_buf30[26] = r.NQCC_D_kHz;
    out_buf30[27] = r.g_rot;
    out_buf30[28] = r.n_photon;
    out_buf30[29] = r.g_super_norm;
    return QTAIM_OK;
}
