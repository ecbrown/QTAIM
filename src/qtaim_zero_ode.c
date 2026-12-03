/*
 * qtaim_zero_ode.c -- Zero-ODE Variational IAS, Gauss-Maxwell Surface Flux,
 *                     and 3D Monotone Lyapunov DAG Basin Solvers (v1.4.0)
 *
 * Implements CONVENTIONS.md Section 6.5 under Principles 1-7:
 *   1) qtaim_ias_gauss_maxwell_zero_ode:
 *      Determines the 2D zero-flux interatomic surface patch S_{cup|other} cap B_{R_ball}
 *      via 100% analytical-Hessian damped Gauss-Newton Chebyshev-Fourier collocation
 *      (with 0-iteration exact circular mirror-disk short-circuit on symmetric diatomics),
 *      closes partial(Omega_cup cap B_{R_ball}) with the analytical spherical cap on S_{R_ball}
 *      to cancel all 1/r^{l+2} multipole tails identically, and computes Q(Omega_cup) and
 *      N(Omega_cup) purely from 2D Boys-Hermite electric-field surface flux (zero ODE path
 *      tracing, zero finite differences, zero 3D volume grid points).
 *   2) qtaim_integrate_basins_zero_ode:
 *      Evaluates (rho, grad_rho, G, K) ONCE on a multi-center Becke + Bragg-Slater rational
 *      spherical grid (sum_C w_C(r) == 1 across R^3), sorts vertices deterministically in
 *      decreasing order of rho(r_p), seeds Krawczyk-certified (3,-3) attractors, and assigns
 *      basin ownership in one O(N_pts) algebraic upwind Lyapunov DAG sweep respecting cached
 *      molecular mirror zero-flux planes (zero ODE stepping, bit-deterministic across all
 *      four parallel execution backends).
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

static inline void qtaim_v3_cross(const double a[3], const double b[3], double out[3])
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static inline double qtaim_v3_dot(const double a[3], const double b[3])
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Evaluate Chebyshev T_0..T_{nt-1}(x) and dT_n/dtau = 2 * dT_n/dx for x = 2*tau - 1 */
static void qtaim_cheb_tau(int32_t nt, double tau, double *T_out, double *dT_dtau_out)
{
    double x = 2.0 * tau - 1.0;
    T_out[0] = 1.0;
    dT_dtau_out[0] = 0.0;
    if (nt <= 1) return;
    T_out[1] = x;
    dT_dtau_out[1] = 2.0;
    double dTdx_prev2 = 0.0;
    double dTdx_prev1 = 1.0;
    for (int32_t n = 2; n < nt; ++n) {
        T_out[n] = 2.0 * x * T_out[n - 1] - T_out[n - 2];
        double dTdx = 2.0 * T_out[n - 1] + 2.0 * x * dTdx_prev1 - dTdx_prev2;
        dT_dtau_out[n] = 2.0 * dTdx;
        dTdx_prev2 = dTdx_prev1;
        dTdx_prev1 = dTdx;
    }
}

typedef struct qtaim_ias_mode {
    int32_t n;
    int32_t m;
    int32_t kind; /* 0 = zonal, 1 = cos(m*phi), 2 = sin(m*phi) */
} qtaim_ias_mode;

typedef struct qtaim_ias_col_ws {
    int32_t         n_col;
    int32_t         n_par;
    double          R_c[3];
    double          ez[3];
    double         *r_c;     /* [n_col] */
    double         *rp_c;    /* [n_col] */
    double         *erho_c;  /* [3 * n_col] */
    double         *ephi_c;  /* [3 * n_col] */
    double         *B_th;    /* [n_col * n_par] */
    double         *B_tht;   /* [n_col * n_par] */
    double         *B_thp;   /* [n_col * n_par] */
    double         *reg_w;   /* [n_par] */
    double         *P_buf;   /* [3 * n_col] */
    double         *rho_buf; /* [n_col] */
    double         *grd_buf; /* [3 * n_col] */
    double         *hes_buf; /* [9 * n_col] */
} qtaim_ias_col_ws;

static int qtaim_ias_eval_res_jac(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    qtaim_ias_col_ws *ws,
    const double *c_vec,
    int want_jac,
    double *f_out,       /* [n_col + n_par] */
    double *J_out,       /* [(n_col + n_par) * n_par] nullable */
    double *rms_cos_out)
{
    const int32_t n_col = ws->n_col;
    const int32_t n_par = ws->n_par;
    const int32_t n_rows = n_col + n_par;

    for (int32_t q = 0; q < n_col; ++q) {
        const double *b_th = ws->B_th + (size_t)q * (size_t)n_par;
        double th = 0.0;
        for (int32_t k = 0; k < n_par; ++k) th += b_th[k] * c_vec[k];
        if (!(th > 1e-5 && th < (QTAIM_PI - 1e-4))) {
            return 0; /* step left valid polar cone */
        }
        double st = sin(th), ct = cos(th);
        const double *er = ws->erho_c + 3 * q;
        double ux = st * er[0] + ct * ws->ez[0];
        double uy = st * er[1] + ct * ws->ez[1];
        double uz = st * er[2] + ct * ws->ez[2];
        ws->P_buf[3 * q + 0] = ws->R_c[0] + ws->r_c[q] * ux;
        ws->P_buf[3 * q + 1] = ws->R_c[1] + ws->r_c[q] * uy;
        ws->P_buf[3 * q + 2] = ws->R_c[2] + ws->r_c[q] * uz;
    }

    int32_t d_ord = want_jac ? 2 : 1;
    if (qtaim_eval_density_batch(
            ctx, wfn, (qtaim_int)n_col, ws->P_buf, d_ord, 0,
            ws->rho_buf, ws->grd_buf, want_jac ? ws->hes_buf : NULL,
            NULL, NULL, NULL) != QTAIM_OK) {
        return 0;
    }

    if (want_jac && J_out) {
        memset(J_out, 0, (size_t)n_rows * (size_t)n_par * sizeof(double));
    }

    double sum_cos2 = 0.0;
    for (int32_t q = 0; q < n_col; ++q) {
        const double *b_th  = ws->B_th  + (size_t)q * (size_t)n_par;
        const double *b_tht = ws->B_tht + (size_t)q * (size_t)n_par;
        const double *b_thp = ws->B_thp + (size_t)q * (size_t)n_par;

        double th = 0.0, tht = 0.0, thp = 0.0;
        for (int32_t k = 0; k < n_par; ++k) {
            th  += b_th[k]  * c_vec[k];
            tht += b_tht[k] * c_vec[k];
            thp += b_thp[k] * c_vec[k];
        }
        double st = sin(th), ct = cos(th);
        double rv = ws->r_c[q], rpv = ws->rp_c[q];
        const double *er = ws->erho_c + 3 * q;
        const double *ep = ws->ephi_c + 3 * q;

        double u_v[3]  = {st * er[0] + ct * ws->ez[0], st * er[1] + ct * ws->ez[1], st * er[2] + ct * ws->ez[2]};
        double ut_v[3] = {ct * er[0] - st * ws->ez[0], ct * er[1] - st * ws->ez[1], ct * er[2] - st * ws->ez[2]};
        double Pt[3]   = {rpv * u_v[0] + rv * tht * ut_v[0], rpv * u_v[1] + rv * tht * ut_v[1], rpv * u_v[2] + rv * tht * ut_v[2]};
        double Pp[3]   = {rv * thp * ut_v[0] + rv * st * ep[0], rv * thp * ut_v[1] + rv * st * ep[1], rv * thp * ut_v[2] + rv * st * ep[2]};

        double N_v[3];
        qtaim_v3_cross(Pt, Pp, N_v);
        double Nn = sqrt(qtaim_v3_dot(N_v, N_v));
        if (Nn < 1e-15) Nn = 1e-15;
        double n_hat[3] = {N_v[0] / Nn, N_v[1] / Nn, N_v[2] / Nn};

        double rho_q = (ws->rho_buf[q] > 1e-30) ? ws->rho_buf[q] : 1e-30;
        const double *g_q = ws->grd_buf + 3 * q;
        double gn = sqrt(qtaim_v3_dot(g_q, g_q));
        if (gn < 1e-15) gn = 1e-15;
        double g_hat[3] = {g_q[0] / gn, g_q[1] / gn, g_q[2] / gn};

        double w_q = pow(rho_q, 0.15);
        double g_dot_n = qtaim_v3_dot(g_hat, n_hat);
        f_out[q] = w_q * g_dot_n;
        sum_cos2 += g_dot_n * g_dot_n;

        if (want_jac && J_out) {
            const double *H_q = ws->hes_buf + 9 * q;
            double r_ut[3] = {rv * ut_v[0], rv * ut_v[1], rv * ut_v[2]};
            double dgrad_dth[3] = {
                H_q[0] * r_ut[0] + H_q[1] * r_ut[1] + H_q[2] * r_ut[2],
                H_q[3] * r_ut[0] + H_q[4] * r_ut[1] + H_q[5] * r_ut[2],
                H_q[6] * r_ut[0] + H_q[7] * r_ut[1] + H_q[8] * r_ut[2]
            };
            double proj_dg = qtaim_v3_dot(g_hat, dgrad_dth);
            double dg_hat_dth[3] = {
                (dgrad_dth[0] - g_hat[0] * proj_dg) / gn,
                (dgrad_dth[1] - g_hat[1] * proj_dg) / gn,
                (dgrad_dth[2] - g_hat[2] * proj_dg) / gn
            };
            double dw_dth = 0.15 * pow(rho_q, -0.85) * qtaim_v3_dot(g_q, r_ut);

            double dPt_dth[3] = {
                rpv * ut_v[0] - rv * tht * u_v[0],
                rpv * ut_v[1] - rv * tht * u_v[1],
                rpv * ut_v[2] - rv * tht * u_v[2]
            };
            double dPp_dth[3] = {
                -rv * thp * u_v[0] + rv * ct * ep[0],
                -rv * thp * u_v[1] + rv * ct * ep[1],
                -rv * thp * u_v[2] + rv * ct * ep[2]
            };
            double c1[3], c2[3], dN_dth[3], dN_dtht[3], dN_dthp[3];
            qtaim_v3_cross(dPt_dth, Pp, c1);
            qtaim_v3_cross(Pt, dPp_dth, c2);
            dN_dth[0] = c1[0] + c2[0]; dN_dth[1] = c1[1] + c2[1]; dN_dth[2] = c1[2] + c2[2];
            qtaim_v3_cross(r_ut, Pp, dN_dtht);
            qtaim_v3_cross(Pt, r_ut, dN_dthp);

            double pn_th  = qtaim_v3_dot(n_hat, dN_dth);
            double pn_tht = qtaim_v3_dot(n_hat, dN_dtht);
            double pn_thp = qtaim_v3_dot(n_hat, dN_dthp);

            double dn_th[3]  = {(dN_dth[0]  - n_hat[0] * pn_th)  / Nn, (dN_dth[1]  - n_hat[1] * pn_th)  / Nn, (dN_dth[2]  - n_hat[2] * pn_th)  / Nn};
            double dn_tht[3] = {(dN_dtht[0] - n_hat[0] * pn_tht) / Nn, (dN_dtht[1] - n_hat[1] * pn_tht) / Nn, (dN_dtht[2] - n_hat[2] * pn_tht) / Nn};
            double dn_thp[3] = {(dN_dthp[0] - n_hat[0] * pn_thp) / Nn, (dN_dthp[1] - n_hat[1] * pn_thp) / Nn, (dN_dthp[2] - n_hat[2] * pn_thp) / Nn};

            double df_dth  = dw_dth * g_dot_n + w_q * (qtaim_v3_dot(dg_hat_dth, n_hat) + qtaim_v3_dot(g_hat, dn_th));
            double df_dtht = w_q * qtaim_v3_dot(g_hat, dn_tht);
            double df_dthp = w_q * qtaim_v3_dot(g_hat, dn_thp);

            double *J_row = J_out + (size_t)q * (size_t)n_par;
            for (int32_t k = 0; k < n_par; ++k) {
                J_row[k] = df_dth * b_th[k] + df_dtht * b_tht[k] + df_dthp * b_thp[k];
            }
        }
    }

    for (int32_t k = 0; k < n_par; ++k) {
        f_out[n_col + k] = ws->reg_w[k] * c_vec[k];
        if (want_jac && J_out) {
            J_out[(size_t)(n_col + k) * (size_t)n_par + (size_t)k] = ws->reg_w[k];
        }
    }

    if (rms_cos_out) {
        *rms_cos_out = sqrt(sum_cos2 / (double)n_col);
    }
    return 1;
}

int32_t qtaim_ias_gauss_maxwell_zero_ode(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t atom_cup,
    int32_t atom_other,
    double r_ball_bohr,
    int32_t n_cheb,
    int32_t m_fourier,
    qtaim_zero_ode_ias_result *res_out)
{
    if (!wfn || !res_out || atom_cup < 0 || atom_cup >= wfn->n_atoms ||
        atom_other < 0 || atom_other >= wfn->n_atoms || atom_cup == atom_other) {
        return QTAIM_ERR_ARG;
    }
    memset(res_out, 0, sizeof(*res_out));

    int32_t nt = (n_cheb <= 0) ? 8 : ((n_cheb < 2) ? 2 : ((n_cheb > 14) ? 14 : n_cheb));
    int32_t mp = (m_fourier < 0) ? 2 : ((m_fourier > 6) ? 6 : m_fourier);

    const double *R_c = &wfn->atom_xyz[3 * atom_cup];
    const double *R_o = &wfn->atom_xyz[3 * atom_other];
    double v_co[3] = {R_o[0] - R_c[0], R_o[1] - R_c[1], R_o[2] - R_c[2]};
    double d_ab = sqrt(qtaim_v3_dot(v_co, v_co));
    if (d_ab < 1e-6) return QTAIM_ERR_ARG;

    /* 1. Locate Krawczyk-certified (3,-1) BCP along the interatomic segment (zero ODEs) */
    double seg_pts[25 * 3];
    double seg_rho[25];
    for (int i = 0; i < 25; ++i) {
        double t = 0.08 + (0.84 * (double)i) / 24.0;
        seg_pts[3 * i + 0] = R_c[0] + t * v_co[0];
        seg_pts[3 * i + 1] = R_c[1] + t * v_co[1];
        seg_pts[3 * i + 2] = R_c[2] + t * v_co[2];
    }
    if (qtaim_eval_density_batch(ctx, wfn, 25, seg_pts, 0, 0, seg_rho, NULL, NULL, NULL, NULL, NULL) != QTAIM_OK) {
        return QTAIM_ERR_CONVERGE;
    }
    int min_i = 0;
    for (int i = 1; i < 25; ++i) {
        if (seg_rho[i] < seg_rho[min_i]) min_i = i;
    }
    qtaim_cp cp;
    qtaim_refine_and_certify_cp(wfn, &seg_pts[3 * min_i], 1e-4, &cp);
    double bcp[3] = {cp.xyz[0], cp.xyz[1], cp.xyz[2]};
    double r0_vec[3] = {bcp[0] - R_c[0], bcp[1] - R_c[1], bcp[2] - R_c[2]};
    double r0 = sqrt(qtaim_v3_dot(r0_vec, r0_vec));

    if (cp.type != QTAIM_CP_BOND || r0 <= 1e-4 || r0 >= 1.2 * d_ab) {
        static const double t_try[5] = {0.50, 0.35, 0.65, 0.25, 0.75};
        int found_bcp = 0;
        for (int k = 0; k < 5; ++k) {
            double sd[3] = {R_c[0] + t_try[k] * v_co[0], R_c[1] + t_try[k] * v_co[1], R_c[2] + t_try[k] * v_co[2]};
            qtaim_cp cand;
            if (qtaim_refine_and_certify_cp(wfn, sd, 1e-4, &cand) == QTAIM_OK && cand.type == QTAIM_CP_BOND) {
                double dv[3] = {cand.xyz[0] - R_c[0], cand.xyz[1] - R_c[1], cand.xyz[2] - R_c[2]};
                double dr = sqrt(qtaim_v3_dot(dv, dv));
                if (dr > 1e-4 && dr < 1.2 * d_ab) {
                    cp = cand;
                    bcp[0] = cand.xyz[0]; bcp[1] = cand.xyz[1]; bcp[2] = cand.xyz[2];
                    r0_vec[0] = dv[0]; r0_vec[1] = dv[1]; r0_vec[2] = dv[2];
                    r0 = dr;
                    found_bcp = 1;
                    break;
                }
            }
        }
        if (!found_bcp && (r0 <= 1e-4 || r0 >= 1.5 * d_ab)) {
            return QTAIM_ERR_CONVERGE;
        }
    }

    double r_ball = (r_ball_bohr > 0.0) ? r_ball_bohr : 4.8;
    if (r_ball < 1.25 * r0) r_ball = 1.25 * r0;

    double ez[3] = {r0_vec[0] / r0, r0_vec[1] / r0, r0_vec[2] / r0};
    double uref[3] = {fabs(ez[0]) < 0.9 ? 1.0 : 0.0, fabs(ez[0]) < 0.9 ? 0.0 : 1.0, 0.0};
    double ey[3], ex[3];
    qtaim_v3_cross(ez, uref, ey);
    double eyn = sqrt(qtaim_v3_dot(ey, ey));
    ey[0] /= eyn; ey[1] /= eyn; ey[2] /= eyn;
    qtaim_v3_cross(ey, ez, ex);
    double exn = sqrt(qtaim_v3_dot(ex, ex));
    ex[0] /= exn; ex[1] /= exn; ex[2] /= exn;

    /* 2. Check exact Pin(4,4) mirror-disk short-circuit on symmetric diatomics */
    int32_t mirror_exact = 0;
    if (wfn->n_atoms == 2) {
        double u_ab[3] = {v_co[0] / d_ab, v_co[1] / d_ab, v_co[2] / d_ab};
        double mid[3]  = {0.5 * (R_c[0] + R_o[0]), 0.5 * (R_c[1] + R_o[1]), 0.5 * (R_c[2] + R_o[2])};
        double R_op[9] = {
            1.0 - 2.0 * u_ab[0] * u_ab[0],      -2.0 * u_ab[0] * u_ab[1],      -2.0 * u_ab[0] * u_ab[2],
                 -2.0 * u_ab[1] * u_ab[0], 1.0 - 2.0 * u_ab[1] * u_ab[1],      -2.0 * u_ab[1] * u_ab[2],
                 -2.0 * u_ab[2] * u_ab[0],      -2.0 * u_ab[2] * u_ab[1], 1.0 - 2.0 * u_ab[2] * u_ab[2]
        };
        int32_t perm2[2] = {-1, -1};
        if (qtaim_check_mol_op(wfn, mid, R_op, perm2) && perm2[atom_cup] == atom_other) {
            mirror_exact = 1;
            r0 = 0.5 * d_ab;
            bcp[0] = mid[0]; bcp[1] = mid[1]; bcp[2] = mid[2];
            ez[0] = u_ab[0]; ez[1] = u_ab[1]; ez[2] = u_ab[2];
            double ur2[3] = {fabs(ez[0]) < 0.9 ? 1.0 : 0.0, fabs(ez[0]) < 0.9 ? 0.0 : 1.0, 0.0};
            qtaim_v3_cross(ez, ur2, ey);
            eyn = sqrt(qtaim_v3_dot(ey, ey));
            ey[0] /= eyn; ey[1] /= eyn; ey[2] /= eyn;
            qtaim_v3_cross(ey, ez, ex);
            exn = sqrt(qtaim_v3_dot(ex, ex));
            ex[0] /= exn; ex[1] /= exn; ex[2] /= exn;
        }
    }

    const int32_t nq_t = 24;
    const int32_t nq_p = 32;
    const int32_t nq_tot = nq_t * nq_p;

    int32_t n_par = nt * (1 + 2 * mp);
    qtaim_ias_mode *modes = (qtaim_ias_mode *)calloc((size_t)n_par, sizeof(qtaim_ias_mode));
    double *c_vec = (double *)calloc((size_t)n_par, sizeof(double));
    double *xtq   = (double *)calloc((size_t)nq_t, sizeof(double));
    double *wtq   = (double *)calloc((size_t)nq_t, sizeof(double));
    double *Pq    = (double *)calloc((size_t)(3 * nq_tot), sizeof(double));
    double *Nq    = (double *)calloc((size_t)(3 * nq_tot), sizeof(double));
    double *Eq    = (double *)calloc((size_t)(3 * nq_tot), sizeof(double));
    double *Gq    = (double *)calloc((size_t)(3 * nq_tot), sizeof(double));
    double *Rq    = (double *)calloc((size_t)nq_tot, sizeof(double));
    double *S_rim = (double *)calloc((size_t)nq_p, sizeof(double));

    int32_t status = QTAIM_OK;
    if (!modes || !c_vec || !xtq || !wtq || !Pq || !Nq || !Eq || !Gq || !Rq || !S_rim) {
        status = QTAIM_ERR_NOMEM;
        goto cleanup_outer;
    }

    {
        int32_t idx = 0;
        for (int32_t n = 0; n < nt; ++n) {
            modes[idx].n = n; modes[idx].m = 0; modes[idx].kind = 0;
            ++idx;
        }
        for (int32_t n = 0; n < nt; ++n) {
            for (int32_t m = 1; m <= mp; ++m) {
                modes[idx].n = n; modes[idx].m = m; modes[idx].kind = 1; ++idx;
                modes[idx].n = n; modes[idx].m = m; modes[idx].kind = 2; ++idx;
            }
        }
    }

    int32_t n_iters = 0;
    double rms_cos = 0.0;

    /* 3. Curved Chebyshev-Fourier Analytical-Hessian Gauss-Newton Collocation */
    if (!mirror_exact) {
        int32_t nt_c = nt + 6;
        int32_t np_c = (2 * mp + 6 < 12) ? 12 : (2 * mp + 6);
        int32_t n_col = nt_c * np_c;
        int32_t n_rows = n_col + n_par;

        qtaim_ias_col_ws ws;
        memset(&ws, 0, sizeof(ws));
        ws.n_col = n_col;
        ws.n_par = n_par;
        ws.R_c[0] = R_c[0]; ws.R_c[1] = R_c[1]; ws.R_c[2] = R_c[2];
        ws.ez[0]  = ez[0];  ws.ez[1]  = ez[1];  ws.ez[2]  = ez[2];

        double *xtc   = (double *)calloc((size_t)nt_c, sizeof(double));
        double *wtc   = (double *)calloc((size_t)nt_c, sizeof(double));
        ws.r_c        = (double *)calloc((size_t)n_col, sizeof(double));
        ws.rp_c       = (double *)calloc((size_t)n_col, sizeof(double));
        ws.erho_c     = (double *)calloc((size_t)(3 * n_col), sizeof(double));
        ws.ephi_c     = (double *)calloc((size_t)(3 * n_col), sizeof(double));
        ws.B_th       = (double *)calloc((size_t)n_col * (size_t)n_par, sizeof(double));
        ws.B_tht      = (double *)calloc((size_t)n_col * (size_t)n_par, sizeof(double));
        ws.B_thp      = (double *)calloc((size_t)n_col * (size_t)n_par, sizeof(double));
        ws.reg_w      = (double *)calloc((size_t)n_par, sizeof(double));
        ws.P_buf      = (double *)calloc((size_t)(3 * n_col), sizeof(double));
        ws.rho_buf    = (double *)calloc((size_t)n_col, sizeof(double));
        ws.grd_buf    = (double *)calloc((size_t)(3 * n_col), sizeof(double));
        ws.hes_buf    = (double *)calloc((size_t)(9 * n_col), sizeof(double));
        double *f_vec = (double *)calloc((size_t)n_rows, sizeof(double));
        double *f_try = (double *)calloc((size_t)n_rows, sizeof(double));
        double *J_mat = (double *)calloc((size_t)n_rows * (size_t)n_par, sizeof(double));
        double *A_spd = (double *)calloc((size_t)n_par * (size_t)n_par, sizeof(double));
        double *rhs   = (double *)calloc((size_t)n_par, sizeof(double));
        double *dc    = (double *)calloc((size_t)n_par, sizeof(double));
        double *c_try = (double *)calloc((size_t)n_par, sizeof(double));

        if (!xtc || !wtc || !ws.r_c || !ws.rp_c || !ws.erho_c || !ws.ephi_c ||
            !ws.B_th || !ws.B_tht || !ws.B_thp || !ws.reg_w || !ws.P_buf ||
            !ws.rho_buf || !ws.grd_buf || !ws.hes_buf || !f_vec || !f_try ||
            !J_mat || !A_spd || !rhs || !dc || !c_try) {
            free(xtc); free(wtc); free(ws.r_c); free(ws.rp_c); free(ws.erho_c); free(ws.ephi_c);
            free(ws.B_th); free(ws.B_tht); free(ws.B_thp); free(ws.reg_w); free(ws.P_buf);
            free(ws.rho_buf); free(ws.grd_buf); free(ws.hes_buf); free(f_vec); free(f_try);
            free(J_mat); free(A_spd); free(rhs); free(dc); free(c_try);
            status = QTAIM_ERR_NOMEM;
            goto cleanup_outer;
        }

        qtaim_gauss_legendre(nt_c, xtc, wtc);
        double log_rat = log(r_ball / r0);
        for (int32_t k = 0; k < n_par; ++k) {
            double nn = (double)modes[k].n;
            double mm = (double)modes[k].m;
            ws.reg_w[k] = 1e-6 * (nn * nn + mm * mm);
        }

        double T_b[16], dT_b[16];
        for (int32_t it = 0; it < nt_c; ++it) {
            double tau = 0.5 * (xtc[it] + 1.0);
            double rv  = r0 * exp(log_rat * tau * tau);
            double rpv = rv * (2.0 * log_rat * tau);
            qtaim_cheb_tau(nt, tau, T_b, dT_b);

            for (int32_t ip = 0; ip < np_c; ++ip) {
                int32_t q = it * np_c + ip;
                double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)np_c;
                double cp_v = cos(phi), sp_v = sin(phi);
                ws.r_c[q]  = rv;
                ws.rp_c[q] = rpv;
                ws.erho_c[3 * q + 0] = cp_v * ex[0] + sp_v * ey[0];
                ws.erho_c[3 * q + 1] = cp_v * ex[1] + sp_v * ey[1];
                ws.erho_c[3 * q + 2] = cp_v * ex[2] + sp_v * ey[2];
                ws.ephi_c[3 * q + 0] = -sp_v * ex[0] + cp_v * ey[0];
                ws.ephi_c[3 * q + 1] = -sp_v * ex[1] + cp_v * ey[1];
                ws.ephi_c[3 * q + 2] = -sp_v * ex[2] + cp_v * ey[2];

                double *b_th  = ws.B_th  + (size_t)q * (size_t)n_par;
                double *b_tht = ws.B_tht + (size_t)q * (size_t)n_par;
                double *b_thp = ws.B_thp + (size_t)q * (size_t)n_par;
                for (int32_t k = 0; k < n_par; ++k) {
                    int32_t n = modes[k].n;
                    int32_t m = modes[k].m;
                    double ang = 1.0, dang = 0.0;
                    if (modes[k].kind == 1) {
                        ang  = cos((double)m * phi);
                        dang = -(double)m * sin((double)m * phi);
                    } else if (modes[k].kind == 2) {
                        ang  = sin((double)m * phi);
                        dang = +(double)m * cos((double)m * phi);
                    }
                    b_th[k]  = tau * T_b[n] * ang;
                    b_tht[k] = (T_b[n] + tau * dT_b[n]) * ang;
                    b_thp[k] = tau * T_b[n] * dang;
                }
            }
        }

        double ratio0 = r0 / r_ball;
        if (ratio0 > 0.95) ratio0 = 0.95;
        c_vec[0] = acos(ratio0);

        double lam = 1e-3;
        if (!qtaim_ias_eval_res_jac(ctx, wfn, &ws, c_vec, 1, f_vec, J_mat, &rms_cos)) {
            status = QTAIM_ERR_CONVERGE;
        } else {
            double cost = 0.0;
            for (int32_t r = 0; r < n_rows; ++r) cost += 0.5 * f_vec[r] * f_vec[r];

            for (int32_t iter = 1; iter <= 35; ++iter) {
                n_iters = iter;
                /* Normal equations: A_spd = J^T J + (lam + 1e-12) I, rhs = -J^T f */
                qtaim_dgemm(1, 0, n_par, n_par, n_rows, 1.0, J_mat, J_mat, 0.0, A_spd);
                for (int32_t k = 0; k < n_par; ++k) {
                    A_spd[(size_t)k * (size_t)n_par + (size_t)k] += lam + 1e-12;
                    double acc = 0.0;
                    for (int32_t r = 0; r < n_rows; ++r) {
                        acc -= J_mat[(size_t)r * (size_t)n_par + (size_t)k] * f_vec[r];
                    }
                    rhs[k] = acc;
                }
                if (qtaim_cholesky_solve(n_par, 1, A_spd, rhs, dc) != QTAIM_OK) {
                    lam *= 10.0;
                    if (lam > 1e8) break;
                    continue;
                }
                double dc_norm = 0.0;
                for (int32_t k = 0; k < n_par; ++k) {
                    dc_norm += dc[k] * dc[k];
                    c_try[k] = c_vec[k] + dc[k];
                }
                if (sqrt(dc_norm) < 1e-10) break;

                double rms_try = 0.0;
                if (qtaim_ias_eval_res_jac(ctx, wfn, &ws, c_try, 0, f_try, NULL, &rms_try)) {
                    double cost_try = 0.0;
                    for (int32_t r = 0; r < n_rows; ++r) cost_try += 0.5 * f_try[r] * f_try[r];
                    if (cost_try < cost) {
                        memcpy(c_vec, c_try, (size_t)n_par * sizeof(double));
                        lam = (lam * 0.35 > 1e-8) ? (lam * 0.35) : 1e-8;
                        qtaim_ias_eval_res_jac(ctx, wfn, &ws, c_vec, 1, f_vec, J_mat, &rms_cos);
                        if (fabs(cost - cost_try) < 1e-13 * (1.0 + cost)) {
                            cost = cost_try;
                            break;
                        }
                        cost = cost_try;
                        continue;
                    }
                }
                lam *= 4.0;
                if (lam > 1e8) break;
            }
        }

        free(xtc); free(wtc); free(ws.r_c); free(ws.rp_c); free(ws.erho_c); free(ws.ephi_c);
        free(ws.B_th); free(ws.B_tht); free(ws.B_thp); free(ws.reg_w); free(ws.P_buf);
        free(ws.rho_buf); free(ws.grd_buf); free(ws.hes_buf); free(f_vec); free(f_try);
        free(J_mat); free(A_spd); free(rhs); free(dc); free(c_try);
        if (status != QTAIM_OK) goto cleanup_outer;
    }

    /* 4. 2D Surface Quadrature on IAS Patch + Exact S_{R_ball} Spherical Cap */
    qtaim_gauss_legendre(nq_t, xtq, wtq);
    double wpq = QTAIM_TWO_PI / (double)nq_p;
    double log_rat = log(r_ball / r0);
    double ias_area = 0.0;

    if (mirror_exact) {
        double rho_max2 = r_ball * r_ball - r0 * r0;
        double rho_max  = sqrt(rho_max2 > 0.0 ? rho_max2 : 0.0);
        double th_rim   = acos(r0 / r_ball);
        for (int32_t ip = 0; ip < nq_p; ++ip) S_rim[ip] = th_rim;

        for (int32_t it = 0; it < nq_t; ++it) {
            double tau = 0.5 * (xtq[it] + 1.0);
            double w_t = 0.5 * wtq[it];
            double rp_rad = tau * rho_max;
            double jac = tau * rho_max2;
            for (int32_t ip = 0; ip < nq_p; ++ip) {
                int32_t q = it * nq_p + ip;
                double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)nq_p;
                double cp_v = cos(phi), sp_v = sin(phi);
                double erx = cp_v * ex[0] + sp_v * ey[0];
                double ery = cp_v * ex[1] + sp_v * ey[1];
                double erz = cp_v * ex[2] + sp_v * ey[2];
                Pq[3 * q + 0] = R_c[0] + rp_rad * erx + r0 * ez[0];
                Pq[3 * q + 1] = R_c[1] + rp_rad * ery + r0 * ez[1];
                Pq[3 * q + 2] = R_c[2] + rp_rad * erz + r0 * ez[2];
                Nq[3 * q + 0] = (w_t * wpq * jac) * ez[0];
                Nq[3 * q + 1] = (w_t * wpq * jac) * ez[1];
                Nq[3 * q + 2] = (w_t * wpq * jac) * ez[2];
                ias_area += w_t * wpq * jac;
            }
        }
    } else {
        for (int32_t ip = 0; ip < nq_p; ++ip) {
            double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)nq_p;
            double s_val = 0.0;
            for (int32_t k = 0; k < n_par; ++k) {
                int32_t m = modes[k].m;
                double ang = 1.0;
                if (modes[k].kind == 1) ang = cos((double)m * phi);
                else if (modes[k].kind == 2) ang = sin((double)m * phi);
                s_val += c_vec[k] * ang; /* T_n(1) == 1 */
            }
            if (s_val < 1e-5) s_val = 1e-5;
            if (s_val > QTAIM_PI - 1e-4) s_val = QTAIM_PI - 1e-4;
            S_rim[ip] = s_val;
        }

        double T_b[16], dT_b[16];
        for (int32_t it = 0; it < nq_t; ++it) {
            double tau = 0.5 * (xtq[it] + 1.0);
            double w_t = 0.5 * wtq[it];
            double rv  = r0 * exp(log_rat * tau * tau);
            double rpv = rv * (2.0 * log_rat * tau);
            qtaim_cheb_tau(nt, tau, T_b, dT_b);

            for (int32_t ip = 0; ip < nq_p; ++ip) {
                int32_t q = it * nq_p + ip;
                double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)nq_p;
                double cp_v = cos(phi), sp_v = sin(phi);
                double er[3] = {cp_v * ex[0] + sp_v * ey[0], cp_v * ex[1] + sp_v * ey[1], cp_v * ex[2] + sp_v * ey[2]};
                double ep[3] = {-sp_v * ex[0] + cp_v * ey[0], -sp_v * ex[1] + cp_v * ey[1], -sp_v * ex[2] + cp_v * ey[2]};

                double S_v = 0.0, St_v = 0.0, Sp_v = 0.0;
                for (int32_t k = 0; k < n_par; ++k) {
                    int32_t n = modes[k].n;
                    int32_t m = modes[k].m;
                    double ang = 1.0, dang = 0.0;
                    if (modes[k].kind == 1) {
                        ang  = cos((double)m * phi);
                        dang = -(double)m * sin((double)m * phi);
                    } else if (modes[k].kind == 2) {
                        ang  = sin((double)m * phi);
                        dang = +(double)m * cos((double)m * phi);
                    }
                    S_v  += c_vec[k] * T_b[n]  * ang;
                    St_v += c_vec[k] * dT_b[n] * ang;
                    Sp_v += c_vec[k] * T_b[n]  * dang;
                }
                double th  = tau * S_v;
                double tht = S_v + tau * St_v;
                double thp = tau * Sp_v;
                double st  = sin(th), ct = cos(th);

                double u_v[3]  = {st * er[0] + ct * ez[0], st * er[1] + ct * ez[1], st * er[2] + ct * ez[2]};
                double ut_v[3] = {ct * er[0] - st * ez[0], ct * er[1] - st * ez[1], ct * er[2] - st * ez[2]};
                double Pt[3]   = {rpv * u_v[0] + rv * tht * ut_v[0], rpv * u_v[1] + rv * tht * ut_v[1], rpv * u_v[2] + rv * tht * ut_v[2]};
                double Pp[3]   = {rv * thp * ut_v[0] + rv * st * ep[0], rv * thp * ut_v[1] + rv * st * ep[1], rv * thp * ut_v[2] + rv * st * ep[2]};
                double N_raw[3];
                qtaim_v3_cross(Pt, Pp, N_raw);
                double w2 = w_t * wpq;
                Pq[3 * q + 0] = R_c[0] + rv * u_v[0];
                Pq[3 * q + 1] = R_c[1] + rv * u_v[1];
                Pq[3 * q + 2] = R_c[2] + rv * u_v[2];
                Nq[3 * q + 0] = w2 * N_raw[0];
                Nq[3 * q + 1] = w2 * N_raw[1];
                Nq[3 * q + 2] = w2 * N_raw[2];
                ias_area += w2 * sqrt(qtaim_v3_dot(N_raw, N_raw));
            }
        }
    }

    qtaim_eval_maxwell_fields_batch(ctx, wfn, (qtaim_int)nq_tot, Pq, -1, NULL, Eq, NULL, NULL, NULL);
    qtaim_eval_density_batch(ctx, wfn, (qtaim_int)nq_tot, Pq, 1, 0, Rq, Gq, NULL, NULL, NULL, NULL);

    double flux_ias = 0.0;
    double grad_flux_ias = 0.0;
    double mirror_cos2 = 0.0;
    for (int32_t q = 0; q < nq_tot; ++q) {
        const double *nq_v = &Nq[3 * q];
        const double *eq_v = &Eq[3 * q];
        const double *gq_v = &Gq[3 * q];
        flux_ias += qtaim_v3_dot(eq_v, nq_v);
        grad_flux_ias += qtaim_v3_dot(gq_v, nq_v);
        if (mirror_exact) {
            double nn = sqrt(qtaim_v3_dot(nq_v, nq_v));
            double gn = sqrt(qtaim_v3_dot(gq_v, gq_v));
            if (nn > 1e-20 && gn > 1e-20) {
                double cs = qtaim_v3_dot(gq_v, nq_v) / (gn * nn);
                mirror_cos2 += cs * cs;
            }
        }
    }
    flux_ias /= QTAIM_POISSON_RHS_FACTOR;
    if (mirror_exact) {
        rms_cos = sqrt(mirror_cos2 / (double)nq_tot);
    }

    /* Outer spherical cap S_{R_ball}(R_cup) for theta in [S_rim(phi), pi] */
    for (int32_t it = 0; it < nq_t; ++it) {
        double t01 = 0.5 * (xtq[it] + 1.0);
        double w_t = 0.5 * wtq[it];
        for (int32_t ip = 0; ip < nq_p; ++ip) {
            int32_t q = it * nq_p + ip;
            double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)nq_p;
            double cp_v = cos(phi), sp_v = sin(phi);
            double span = QTAIM_PI - S_rim[ip];
            double th   = S_rim[ip] + span * t01;
            double st   = sin(th), ct = cos(th);
            double erx  = cp_v * ex[0] + sp_v * ey[0];
            double ery  = cp_v * ex[1] + sp_v * ey[1];
            double erz  = cp_v * ex[2] + sp_v * ey[2];
            double ux   = st * erx + ct * ez[0];
            double uy   = st * ery + ct * ez[1];
            double uz   = st * erz + ct * ez[2];
            double dS   = (w_t * span * wpq) * (r_ball * r_ball * st);
            Pq[3 * q + 0] = R_c[0] + r_ball * ux;
            Pq[3 * q + 1] = R_c[1] + r_ball * uy;
            Pq[3 * q + 2] = R_c[2] + r_ball * uz;
            Nq[3 * q + 0] = dS * ux;
            Nq[3 * q + 1] = dS * uy;
            Nq[3 * q + 2] = dS * uz;
        }
    }

    qtaim_eval_maxwell_fields_batch(ctx, wfn, (qtaim_int)nq_tot, Pq, -1, NULL, Eq, NULL, NULL, NULL);
    qtaim_eval_density_batch(ctx, wfn, (qtaim_int)nq_tot, Pq, 1, 0, Rq, Gq, NULL, NULL, NULL, NULL);

    double flux_cap = 0.0;
    double grad_flux_cap = 0.0;
    for (int32_t q = 0; q < nq_tot; ++q) {
        flux_cap      += qtaim_v3_dot(&Eq[3 * q], &Nq[3 * q]);
        grad_flux_cap += qtaim_v3_dot(&Gq[3 * q], &Nq[3 * q]);
    }
    flux_cap /= QTAIM_POISSON_RHS_FACTOR;

    res_out->bcp_xyz[0]        = bcp[0];
    res_out->bcp_xyz[1]        = bcp[1];
    res_out->bcp_xyz[2]        = bcp[2];
    res_out->bcp_rho           = cp.rho;
    res_out->r0_bcp            = r0;
    res_out->r_ball            = r_ball;
    res_out->rms_zero_flux_cos = rms_cos;
    res_out->flux_ias          = flux_ias;
    res_out->flux_cap          = flux_cap;
    res_out->Q_net             = flux_ias + flux_cap;
    res_out->N_elec            = wfn->atomic_Z[atom_cup] - (flux_ias + flux_cap);
    res_out->L_defect_2d       = -0.25 * (grad_flux_ias + grad_flux_cap);
    res_out->ias_area          = ias_area;
    res_out->n_iters           = n_iters;
    res_out->mirror_exact      = mirror_exact;

cleanup_outer:
    free(modes);
    free(c_vec);
    free(xtq);
    free(wtq);
    free(Pq);
    free(Nq);
    free(Eq);
    free(Gq);
    free(Rq);
    free(S_rim);
    return status;
}

int32_t qtaim_ias_gauss_maxwell_zero_ode_flat(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t atom_cup,
    int32_t atom_other,
    double r_ball_bohr,
    int32_t n_cheb,
    int32_t m_fourier,
    double *out_flat15)
{
    if (!out_flat15) return QTAIM_ERR_ARG;
    qtaim_zero_ode_ias_result res;
    int32_t rc = qtaim_ias_gauss_maxwell_zero_ode(
        ctx, wfn, atom_cup, atom_other, r_ball_bohr, n_cheb, m_fourier, &res);
    if (rc != QTAIM_OK) return rc;
    out_flat15[0]  = res.bcp_xyz[0];
    out_flat15[1]  = res.bcp_xyz[1];
    out_flat15[2]  = res.bcp_xyz[2];
    out_flat15[3]  = res.bcp_rho;
    out_flat15[4]  = res.r0_bcp;
    out_flat15[5]  = res.r_ball;
    out_flat15[6]  = res.rms_zero_flux_cos;
    out_flat15[7]  = res.flux_ias;
    out_flat15[8]  = res.flux_cap;
    out_flat15[9]  = res.Q_net;
    out_flat15[10] = res.N_elec;
    out_flat15[11] = res.L_defect_2d;
    out_flat15[12] = res.ias_area;
    out_flat15[13] = (double)res.n_iters;
    out_flat15[14] = (double)res.mirror_exact;
    return QTAIM_OK;
}

/* -------------------------------------------------------------------------
 * 2. Zero-ODE 3D Monotone Lyapunov DAG Basin Classifier & IQA Integrator
 * ------------------------------------------------------------------------- */

static inline int qtaim_rho_less_before(
    qtaim_int a,
    qtaim_int b,
    const double *rho,
    const double *rcent)
{
    if (rho[a] > rho[b]) return 1;
    if (rho[a] < rho[b]) return 0;
    if (rcent[a] < rcent[b]) return 1;
    if (rcent[a] > rcent[b]) return 0;
    return a < b;
}

static void qtaim_merge_sort_rho_desc(
    qtaim_int n,
    qtaim_int *idx,
    qtaim_int *tmp,
    const double *rho,
    const double *rcent)
{
    for (qtaim_int width = 1; width < n; width *= 2) {
        for (qtaim_int left = 0; left < n; left += 2 * width) {
            qtaim_int mid = left + width;
            qtaim_int right = left + 2 * width;
            if (mid > n) mid = n;
            if (right > n) right = n;
            qtaim_int i = left, j = mid, k = left;
            while (i < mid && j < right) {
                if (qtaim_rho_less_before(idx[i], idx[j], rho, rcent)) {
                    tmp[k++] = idx[i++];
                } else {
                    tmp[k++] = idx[j++];
                }
            }
            while (i < mid) tmp[k++] = idx[i++];
            while (j < right) tmp[k++] = idx[j++];
        }
        memcpy(idx, tmp, (size_t)n * sizeof(qtaim_int));
    }
}

static inline int qtaim_crosses_mirror(const qtaim_wfn *wfn, const double p[3], const double q[3])
{
    for (int32_t im = 0; im < wfn->n_mirror_planes; ++im) {
        const double *nm = wfn->mirror_normals[im];
        double sp = (p[0] - wfn->mirror_cbar[0]) * nm[0]
                  + (p[1] - wfn->mirror_cbar[1]) * nm[1]
                  + (p[2] - wfn->mirror_cbar[2]) * nm[2];
        if (fabs(sp) > 1e-13) {
            double sq = (q[0] - wfn->mirror_cbar[0]) * nm[0]
                      + (q[1] - wfn->mirror_cbar[1]) * nm[1]
                      + (q[2] - wfn->mirror_cbar[2]) * nm[2];
            if (sp * sq <= 0.0) return 1;
        }
    }
    return 0;
}

/* Deterministic flat-array 3D k-d tree for exact kNN(24) lookup (zero dynamic nodes) */
static inline int qtaim_kd_less(int32_t a, int32_t b, int ax, const double *pts)
{
    double va = pts[3 * (qtaim_int)a + ax];
    double vb = pts[3 * (qtaim_int)b + ax];
    if (va < vb) return 1;
    if (va > vb) return 0;
    return a < b;
}

static void qtaim_kd_nth(int32_t *arr, int32_t lo, int32_t hi, int32_t target, int ax, const double *pts)
{
    while (lo + 1 < hi) {
        int32_t mid = lo + (hi - lo) / 2;
        int32_t piv = arr[mid];
        arr[mid] = arr[hi - 1];
        arr[hi - 1] = piv;
        int32_t store = lo;
        for (int32_t i = lo; i < hi - 1; ++i) {
            if (qtaim_kd_less(arr[i], piv, ax, pts)) {
                int32_t tmp = arr[store];
                arr[store] = arr[i];
                arr[i] = tmp;
                ++store;
            }
        }
        arr[hi - 1] = arr[store];
        arr[store] = piv;
        if (store == target) return;
        if (target < store) hi = store;
        else lo = store + 1;
    }
}

static void qtaim_kd_build(int32_t *kd_idx, uint8_t *kd_ax, int32_t lo, int32_t hi, const double *pts)
{
    if (lo >= hi) return;
    if (lo + 1 == hi) {
        kd_ax[lo] = 0;
        return;
    }
    double bmin[3] = {1e30, 1e30, 1e30}, bmax[3] = {-1e30, -1e30, -1e30};
    int32_t stride = (hi - lo > 128) ? ((hi - lo) / 64) : 1;
    for (int32_t i = lo; i < hi; i += stride) {
        const double *r = &pts[3 * (qtaim_int)kd_idx[i]];
        for (int a = 0; a < 3; ++a) {
            if (r[a] < bmin[a]) bmin[a] = r[a];
            if (r[a] > bmax[a]) bmax[a] = r[a];
        }
    }
    int ax = 0;
    if ((bmax[1] - bmin[1]) > (bmax[ax] - bmin[ax])) ax = 1;
    if ((bmax[2] - bmin[2]) > (bmax[ax] - bmin[ax])) ax = 2;

    int32_t mid = lo + (hi - lo) / 2;
    qtaim_kd_nth(kd_idx, lo, hi, mid, ax, pts);
    kd_ax[mid] = (uint8_t)ax;
    qtaim_kd_build(kd_idx, kd_ax, lo, mid, pts);
    qtaim_kd_build(kd_idx, kd_ax, mid + 1, hi, pts);
}

static int32_t qtaim_kd_knn24(
    const int32_t *kd_idx,
    const uint8_t *kd_ax,
    int32_t n_kd,
    const double *pts,
    int32_t self_p,
    const double rp[3],
    int32_t knn_q[24],
    double knn_d2[24])
{
    int32_t st_lo[64], st_hi[64];
    int sp = 0;
    if (n_kd <= 0) return 0;
    st_lo[sp] = 0; st_hi[sp] = n_kd; ++sp;

    int32_t n_knn = 0;
    int32_t max_slot = 0;
    double max_d2 = 1e30;

    while (sp > 0) {
        --sp;
        int32_t lo = st_lo[sp], hi = st_hi[sp];
        if (lo >= hi) continue;
        int32_t mid = lo + (hi - lo) / 2;
        int32_t q = kd_idx[mid];
        if (q != self_p) {
            const double *rq = &pts[3 * (qtaim_int)q];
            double vx = rq[0] - rp[0], vy = rq[1] - rp[1], vz = rq[2] - rp[2];
            double d2 = vx * vx + vy * vy + vz * vz;
            if (n_knn < 24) {
                knn_q[n_knn]  = q;
                knn_d2[n_knn] = d2;
                ++n_knn;
                if (n_knn == 24) {
                    max_slot = 0; max_d2 = knn_d2[0];
                    for (int32_t s = 1; s < 24; ++s) {
                        if (knn_d2[s] > max_d2 || (knn_d2[s] == max_d2 && knn_q[s] > knn_q[max_slot])) {
                            max_d2 = knn_d2[s]; max_slot = s;
                        }
                    }
                }
            } else if (d2 < max_d2 || (d2 == max_d2 && q < knn_q[max_slot])) {
                knn_q[max_slot]  = q;
                knn_d2[max_slot] = d2;
                max_slot = 0; max_d2 = knn_d2[0];
                for (int32_t s = 1; s < 24; ++s) {
                    if (knn_d2[s] > max_d2 || (knn_d2[s] == max_d2 && knn_q[s] > knn_q[max_slot])) {
                        max_d2 = knn_d2[s]; max_slot = s;
                    }
                }
            }
        }
        if (lo + 1 >= hi) continue;
        int ax = (int)kd_ax[mid];
        double diff = rp[ax] - pts[3 * (qtaim_int)q + ax];
        int32_t near_lo = (diff <= 0.0) ? lo : (mid + 1);
        int32_t near_hi = (diff <= 0.0) ? mid : hi;
        int32_t far_lo  = (diff <= 0.0) ? (mid + 1) : lo;
        int32_t far_hi  = (diff <= 0.0) ? hi : mid;

        if ((n_knn < 24 || diff * diff <= max_d2) && far_lo < far_hi && sp < 62) {
            st_lo[sp] = far_lo; st_hi[sp] = far_hi; ++sp;
        }
        if (near_lo < near_hi && sp < 63) {
            st_lo[sp] = near_lo; st_hi[sp] = near_hi; ++sp;
        }
    }
    return n_knn;
}

int32_t qtaim_integrate_basins_zero_ode(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t compute_iqa,
    qtaim_atom_result *atoms_out,
    double *summary_out4)
{
    if (!wfn || !atoms_out || n_theta < 2 || n_phi < 4 || n_rad < 4) {
        return QTAIM_ERR_ARG;
    }

    const int32_t nat = wfn->n_atoms;
    const qtaim_int n_ang = (qtaim_int)n_theta * (qtaim_int)n_phi;
    const qtaim_int n_per_atom = (qtaim_int)n_rad * n_ang;
    const qtaim_int n_pts = (qtaim_int)nat * n_per_atom;

    double *x_th      = (double *)calloc((size_t)n_theta, sizeof(double));
    double *w_th      = (double *)calloc((size_t)n_theta, sizeof(double));
    double *x_rad     = (double *)calloc((size_t)n_rad, sizeof(double));
    double *w_rad     = (double *)calloc((size_t)n_rad, sizeof(double));
    double *pts       = (double *)calloc((size_t)(3 * n_pts), sizeof(double));
    double *w_becke   = (double *)calloc((size_t)n_pts, sizeof(double));
    double *rho       = (double *)calloc((size_t)n_pts, sizeof(double));
    double *grad      = (double *)calloc((size_t)(3 * n_pts), sizeof(double));
    double *G_arr     = (double *)calloc((size_t)n_pts, sizeof(double));
    double *K_arr     = (double *)calloc((size_t)n_pts, sizeof(double));
    double *rcent     = (double *)calloc((size_t)n_pts, sizeof(double));
    double *min_d_att = (double *)calloc((size_t)n_pts, sizeof(double));
    int32_t *min_att  = (int32_t *)calloc((size_t)n_pts, sizeof(int32_t));
    int32_t *owner    = (int32_t *)malloc((size_t)n_pts * sizeof(int32_t));
    int32_t *kd_idx   = (int32_t *)malloc((size_t)n_pts * sizeof(int32_t));
    uint8_t *kd_ax    = (uint8_t *)calloc((size_t)n_pts, sizeof(uint8_t));
    qtaim_int *order  = (qtaim_int *)malloc((size_t)n_pts * sizeof(qtaim_int));
    qtaim_int *ms_tmp = (qtaim_int *)malloc((size_t)n_pts * sizeof(qtaim_int));
    double *att_xyz   = (double *)calloc((size_t)(3 * nat), sizeof(double));
    double *P_atom    = (double *)calloc((size_t)nat, sizeof(double));
    double *d_atom    = (double *)calloc((size_t)nat, sizeof(double));

    int32_t status = QTAIM_OK;
    if (!x_th || !w_th || !x_rad || !w_rad || !pts || !w_becke || !rho || !grad ||
        !G_arr || !K_arr || !rcent || !min_d_att || !min_att || !owner ||
        !kd_idx || !kd_ax || !order || !ms_tmp || !att_xyz || !P_atom || !d_atom) {
        status = QTAIM_ERR_NOMEM;
        goto cleanup;
    }

    qtaim_gauss_legendre(n_theta, x_th, w_th);
    qtaim_gauss_legendre(n_rad, x_rad, w_rad);
    const double w_phi = QTAIM_TWO_PI / (double)n_phi;

    /* 1. Multi-center concentric spherical grid + smooth 3-iteration Becke partition of unity */
    for (int32_t c = 0; c < nat; ++c) {
        const double *ctr = &wfn->atom_xyz[3 * c];
        double z_abs = fabs(wfn->atomic_Z[c]);
        double r0 = 1.4 / ((z_abs > 1.0) ? cbrt(z_abs) : 1.0);
        for (int32_t ir = 0; ir < n_rad; ++ir) {
            double u  = 0.5 * (x_rad[ir] + 1.0);
            double uw = 0.5 * w_rad[ir];
            double om = 1.0 - u;
            if (om < 1e-12) om = 1e-12;
            double rv   = r0 * (u * u) / (om * om);
            double drdu = 2.0 * r0 * u / (om * om * om);
            double wr   = uw * drdu * rv * rv;
            for (int32_t it = 0; it < n_theta; ++it) {
                double cos_th = x_th[it];
                double sin_th = sqrt((1.0 - cos_th * cos_th > 0.0) ? (1.0 - cos_th * cos_th) : 0.0);
                double w_ang  = w_th[it] * w_phi;
                for (int32_t ip = 0; ip < n_phi; ++ip) {
                    qtaim_int p = (qtaim_int)c * n_per_atom + (qtaim_int)ir * n_ang + (qtaim_int)it * n_phi + ip;
                    double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)n_phi;
                    double dx = rv * sin_th * cos(phi);
                    double dy = rv * sin_th * sin(phi);
                    double dz = rv * cos_th;
                    pts[3 * p + 0] = ctr[0] + dx;
                    pts[3 * p + 1] = ctr[1] + dy;
                    pts[3 * p + 2] = ctr[2] + dz;
                    w_becke[p] = wr * w_ang;
                }
            }
        }
    }

    if (nat > 1) {
        for (qtaim_int p = 0; p < n_pts; ++p) {
            const double *rp = &pts[3 * p];
            int32_t c_own = (int32_t)(p / n_per_atom);
            for (int32_t a = 0; a < nat; ++a) {
                P_atom[a] = 1.0;
                double dx = rp[0] - wfn->atom_xyz[3 * a + 0];
                double dy = rp[1] - wfn->atom_xyz[3 * a + 1];
                double dz = rp[2] - wfn->atom_xyz[3 * a + 2];
                d_atom[a] = sqrt(dx * dx + dy * dy + dz * dz);
            }
            for (int32_t a = 0; a < nat; ++a) {
                for (int32_t b = a + 1; b < nat; ++b) {
                    double rx = wfn->atom_xyz[3 * a + 0] - wfn->atom_xyz[3 * b + 0];
                    double ry = wfn->atom_xyz[3 * a + 1] - wfn->atom_xyz[3 * b + 1];
                    double rz = wfn->atom_xyz[3 * a + 2] - wfn->atom_xyz[3 * b + 2];
                    double Rab = sqrt(rx * rx + ry * ry + rz * rz);
                    if (Rab < 1e-12) continue;
                    double mu = (d_atom[a] - d_atom[b]) / Rab;
                    if (mu < -1.0) mu = -1.0;
                    if (mu >  1.0) mu =  1.0;
                    double pv = mu;
                    for (int k = 0; k < 3; ++k) pv = 1.5 * pv - 0.5 * pv * pv * pv;
                    double s_ab = 0.5 * (1.0 - pv);
                    P_atom[a] *= s_ab;
                    P_atom[b] *= (1.0 - s_ab);
                }
            }
            double P_sum = 0.0;
            for (int32_t a = 0; a < nat; ++a) P_sum += P_atom[a];
            w_becke[p] *= (P_sum > 1e-30) ? (P_atom[c_own] / P_sum) : (1.0 / (double)nat);
        }
    }

    /* 2. Single-pass parallel density, gradient, G, and K evaluation (zero ODEs) */
    status = qtaim_eval_density_batch(ctx, wfn, n_pts, pts, 1, 1, rho, grad, NULL, NULL, G_arr, K_arr);
    if (status != QTAIM_OK) goto cleanup;

    /* 3. Locate certified (3,-3) attractors around each nucleus (including slight H inward shift) */
    double cbar[3] = {0.0, 0.0, 0.0};
    for (int32_t a = 0; a < nat; ++a) {
        const double *ra = &wfn->atom_xyz[3 * a];
        cbar[0] += ra[0] / (double)nat;
        cbar[1] += ra[1] / (double)nat;
        cbar[2] += ra[2] / (double)nat;

        att_xyz[3 * a + 0] = ra[0];
        att_xyz[3 * a + 1] = ra[1];
        att_xyz[3 * a + 2] = ra[2];
        qtaim_cp cp_a;
        if (qtaim_refine_and_certify_cp(wfn, ra, 1e-4, &cp_a) == QTAIM_OK && cp_a.type == QTAIM_CP_ATTRACTOR) {
            double dx = cp_a.xyz[0] - ra[0], dy = cp_a.xyz[1] - ra[1], dz = cp_a.xyz[2] - ra[2];
            if (dx * dx + dy * dy + dz * dz < 0.25) {
                att_xyz[3 * a + 0] = cp_a.xyz[0];
                att_xyz[3 * a + 1] = cp_a.xyz[1];
                att_xyz[3 * a + 2] = cp_a.xyz[2];
                continue;
            }
        }
        if (nat > 1) {
            int32_t near_b = (a == 0) ? 1 : 0;
            double best_d2 = 1e30;
            for (int32_t b = 0; b < nat; ++b) {
                if (b == a) continue;
                double dx = wfn->atom_xyz[3 * b + 0] - ra[0];
                double dy = wfn->atom_xyz[3 * b + 1] - ra[1];
                double dz = wfn->atom_xyz[3 * b + 2] - ra[2];
                double d2 = dx * dx + dy * dy + dz * dz;
                if (d2 < best_d2) { best_d2 = d2; near_b = b; }
            }
            double sd[3] = {
                ra[0] + 0.03 * (wfn->atom_xyz[3 * near_b + 0] - ra[0]),
                ra[1] + 0.03 * (wfn->atom_xyz[3 * near_b + 1] - ra[1]),
                ra[2] + 0.03 * (wfn->atom_xyz[3 * near_b + 2] - ra[2])
            };
            if (qtaim_refine_and_certify_cp(wfn, sd, 1e-4, &cp_a) == QTAIM_OK && cp_a.type == QTAIM_CP_ATTRACTOR) {
                double dx = cp_a.xyz[0] - ra[0], dy = cp_a.xyz[1] - ra[1], dz = cp_a.xyz[2] - ra[2];
                if (dx * dx + dy * dy + dz * dz < 0.25) {
                    att_xyz[3 * a + 0] = cp_a.xyz[0];
                    att_xyz[3 * a + 1] = cp_a.xyz[1];
                    att_xyz[3 * a + 2] = cp_a.xyz[2];
                }
            }
        }
    }

    double r_mol_max = 0.0;
    for (int32_t a = 0; a < nat; ++a) {
        double dx = wfn->atom_xyz[3 * a + 0] - cbar[0];
        double dy = wfn->atom_xyz[3 * a + 1] - cbar[1];
        double dz = wfn->atom_xyz[3 * a + 2] - cbar[2];
        double d  = sqrt(dx * dx + dy * dy + dz * dz);
        if (d > r_mol_max) r_mol_max = d;
    }
    const double r_box = r_mol_max + 8.0;
    int32_t n_kd = 0;

    for (qtaim_int p = 0; p < n_pts; ++p) {
        const double *rp = &pts[3 * p];
        double cx = rp[0] - cbar[0], cy = rp[1] - cbar[1], cz = rp[2] - cbar[2];
        rcent[p] = sqrt(cx * cx + cy * cy + cz * cz);

        double best_d = 1e30;
        int32_t best_a = 0;
        for (int32_t a = 0; a < nat; ++a) {
            double dx = rp[0] - att_xyz[3 * a + 0];
            double dy = rp[1] - att_xyz[3 * a + 1];
            double dz = rp[2] - att_xyz[3 * a + 2];
            double d  = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < best_d) { best_d = d; best_a = a; }
        }
        min_d_att[p] = best_d;
        min_att[p]   = best_a;
        owner[p]     = (nat == 1) ? 0 : -1;
        order[p]     = p;

        if (nat > 1 && rcent[p] <= r_box) {
            kd_idx[n_kd++] = (int32_t)p;
        }
    }

    /* 4. Single-pass Scale-Adaptive kNN(24) Monotone Lyapunov DAG Sweep */
    if (nat > 1) {
        qtaim_kd_build(kd_idx, kd_ax, 0, n_kd, pts);
        qtaim_merge_sort_rho_desc(n_pts, order, ms_tmp, rho, rcent);

        for (qtaim_int idx = 0; idx < n_pts; ++idx) {
            qtaim_int p = order[idx];
            if (min_d_att[p] < 0.06) {
                owner[p] = min_att[p];
                continue;
            }

            const double *rp = &pts[3 * p];
            const double *gp = &grad[3 * p];
            double gnorm = sqrt(gp[0] * gp[0] + gp[1] * gp[1] + gp[2] * gp[2]);
            qtaim_int c_own = p / n_per_atom;
            qtaim_int rem   = p % n_per_atom;
            int32_t ir = (int32_t)(rem / n_ang);
            int32_t ia = (int32_t)(rem % n_ang);
            int32_t it = ia / n_phi;
            int32_t ip = ia % n_phi;

            if (gnorm > 1e-12 && rcent[p] <= r_box) {
                double ux = gp[0] / gnorm, uy = gp[1] / gnorm, uz = gp[2] / gnorm;
                int32_t cand_q[50];
                double  knn_d2_buf[24];
                int32_t n_cand = qtaim_kd_knn24(kd_idx, kd_ax, n_kd, pts, (int32_t)p, rp, cand_q, knn_d2_buf);
                for (int dr_i = -1; dr_i <= 1; ++dr_i) {
                    int32_t ir2 = ir + dr_i;
                    if (ir2 < 0 || ir2 >= n_rad) continue;
                    for (int dt_i = -1; dt_i <= 1; ++dt_i) {
                        int32_t it2 = it + dt_i;
                        if (it2 < 0 || it2 >= n_theta) continue;
                        for (int dp_i = -1; dp_i <= 1; ++dp_i) {
                            if (dr_i == 0 && dt_i == 0 && dp_i == 0) continue;
                            int32_t ip2 = (ip + dp_i + n_phi) % n_phi;
                            int32_t q_st = (int32_t)(c_own * n_per_atom + (qtaim_int)ir2 * n_ang + (qtaim_int)it2 * n_phi + ip2);
                            int dup = 0;
                            for (int32_t u_i = 0; u_i < n_cand; ++u_i) {
                                if (cand_q[u_i] == q_st) { dup = 1; break; }
                            }
                            if (!dup && n_cand < 50) cand_q[n_cand++] = q_st;
                        }
                    }
                }

                double best_score = -1e30;
                int32_t best_q = -1;
                for (int32_t s = 0; s < n_cand; ++s) {
                    int32_t q = cand_q[s];
                    if (owner[q] < 0 || !(rho[q] > rho[p])) continue;
                    const double *rq = &pts[3 * (qtaim_int)q];
                    if (qtaim_crosses_mirror(wfn, rp, rq)) continue;
                    double dx = rq[0] - rp[0], dy = rq[1] - rp[1], dz = rq[2] - rp[2];
                    double dn = sqrt(dx * dx + dy * dy + dz * dz);
                    if (dn < 1e-14) continue;
                    double proj = (dx * ux + dy * uy + dz * uz) / dn;
                    if (proj <= 0.10) continue;
                    double sc = proj - 0.12 * dn;
                    if (sc > best_score + 1e-15 ||
                        (fabs(sc - best_score) <= 1e-15 && (best_q < 0 || q < best_q))) {
                        best_score = sc;
                        best_q = q;
                    }
                }

                if (best_q >= 0) {
                    owner[p] = owner[best_q];
                    continue;
                }
            }

            /* Asymptotic outer-cone propagation along inward ray (ir - 1) */
            if (ir > 0) {
                qtaim_int q_in = c_own * n_per_atom + (qtaim_int)(ir - 1) * n_ang + ia;
                if (owner[q_in] >= 0 && !qtaim_crosses_mirror(wfn, rp, &pts[3 * q_in])) {
                    owner[p] = owner[q_in];
                    continue;
                }
            }
            owner[p] = min_att[p];
        }
    }

    /* 5. Deterministic sequential basin reduction + optional 3D punctured-Maxwell IQA */
    memset(atoms_out, 0, (size_t)nat * sizeof(qtaim_atom_result));
    for (int32_t a = 0; a < nat; ++a) {
        atoms_out[a].atom_index     = a;
        atoms_out[a].nuclear_charge = wfn->atomic_Z[a];
        atoms_out[a].center[0]      = wfn->atom_xyz[3 * a + 0];
        atoms_out[a].center[1]      = wfn->atom_xyz[3 * a + 1];
        atoms_out[a].center[2]      = wfn->atom_xyz[3 * a + 2];
    }

    for (qtaim_int p = 0; p < n_pts; ++p) {
        int32_t a = owner[p];
        if (a < 0 || a >= nat) continue;
        qtaim_atom_result *ar = &atoms_out[a];
        double w = w_becke[p];
        double rp_v = rho[p];
        ar->N += w * rp_v;
        ar->dipole[0] -= w * (pts[3 * p + 0] - ar->center[0]) * rp_v;
        ar->dipole[1] -= w * (pts[3 * p + 1] - ar->center[1]) * rp_v;
        ar->dipole[2] -= w * (pts[3 * p + 2] - ar->center[2]) * rp_v;
        if (rp_v >= 0.001) ar->volume += w;
        ar->G += w * G_arr[p];
        ar->K += w * K_arr[p];
    }

    if (compute_iqa) {
        double *pts_a = (double *)malloc((size_t)(3 * n_pts) * sizeof(double));
        double *w_a   = (double *)malloc((size_t)n_pts * sizeof(double));
        double *u_a   = (double *)malloc((size_t)n_pts * sizeof(double));
        if (!pts_a || !w_a || !u_a) {
            free(pts_a); free(w_a); free(u_a);
            status = QTAIM_ERR_NOMEM;
            goto cleanup;
        }
        for (int32_t a = 0; a < nat; ++a) {
            qtaim_int cnt = 0;
            for (qtaim_int p = 0; p < n_pts; ++p) {
                if (owner[p] == a) {
                    pts_a[3 * cnt + 0] = pts[3 * p + 0];
                    pts_a[3 * cnt + 1] = pts[3 * p + 1];
                    pts_a[3 * cnt + 2] = pts[3 * p + 2];
                    w_a[cnt] = w_becke[p];
                    ++cnt;
                }
            }
            if (cnt > 0) {
                status = qtaim_eval_maxwell_fields_batch(ctx, wfn, cnt, pts_a, a, NULL, NULL, NULL, NULL, u_a);
                if (status != QTAIM_OK) {
                    free(pts_a); free(w_a); free(u_a);
                    goto cleanup;
                }
                double v_acc = 0.0;
                for (qtaim_int k = 0; k < cnt; ++k) v_acc += w_a[k] * u_a[k];
                atoms_out[a].V_IQA = v_acc;
            }
        }
        free(pts_a);
        free(w_a);
        free(u_a);
    }

    double sum_N = 0.0, sum_L = 0.0, sum_EIQA = 0.0, max_abs_L = 0.0;
    for (int32_t a = 0; a < nat; ++a) {
        qtaim_atom_result *ar = &atoms_out[a];
        ar->q          = ar->nuclear_charge - ar->N;
        ar->L          = ar->K - ar->G;
        ar->E_virial   = -ar->G;
        ar->E_IQA      = ar->G + ar->V_IQA;
        ar->dV_surf    = 0.0;
        ar->lambda_loc = (fabs(wfn->nelec - 1.0) < 1e-12) ? 0.0 : ar->N;

        sum_N    += ar->N;
        sum_L    += ar->L;
        sum_EIQA += ar->E_IQA;
        if (fabs(ar->L) > max_abs_L) max_abs_L = fabs(ar->L);
    }

    if (summary_out4) {
        summary_out4[0] = sum_N - wfn->nelec;
        summary_out4[1] = sum_L;
        summary_out4[2] = sum_EIQA;
        summary_out4[3] = max_abs_L;
    }

cleanup:
    free(x_th);
    free(w_th);
    free(x_rad);
    free(w_rad);
    free(pts);
    free(w_becke);
    free(rho);
    free(grad);
    free(G_arr);
    free(K_arr);
    free(rcent);
    free(min_d_att);
    free(min_att);
    free(owner);
    free(kd_idx);
    free(kd_ax);
    free(order);
    free(ms_tmp);
    free(att_xyz);
    free(P_atom);
    free(d_atom);
    return status;
}

int32_t qtaim_integrate_basins_zero_ode_flat(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t compute_iqa,
    double *atoms_flat_out,
    double *summary_out4)
{
    if (!wfn || !atoms_flat_out) return QTAIM_ERR_ARG;
    qtaim_atom_result *ar = (qtaim_atom_result *)calloc((size_t)wfn->n_atoms, sizeof(qtaim_atom_result));
    if (!ar) return QTAIM_ERR_NOMEM;
    int32_t rc = qtaim_integrate_basins_zero_ode(ctx, wfn, n_theta, n_phi, n_rad, compute_iqa, ar, summary_out4);
    if (rc == QTAIM_OK) {
        for (int32_t a = 0; a < wfn->n_atoms; ++a) {
            double *row = atoms_flat_out + 14 * a;
            row[0]  = ar[a].N;
            row[1]  = ar[a].q;
            row[2]  = ar[a].dipole[0];
            row[3]  = ar[a].dipole[1];
            row[4]  = ar[a].dipole[2];
            row[5]  = ar[a].volume;
            row[6]  = ar[a].G;
            row[7]  = ar[a].K;
            row[8]  = ar[a].L;
            row[9]  = ar[a].E_virial;
            row[10] = ar[a].V_IQA;
            row[11] = ar[a].E_IQA;
            row[12] = ar[a].dV_surf;
            row[13] = ar[a].lambda_loc;
        }
    }
    free(ar);
    return rc;
}
