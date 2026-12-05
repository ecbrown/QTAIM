/*
 * qtaim_ga44_plugin.c — G_{4+M_F,4+M_F,0|M_B,M_B} Schwinger-Bader Core,
 *                       Isomorphic 3x3 Dyadic <-> G_{3,3,0}^+ Witt Bridge,
 *                       Faraday Maxwell Stress, MTH 4c Polar Spinor Horizon,
 *                       Auto-Telescoping Compton POVM, & Sector Plugin Loader
 *
 * Implements CONVENTIONS.md Section 6:
 *   - West-Coast G_{4,4,0} (+1,-1,-1,-1, +1,-1, +1,+1), dim = 256 (zero _Complex, zero VLAs)
 *   - Conformal G_{1,1,0} null Witt pair e_o = 0.5*(g_4 + g_5), e_inf = g_5 - g_4,
 *     and Bader virial dilation bivector D_vir = e_o ^ e_inf = g_4 ^ g_5 (D_vir^2 = +1)
 *   - Bijective 3x3 Gibbs dyadic <-> Grade-2 Witt bivector B_M = 0.5 * sum M_{ij} (w_i ^ w^j)
 *     satisfying [B_A, B_B] == B_{[A, B]} and exact trace recovery
 *   - Faraday bivector F = E + c I_4 B and Maxwell stress sandwich -F v F / (8*pi)
 *   - Madelung-Takabayasi-Hestenes 4c polar spinor decomposition proving
 *     Gamma_e = J^0 = |psi_L|^2 + |psi_S|^2 > 0 even at beta = pi/2 (sigma = 0)
 *   - Auto-telescoping Compton Erf-Maxwell & Furry POVM (lambda_C = 0 on L_BO; 1/c on L_chem)
 *   - Dual in-process + runtime DSO (dlopen / LoadLibraryA) osp(2M_F|2M_B) sector plugins
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

/* West-Coast G_{4,4,0} generator squares:
 *   g_0..g_3 : (+1, -1, -1, -1)  [Spacetime G_{1,3,0}]
 *   g_4..g_5 : (+1, -1)          [Conformal G_{1,1,0}: e_o, e_inf, D_vir = g_4 ^ g_5]
 *   g_6..g_7 : (+1, +1)          [Completes G_{3,3,0} Witt pairs with (g_1,g_2,g_3) & (g_4,g_6,g_7)] */
static const int32_t k_ga44_sig[8] = { +1, -1, -1, -1, +1, -1, +1, +1 };

static inline int qtaim_popcnt8(uint32_t x)
{
    int c = 0;
    uint32_t v = x & 0xFFu;
    while (v) {
        c += (int)(v & 1u);
        v >>= 1u;
    }
    return c;
}

/* Sign of basis blade product E_a * E_b = sign(a, b) * E_{a ^ b} in West-Coast G_{4,4,0} */
static inline int qtaim_ga44_blade_sign(uint32_t a, uint32_t b)
{
    int swaps = 0;
    for (int i = 0; i < 8; ++i) {
        if ((b >> i) & 1u) {
            /* Count set bits in 'a' strictly above bit i */
            swaps += qtaim_popcnt8(a >> (i + 1));
        }
    }
    int s = (swaps & 1) ? -1 : +1;
    uint32_t common = a & b;
    for (int i = 0; i < 8; ++i) {
        if ((common >> i) & 1u) {
            s *= (int)k_ga44_sig[i];
        }
    }
    return s;
}

int32_t qtaim_ga44_metric_sig(int32_t *sig_out8)
{
    if (!sig_out8) return QTAIM_ERR_ARG;
    for (int i = 0; i < 8; ++i) sig_out8[i] = k_ga44_sig[i];
    return QTAIM_OK;
}

void qtaim_mv44_zero(qtaim_mv44 *out)
{
    if (out) memset(out->c, 0, sizeof(out->c));
}

void qtaim_mv44_scalar(double s, qtaim_mv44 *out)
{
    if (!out) return;
    memset(out->c, 0, sizeof(out->c));
    out->c[0] = s;
}

int32_t qtaim_mv44_blade(uint32_t mask, double coeff, qtaim_mv44 *out)
{
    if (!out || mask >= QTAIM_GA44_DIM) return QTAIM_ERR_ARG;
    memset(out->c, 0, sizeof(out->c));
    out->c[mask] = coeff;
    return QTAIM_OK;
}

int32_t qtaim_mv44_gp(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out)
{
    if (!A || !B || !out) return QTAIM_ERR_ARG;
    qtaim_mv44 res;
    memset(res.c, 0, sizeof(res.c));
    for (uint32_t a = 0; a < QTAIM_GA44_DIM; ++a) {
        double ca = A->c[a];
        if (ca == 0.0) continue;
        for (uint32_t b = 0; b < QTAIM_GA44_DIM; ++b) {
            double cb = B->c[b];
            if (cb == 0.0) continue;
            res.c[a ^ b] += (double)qtaim_ga44_blade_sign(a, b) * ca * cb;
        }
    }
    *out = res;
    return QTAIM_OK;
}

int32_t qtaim_mv44_wedge(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out)
{
    if (!A || !B || !out) return QTAIM_ERR_ARG;
    qtaim_mv44 res;
    memset(res.c, 0, sizeof(res.c));
    for (uint32_t a = 0; a < QTAIM_GA44_DIM; ++a) {
        double ca = A->c[a];
        if (ca == 0.0) continue;
        for (uint32_t b = 0; b < QTAIM_GA44_DIM; ++b) {
            if ((a & b) != 0u) continue;
            double cb = B->c[b];
            if (cb == 0.0) continue;
            res.c[a ^ b] += (double)qtaim_ga44_blade_sign(a, b) * ca * cb;
        }
    }
    *out = res;
    return QTAIM_OK;
}

/* Dorst left contraction A _| B: grade(a ^ b) == grade(b) - grade(a), i.e., (a & b) == a */
int32_t qtaim_mv44_lcontract(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out)
{
    if (!A || !B || !out) return QTAIM_ERR_ARG;
    qtaim_mv44 res;
    memset(res.c, 0, sizeof(res.c));
    for (uint32_t a = 0; a < QTAIM_GA44_DIM; ++a) {
        double ca = A->c[a];
        if (ca == 0.0) continue;
        for (uint32_t b = 0; b < QTAIM_GA44_DIM; ++b) {
            if ((a & b) != a) continue;
            double cb = B->c[b];
            if (cb == 0.0) continue;
            res.c[a ^ b] += (double)qtaim_ga44_blade_sign(a, b) * ca * cb;
        }
    }
    *out = res;
    return QTAIM_OK;
}

int32_t qtaim_mv44_reverse(const qtaim_mv44 *A, qtaim_mv44 *out)
{
    if (!A || !out) return QTAIM_ERR_ARG;
    qtaim_mv44 res;
    for (uint32_t a = 0; a < QTAIM_GA44_DIM; ++a) {
        int g = qtaim_popcnt8(a);
        double s = (((g * (g - 1)) / 2) & 1) ? -1.0 : +1.0;
        res.c[a] = s * A->c[a];
    }
    *out = res;
    return QTAIM_OK;
}

int32_t qtaim_mv44_commutator(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out)
{
    if (!A || !B || !out) return QTAIM_ERR_ARG;
    qtaim_mv44 ab, ba;
    qtaim_mv44_gp(A, B, &ab);
    qtaim_mv44_gp(B, A, &ba);
    for (int i = 0; i < QTAIM_GA44_DIM; ++i) out->c[i] = ab.c[i] - ba.c[i];
    return QTAIM_OK;
}

int32_t qtaim_mv44_null_conformal(
    qtaim_mv44 *eo_out,
    qtaim_mv44 *einf_out,
    qtaim_mv44 *dvir_out)
{
    qtaim_mv44 eo, einf, dvir;
    qtaim_mv44_zero(&eo);
    qtaim_mv44_zero(&einf);
    eo.c[1u << 4]   =  0.5;
    eo.c[1u << 5]   =  0.5;
    einf.c[1u << 4] = -1.0;
    einf.c[1u << 5] =  1.0;
    qtaim_mv44_wedge(&eo, &einf, &dvir);
    if (eo_out)   *eo_out   = eo;
    if (einf_out) *einf_out = einf;
    if (dvir_out) *dvir_out = dvir;
    return QTAIM_OK;
}

/* Helper: build 3 Witt null pairs (w_i, w^i) in G_{3,3,0} subset G_{4,4,0}
 * pairing spatial minus (g_1, g_2, g_3) with plus (g_4, g_6, g_7):
 *   w_i = (p_i + g_i) / sqrt(2),   w^i = (p_i - g_i) / sqrt(2),   w_i . w^j = +delta_i^j */
static void qtaim_build_witt33_pairs(qtaim_mv44 w_dn[3], qtaim_mv44 w_up[3])
{
    static const uint32_t m_bit[3] = { 1u << 1, 1u << 2, 1u << 3 };
    static const uint32_t p_bit[3] = { 1u << 4, 1u << 6, 1u << 7 };
    const double inv_rt2 = 0.70710678118654752440;
    for (int i = 0; i < 3; ++i) {
        qtaim_mv44_zero(&w_dn[i]);
        qtaim_mv44_zero(&w_up[i]);
        w_dn[i].c[p_bit[i]] =  inv_rt2;
        w_dn[i].c[m_bit[i]] =  inv_rt2;
        w_up[i].c[p_bit[i]] =  inv_rt2;
        w_up[i].c[m_bit[i]] = -inv_rt2;
    }
}

int32_t qtaim_dyadic3x3_to_witt44(const double *M9, qtaim_mv44 *B_out)
{
    if (!M9 || !B_out) return QTAIM_ERR_ARG;
    qtaim_mv44 w_dn[3], w_up[3], acc, wij;
    qtaim_build_witt33_pairs(w_dn, w_up);
    qtaim_mv44_zero(&acc);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double mij = 0.5 * M9[3 * i + j];
            if (mij == 0.0) continue;
            qtaim_mv44_wedge(&w_dn[i], &w_up[j], &wij);
            for (int b = 0; b < QTAIM_GA44_DIM; ++b) {
                acc.c[b] += mij * wij.c[b];
            }
        }
    }
    *B_out = acc;
    return QTAIM_OK;
}

int32_t qtaim_witt44_to_dyadic3x3(const qtaim_mv44 *B_in, double *M9_out, double *trace_out)
{
    if (!B_in || !M9_out) return QTAIM_ERR_ARG;
    qtaim_mv44 w_dn[3], w_up[3], comm, prod1, prod2;
    qtaim_build_witt33_pairs(w_dn, w_up);
    double tr = 0.0;
    for (int j = 0; j < 3; ++j) {
        qtaim_mv44_commutator(B_in, &w_dn[j], &comm);
        for (int i = 0; i < 3; ++i) {
            /* Scalar inner product w^i . comm = 0.5 * <w^i * comm + comm * w^i>_0 */
            qtaim_mv44_gp(&w_up[i], &comm, &prod1);
            qtaim_mv44_gp(&comm, &w_up[i], &prod2);
            double val = 0.5 * (prod1.c[0] + prod2.c[0]);
            M9_out[3 * i + j] = val;
            if (i == j) tr += val;
        }
    }
    if (trace_out) *trace_out = tr;
    return QTAIM_OK;
}

int32_t qtaim_maxwell_faraday_stress44(
    const double *E3,
    const double *B3,
    double c_au,
    qtaim_mv44 *F_out,
    double *lagrangian_em_out,
    double *energy_dens_out,
    double *poynting3_out,
    double *T_dyadic9_out)
{
    if (!E3 || !B3) return QTAIM_ERR_ARG;
    double c = (c_au > 0.0) ? c_au : QTAIM_C_AU;
    /* F = sum_{k=1}^3 E_k (g_k g_0) + c * I_4 * sum_{k=1}^3 B_k (g_k g_0) */
    qtaim_mv44 F, I4, Bev, Bdual, gk_g0, g0, tmp, tv;
    qtaim_mv44_zero(&F);
    qtaim_mv44_zero(&Bev);
    qtaim_mv44_blade(0x0Fu, 1.0, &I4); /* g_0 ^ g_1 ^ g_2 ^ g_3 */
    qtaim_mv44_blade(0x01u, 1.0, &g0);

    for (int k = 0; k < 3; ++k) {
        qtaim_mv44 gk;
        qtaim_mv44_blade(1u << (k + 1), 1.0, &gk);
        qtaim_mv44_gp(&gk, &g0, &gk_g0);
        for (int b = 0; b < QTAIM_GA44_DIM; ++b) {
            F.c[b]   += E3[k] * gk_g0.c[b];
            Bev.c[b] += c * B3[k] * gk_g0.c[b];
        }
    }
    qtaim_mv44_gp(&I4, &Bev, &Bdual);
    for (int b = 0; b < QTAIM_GA44_DIM; ++b) F.c[b] += Bdual.c[b];
    if (F_out) *F_out = F;

    /* L_EM = <F^2>_0 / (8 * pi) = (|E|^2 - c^2 |B|^2) / (8 * pi) */
    qtaim_mv44 F2;
    qtaim_mv44_gp(&F, &F, &F2);
    const double inv_8pi = 1.0 / QTAIM_MAXWELL_ENERGY_DIV;
    if (lagrangian_em_out) *lagrangian_em_out = inv_8pi * F2.c[0];

    /* Energy-momentum 4-vector T(g_0) = -(1/(8*pi)) * F * g_0 * F */
    qtaim_mv44_gp(&F, &g0, &tmp);
    qtaim_mv44_gp(&tmp, &F, &tv);
    if (energy_dens_out) *energy_dens_out = -inv_8pi * tv.c[0x01u]; /* g_0 component */
    if (poynting3_out) {
        /* Contravariant spatial components of T^{0k} (g_k^2 = -1 => +tv.c[g_k] * c) */
        for (int k = 0; k < 3; ++k) {
            poynting3_out[k] = -c * inv_8pi * tv.c[(size_t)1 << (k + 1)];
        }
    }
    if (T_dyadic9_out) {
        /* 3x3 Maxwell stress dyadic T_ij = - <g_i * (-(1/(8*pi)) * F * g_j * F)>_0 */
        for (int j = 0; j < 3; ++j) {
            qtaim_mv44 gj;
            qtaim_mv44_blade(1u << (j + 1), 1.0, &gj);
            qtaim_mv44_gp(&F, &gj, &tmp);
            qtaim_mv44_gp(&tmp, &F, &tv);
            for (int i = 0; i < 3; ++i) {
                /* Since g_i^2 = -1, <g_i * X>_0 = -X.c[g_i], so -<g_i * (-inv_8pi * tv)>_0 = -inv_8pi * tv.c[g_i] */
                T_dyadic9_out[3 * i + j] = -inv_8pi * tv.c[(size_t)1 << (i + 1)];
            }
        }
    }
    return QTAIM_OK;
}

int32_t qtaim_covariant_dipole44(
    const double *d_raw3,
    double Q_net,
    const double *shift_Y3,
    qtaim_mv44 *D_orig_out,
    qtaim_mv44 *D_shifted_out,
    double *d_shifted3_out)
{
    if (!d_raw3 || !shift_Y3) return QTAIM_ERR_ARG;
    qtaim_mv44 eo, einf, D0, T, Trev, y_vec, y_inf, tmp, D1;
    qtaim_mv44_null_conformal(&eo, &einf, NULL);
    qtaim_mv44_zero(&D0);
    qtaim_mv44_zero(&y_vec);
    for (int k = 0; k < 3; ++k) {
        D0.c[(size_t)1 << (k + 1)]    = d_raw3[k];
        y_vec.c[(size_t)1 << (k + 1)] = shift_Y3[k];
    }
    for (int b = 0; b < QTAIM_GA44_DIM; ++b) D0.c[b] += Q_net * eo.c[b];

    /* T_{-Y0} = 1 + 0.5 * (Y0 ^ e_inf) */
    qtaim_mv44_wedge(&y_vec, &einf, &y_inf);
    qtaim_mv44_scalar(1.0, &T);
    for (int b = 0; b < QTAIM_GA44_DIM; ++b) T.c[b] += 0.5 * y_inf.c[b];
    qtaim_mv44_reverse(&T, &Trev);

    qtaim_mv44_gp(&T, &D0, &tmp);
    qtaim_mv44_gp(&tmp, &Trev, &D1);

    if (D_orig_out)    *D_orig_out    = D0;
    if (D_shifted_out) *D_shifted_out = D1;
    if (d_shifted3_out) {
        for (int k = 0; k < 3; ++k) d_shifted3_out[k] = D1.c[(size_t)1 << (k + 1)];
    }
    return QTAIM_OK;
}

/* Canonical 8-blade basis of even Spacetime Algebra G_{1,3,0}^+ subset G_{4,4,0}^+:
 *   Large Pauli block (a = 0..3): { 1 (0x00), g_2^g_1 (-0x06), g_3^g_1 (-0x0A), g_3^g_2 (-0x0C) }
 *   Small Pauli block (a = 4..7): { g_3^g_0 (-0x09), g_1^g_0 (-0x03), g_2^g_0 (-0x05), g_0123 (+0x0F) } */
static const uint32_t k_sta_even_mask[8] = { 0x00u, 0x06u, 0x0Au, 0x0Cu, 0x09u, 0x03u, 0x05u, 0x0Fu };
static const double   k_sta_even_sign[8] = { +1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  +1.0  };

int32_t qtaim_dirac_polar_mth(
    const double *spinor_even8,
    double *gamma_osm_out,
    double *sigma_bar_out,
    double *omega_ps_out,
    double *rho0_out,
    double *beta_yt_out,
    double *current4_out,
    double *rotor_even8_out)
{
    if (!spinor_even8) return QTAIM_ERR_ARG;
    qtaim_mv44 psi, psi_rev, pp, I4, pp_I4, g0, tmp, J, phase_inv, R_mv;
    qtaim_mv44_zero(&psi);
    for (int a = 0; a < 8; ++a) {
        psi.c[k_sta_even_mask[a]] += k_sta_even_sign[a] * spinor_even8[a];
    }
    qtaim_mv44_reverse(&psi, &psi_rev);
    qtaim_mv44_gp(&psi, &psi_rev, &pp);
    qtaim_mv44_blade(0x0Fu, 1.0, &I4);
    qtaim_mv44_gp(&pp, &I4, &pp_I4);

    /* psi * ~psi = sigma + I_4 * omega; since I_4^2 = -1, omega = - <(psi * ~psi) * I_4>_0 */
    double sigma = pp.c[0];
    double omega = -pp_I4.c[0];
    double rho0  = hypot(sigma, omega);
    double beta  = (rho0 > 0.0) ? atan2(omega, sigma) : 0.0;

    /* Dirac 4-current J = psi * g_0 * ~psi */
    qtaim_mv44_blade(0x01u, 1.0, &g0);
    qtaim_mv44_gp(&psi, &g0, &tmp);
    qtaim_mv44_gp(&tmp, &psi_rev, &J);

    /* Contravariant J^mu: J^0 = <g_0 J>_0 = +J.c[g_0]; J^k = <g^k J>_0 = -<g_k J>_0 = +J.c[g_k] */
    double j0 = J.c[0x01u];
    if (gamma_osm_out) *gamma_osm_out = j0;
    if (sigma_bar_out) *sigma_bar_out = sigma;
    if (omega_ps_out)  *omega_ps_out  = omega;
    if (rho0_out)      *rho0_out      = rho0;
    if (beta_yt_out)   *beta_yt_out   = beta;
    if (current4_out) {
        current4_out[0] = j0;
        current4_out[1] = J.c[0x02u];
        current4_out[2] = J.c[0x04u];
        current4_out[3] = J.c[0x08u];
    }
    if (rotor_even8_out) {
        if (rho0 > 1e-30) {
            double inv_rt = 1.0 / sqrt(rho0);
            qtaim_mv44_zero(&phase_inv);
            phase_inv.c[0x00u] =  inv_rt * cos(0.5 * beta);
            phase_inv.c[0x0Fu] = -inv_rt * sin(0.5 * beta);
            qtaim_mv44_gp(&phase_inv, &psi, &R_mv);
            for (int a = 0; a < 8; ++a) {
                rotor_even8_out[a] = k_sta_even_sign[a] * R_mv.c[k_sta_even_mask[a]];
            }
        } else {
            memset(rotor_even8_out, 0, 8 * sizeof(double));
            rotor_even8_out[0] = 1.0;
        }
    }
    return QTAIM_OK;
}

double qtaim_resolve_horizon_lambda_c(int32_t horizon_mode, uint32_t plugin_caps, double c_au)
{
    double c = (c_au > 0.0) ? c_au : QTAIM_C_AU;
    if (horizon_mode == QTAIM_HORIZON_SHARP) {
        return 0.0;
    }
    if (horizon_mode == QTAIM_HORIZON_COMPTON) {
        return 1.0 / c;
    }
    /* QTAIM_HORIZON_AUTO: sharp Heaviside on L_BO; Compton POVM 1/c on relativistic / non-BO L_chem */
    if ((plugin_caps & (QTAIM_PCAP_RELATIVISTIC | QTAIM_PCAP_NONBO_WEYL)) != 0u) {
        return 1.0 / c;
    }
    return 0.0;
}

int32_t qtaim_compton_erf_coulomb(double r, double lambda_c, double *phi_out, double *e_rad_out)
{
    if (r < 0.0) return QTAIM_ERR_ARG;
    if (lambda_c <= 0.0) {
        double r_safe = (r > 1e-18) ? r : 1e-18;
        if (phi_out)   *phi_out   = 1.0 / r_safe;
        if (e_rad_out) *e_rad_out = 1.0 / (r_safe * r_safe);
        return QTAIM_OK;
    }
    const double rt2_lam = 1.41421356237309504880 * lambda_c;
    const double two_over_rtpi = 1.12837916709551257390;
    double u = r / rt2_lam;
    if (u < 1e-4) {
        /* Nonsingular core Taylor series: erf(u)/r and [erf(u) - (2/sqrt(pi)) u exp(-u^2)] / r^2 */
        double u2 = u * u;
        double u4 = u2 * u2;
        if (phi_out) {
            *phi_out = (two_over_rtpi / rt2_lam) * (1.0 - u2 / 3.0 + u4 / 10.0);
        }
        if (e_rad_out) {
            *e_rad_out = (two_over_rtpi / (rt2_lam * rt2_lam * rt2_lam)) * r * (2.0 / 3.0 - 2.0 * u2 / 5.0 + u4 / 7.0);
        }
        return QTAIM_OK;
    }
    double erfu = erf(u);
    if (phi_out) *phi_out = erfu / r;
    if (e_rad_out) {
        *e_rad_out = (erfu - two_over_rtpi * u * exp(-u * u)) / (r * r);
    }
    return QTAIM_OK;
}

double qtaim_compton_povm_weight(double s_signed, double mean_curv_H, double lambda_c)
{
    if (lambda_c <= 0.0) {
        if (s_signed < 0.0) return 1.0;
        if (s_signed > 0.0) return 0.0;
        return 0.5;
    }
    const double rt2 = 1.41421356237309504880;
    const double inv_rt2pi = 0.39894228040143267794;
    double u = s_signed / (rt2 * lambda_c);
    return 0.5 * erfc(u) + lambda_c * inv_rt2pi * mean_curv_H * exp(-u * u);
}

int32_t qtaim_wfn_set_xc_metadata(qtaim_wfn *wfn, int32_t xc_tier, double trunc_residual, double lambda_c)
{
    if (!wfn || xc_tier < QTAIM_XC_NONE || xc_tier > QTAIM_XC_UNAVAILABLE || lambda_c < 0.0) {
        return QTAIM_ERR_ARG;
    }
    /* metadata cannot supply a missing pair density: only a cumulant setter clears that state */
    if (xc_tier == QTAIM_XC_UNAVAILABLE) qtaim_wfn_mark_pair_unavailable(wfn);
    else wfn->xc_tier = xc_tier;
    wfn->xc_trunc_residual = trunc_residual;
    wfn->horizon_lambda_c = lambda_c;
    return QTAIM_OK;
}

int32_t qtaim_wfn_xc_info(const qtaim_wfn *wfn, int32_t *xc_tier_out, double *trunc_residual_out, double *lambda_c_out)
{
    if (!wfn) return QTAIM_ERR_ARG;
    if (xc_tier_out)        *xc_tier_out        = wfn->pair_unavailable ? QTAIM_XC_UNAVAILABLE : wfn->xc_tier;
    if (trunc_residual_out) *trunc_residual_out = wfn->xc_trunc_residual;
    if (lambda_c_out)       *lambda_c_out       = wfn->horizon_lambda_c;
    return QTAIM_OK;
}

qtaim_wfn *qtaim_wfn_from_sector_plugin(qtaim_ctx *ctx, const qtaim_sector_plugin *plugin, int32_t *status_out)
{
    if (!plugin || plugin->abi_version != QTAIM_PLUGIN_ABI_V1 || !plugin->build_wfn) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    qtaim_wfn *wfn = NULL;
    int32_t rc = plugin->build_wfn(plugin->provider_ctx, ctx, &wfn);
    if (rc != QTAIM_OK || !wfn) {
        if (status_out) *status_out = (rc != QTAIM_OK) ? rc : QTAIM_ERR_PARSE;
        return NULL;
    }
    double lam_c = qtaim_resolve_horizon_lambda_c(plugin->horizon_mode, plugin->capabilities, wfn->c_light);
    qtaim_wfn_set_xc_metadata(wfn, plugin->xc_tier, plugin->xc_trunc_residual, lam_c);
    if (status_out) *status_out = QTAIM_OK;
    return wfn;
}

struct qtaim_plugin_dso {
#if defined(_WIN32)
    HMODULE handle;
#else
    void   *handle;
#endif
};

qtaim_plugin_dso *qtaim_plugin_load_dso(
    const char *dso_path,
    const char *init_symbol,
    qtaim_sector_plugin *plugin_out,
    int32_t *status_out)
{
    if (!dso_path || !plugin_out) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    memset(plugin_out, 0, sizeof(*plugin_out));
    const char *sym_name = (init_symbol && init_symbol[0]) ? init_symbol : "qtaim_plugin_init_v1";

#if defined(_WIN32)
    HMODULE h = LoadLibraryA(dso_path);
    if (!h) {
        if (status_out) *status_out = QTAIM_ERR_IO;
        return NULL;
    }
    FARPROC fp = GetProcAddress(h, sym_name);
    if (!fp) {
        FreeLibrary(h);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    qtaim_plugin_init_fn init_fn = NULL;
    memcpy(&init_fn, &fp, sizeof(init_fn));
#elif !defined(QTAIM_DISABLE_DLOPEN)
    void *h = dlopen(dso_path, RTLD_NOW | RTLD_LOCAL);
    if (!h) {
        if (status_out) *status_out = QTAIM_ERR_IO;
        return NULL;
    }
    void *sym = dlsym(h, sym_name);
    if (!sym) {
        dlclose(h);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    qtaim_plugin_init_fn init_fn = NULL;
    memcpy(&init_fn, &sym, sizeof(init_fn));
#else
    (void)sym_name;
    if (status_out) *status_out = QTAIM_ERR_IO;
    return NULL;
#endif

    int32_t rc = init_fn(plugin_out);
    if (rc != QTAIM_OK || plugin_out->abi_version != QTAIM_PLUGIN_ABI_V1) {
#if defined(_WIN32)
        FreeLibrary(h);
#elif !defined(QTAIM_DISABLE_DLOPEN)
        dlclose(h);
#endif
        if (status_out) *status_out = (rc != QTAIM_OK) ? rc : QTAIM_ERR_PARSE;
        return NULL;
    }
    qtaim_plugin_dso *dso = (qtaim_plugin_dso *)calloc(1, sizeof(qtaim_plugin_dso));
    if (!dso) {
        if (plugin_out->destroy) plugin_out->destroy(plugin_out->provider_ctx);
#if defined(_WIN32)
        FreeLibrary(h);
#elif !defined(QTAIM_DISABLE_DLOPEN)
        dlclose(h);
#endif
        if (status_out) *status_out = QTAIM_ERR_NOMEM;
        return NULL;
    }
    dso->handle = h;
    if (status_out) *status_out = QTAIM_OK;
    return dso;
}

void qtaim_plugin_unload_dso(qtaim_plugin_dso *dso, qtaim_sector_plugin *plugin_inout)
{
    if (plugin_inout) {
        if (plugin_inout->destroy) {
            plugin_inout->destroy(plugin_inout->provider_ctx);
        }
        memset(plugin_inout, 0, sizeof(*plugin_inout));
    }
    if (!dso) return;
#if defined(_WIN32)
    if (dso->handle) FreeLibrary(dso->handle);
#elif !defined(QTAIM_DISABLE_DLOPEN)
    if (dso->handle) dlclose(dso->handle);
#endif
    free(dso);
}
