/*
 * qtaim_wfx_4c_iqa.c — Exact 4-component relativistic pair density AOM/IQA
 *
 * Partitions molecules and closed/open-shell/correlated 4c DIRAC wavefunctions using
 * Biegler-Koenig leaf quadrature paired with analytical McMurchie-Davidson R^C and
 * Breit retardation R^K Hermite kernels over electron 2:
 *   - T_Dirac kinetic energy (exact L/S kinetic balance form via QTAIM_WFX_4C engine)
 *   - V_ne intra/inter-atomic & V_nn
 *   - V_ee Coulomb (1/r12), Gaunt (-(alpha1.alpha2)/r12), and full Breit retardation
 *     (-0.5*(alpha1.alpha2/r12 + (alpha1.r12)(alpha2.r12)/r12^3)) Hartree + XC/cumulant
 *   - Spinor AOM S_{pq}(A), localization lambda(A), and delocalization delta(A,B)
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

#define QTAIM_4C_IQA_SCREEN_EXP 140.0
#define QTAIM_4C_IQA_ASYM_T     50.0
#define QTAIM_4C_IQA_SC_MAXL    12
#define QTAIM_4C_IQA_SC_NMONO   455 /* qtaim_tuv_idx(12 + 1, 0, 0) */

/* Flat per-thread leaf sample accumulator filled by BK sample_sink. */
typedef struct qtaim_4c_iqa_bucket {
    double *xyz;
    double *wts;
    int32_t *basin;
    size_t len;
    size_t cap;
} qtaim_4c_iqa_bucket;

typedef struct qtaim_4c_iqa_collector {
    int32_t n_threads;
    int32_t n_basins;
    qtaim_4c_iqa_bucket *buckets;
} qtaim_4c_iqa_collector;

static int32_t qtaim_4c_iqa_sample_sink(
    int32_t basin_idx,
    int32_t atom_idx,
    int32_t tid,
    qtaim_int n_pts,
    const double *xyz_pts,
    const double *weights,
    void *user)
{
    (void)atom_idx;
    qtaim_4c_iqa_collector *col = (qtaim_4c_iqa_collector *)user;
    if (!col || tid < 0 || tid >= col->n_threads || n_pts < 0) return QTAIM_ERR_ARG;
    if (n_pts == 0) return QTAIM_OK;
    qtaim_4c_iqa_bucket *b = &col->buckets[tid];
    size_t add = (size_t)n_pts;
    if (add > SIZE_MAX - b->len) return QTAIM_ERR_RANGE;
    size_t need = b->len + add;
    if (need > b->cap) {
        size_t next = b->cap ? b->cap : 1024u;
        while (next < need) {
            if (next > SIZE_MAX / 2u) { next = need; break; }
            next *= 2u;
        }
        if (next > SIZE_MAX / (3u * sizeof(double))) return QTAIM_ERR_RANGE;
        double *nxyz = (double *)realloc(b->xyz, next * 3u * sizeof(double));
        if (!nxyz) return QTAIM_ERR_NOMEM;
        b->xyz = nxyz;
        double *nwts = (double *)realloc(b->wts, next * sizeof(double));
        if (!nwts) return QTAIM_ERR_NOMEM;
        b->wts = nwts;
        int32_t *nbas = (int32_t *)realloc(b->basin, next * sizeof(int32_t));
        if (!nbas) return QTAIM_ERR_NOMEM;
        b->basin = nbas;
        b->cap = next;
    }
    memcpy(b->xyz + b->len * 3u, xyz_pts, add * 3u * sizeof(double));
    memcpy(b->wts + b->len, weights, add * sizeof(double));
    for (size_t i = 0; i < add; ++i) b->basin[b->len + i] = basin_idx;
    b->len = need;
    return QTAIM_OK;
}

typedef struct qtaim_4c_sp_pair {
    int32_t sa;
    int32_t sb;
    int32_t L_pair;
    int32_t L_c;
    int32_t L_ls;
    int32_t n_tuv;
    int32_t has_coul;
    int32_t has_gaunt;
    int32_t sc_center_idx; /* -1 if two-center or L_pair > QTAIM_4C_IQA_SC_MAXL */
    uint8_t has_h_coul;
    uint8_t has_h_gaunt;
    uint8_t has_ll;
    uint8_t has_ss;
    uint8_t has_ls;
    double  p;
    double  inv_p32;
    double  inv_2p;
    double  P[3];
    double  sym_mult;
    int32_t max_la[3];
    int32_t max_lb[3];
    int32_t max_c_la[3];
    int32_t max_c_lb[3];
    int32_t max_ls_la[3];
    int32_t max_ls_lb[3];
    size_t  e_off;     /* offset into flat E table: x, y, z spans packed back-to-back */
    size_t  h_off;     /* offset into flat H_coul / H_j tables (in n_tuv units) */
    double  e_deg_c[QTAIM_MAX_LPAIR + 1];  /* strict degree-wise bound on |E| for LL/SS */
    double  e_deg_ls[QTAIM_MAX_LPAIR + 1]; /* strict degree-wise bound on |E| for LS */
    uint64_t mask_ayz_ll, mask_byz_ll;
    uint64_t mask_ayz_ss, mask_byz_ss;
    uint64_t mask_ayz_ls, mask_byz_ls;
    uint8_t  mask_lza_ll, mask_lzb_ll;
    uint8_t  mask_lza_ss, mask_lzb_ss;
    uint8_t  mask_lza_ls, mask_lzb_ls;
    double  h_c_cap;
    double  h_g_cap;
    uint32_t n_pp_ll;
    uint32_t n_pp_ss;
    uint32_t n_pp_ls;
    uint32_t n_prim_pairs;
    size_t   prim_pair_off;
} qtaim_4c_sp_pair;

typedef struct qtaim_4c_prim_pair {
    int32_t mu;
    int32_t nu;
    int32_t ap;
    int32_t bp;
    int32_t kap;
    int32_t kbp;
    uint8_t lxa, lya, lza;
    uint8_t lxb, lyb, lzb;
    uint8_t is_ls;
    uint8_t is_k2;
    uint16_t n_idx;   /* qtaim_tuv_idx(lxa+lxb, lya+lyb, lza+lzb) when L <= SC_MAXL */
    uint8_t n_m_base; /* ((nx+1)>>1) + ((ny+1)>>1) + ((nz+1)>>1) */
    uint8_t n_m_max;  /* (nx>>1) + (ny>>1) + (nz>>1) */
} qtaim_4c_prim_pair;

typedef struct qtaim_4c_k2_nz {
    uint16_t u, v, x, y;
    double lr, li;
} qtaim_4c_k2_nz;

typedef struct qtaim_4c_iqa_engine {
    const qtaim_wfx_4c_density *d;
    uint32_t flags;
    int32_t need_coul;
    int32_t need_gaunt;
    int32_t need_breit;
    int32_t need_aom;

    int32_t n_shells;
    int32_t *sh_act_off;   /* [n_shells + 1] */
    int32_t *sh_act_prims; /* active primitives per shell */
    int32_t *prim_act_id;  /* [d->n_prims], -1 or index in [0, n_act_prims) */
    int32_t  n_act_prims;

    /* Compact active-spinor coeff table for surviving active primitives:
     * idx = ((prim_act * 2 + sp) * n_act + ai) */
    double *c_act_re;
    double *c_act_im;
    double *d_dense_re; /* [n_act * n_act] */
    double *d_dense_im; /* [n_act * n_act] */

    /* Optional k2 active spinor dense slice packed [prim_k2][0=re0,1=im0,2=re1,3=im1][nk] */
    int32_t  n_k2_act;
    int32_t *prim_k2_id;    /* [d->n_prims], -1 or [0, n_k2_prims) */
    int32_t  n_k2_prims;
    double  *c_k2_pack;
    double  *c_k2_xpack;    /* [nk_prims * nk * 4]: {cr0, ci0, cr1, ci1} per x */
    double  *prim_ck2_l2;   /* [nk_prims]: ||c_k2[kp]||_2 */
    double  *sh_ck2_comp;   /* [n_shells * 2]: max |c_k2_re|+|c_k2_im| for L (0) and S (1) */
    double  *sh_ck2_l2;     /* [n_shells * 2]: max ||c_k2||_2 for L (0) and S (1) */
    qtaim_4c_k2_nz *k2_nz;
    size_t   n_k2_nz;

    /* Same-center far-field Hermite collapse metadata & workspace sizing */
    int32_t  n_sc_centers;
    double  *sc_center_xyz; /* [n_sc_centers * 3] */
    int32_t *sc_max_mc;     /* [n_sc_centers] max L for Coulomb/Gaunt ic on center */
    int32_t *sc_max_lls;    /* [n_sc_centers] max L_ls for Breit ik on center (-1 if none) */
    int32_t  max_ls_ayz_pairs;
    double   E_dimless[13][13];
    uint16_t tuv_lut[15][15][15];

    /* Surviving shell-pair engine */
    qtaim_4c_sp_pair *sp_pairs;
    size_t n_sp_pairs;
    qtaim_4c_prim_pair *prim_pairs;
    size_t n_prim_pairs;
    double *e_tab;
    double *h_coul_tab;
    double *h_jx_tab;
    double *h_jy_tab;
    double *h_jz_tab;
    double  mol_hc_cap;
    double  mol_hg_cap;
} qtaim_4c_iqa_engine;

static void qtaim_4c_iqa_engine_free(qtaim_4c_iqa_engine *eng)
{
    if (!eng) return;
    free(eng->sh_act_off);
    free(eng->sh_act_prims);
    free(eng->prim_act_id);
    free(eng->c_act_re);
    free(eng->c_act_im);
    free(eng->d_dense_re);
    free(eng->d_dense_im);
    free(eng->prim_k2_id);
    free(eng->c_k2_pack);
    free(eng->c_k2_xpack);
    free(eng->prim_ck2_l2);
    free(eng->sh_ck2_comp);
    free(eng->sh_ck2_l2);
    free(eng->k2_nz);
    free(eng->sc_center_xyz);
    free(eng->sc_max_mc);
    free(eng->sc_max_lls);
    free(eng->sp_pairs);
    free(eng->prim_pairs);
    free(eng->e_tab);
    free(eng->h_coul_tab);
    free(eng->h_jx_tab);
    free(eng->h_jy_tab);
    free(eng->h_jz_tab);
    memset(eng, 0, sizeof(*eng));
}

static size_t qtaim_4c_iqa_e1d_stride(int32_t la, int32_t lb)
{
    return (size_t)(la + 1) * (size_t)(lb + 1) * (size_t)(la + lb + 1);
}

static void qtaim_4c_iqa_pack_1d(double E[7][7][14], int32_t la, int32_t lb, double *dst)
{
    int32_t nt = la + lb + 1;
    for (int32_t i = 0; i <= la; ++i) {
        for (int32_t j = 0; j <= lb; ++j) {
            for (int32_t t = 0; t < nt; ++t) {
                dst[((size_t)i * (size_t)(lb + 1) + (size_t)j) * (size_t)nt + (size_t)t] = E[i][j][t];
            }
        }
    }
}

static inline double qtaim_4c_iqa_e1d(const double *tab, int32_t lb, int32_t nt, int32_t i, int32_t j, int32_t t)
{
    return tab[((size_t)i * (size_t)(lb + 1) + (size_t)j) * (size_t)nt + (size_t)t];
}

static int qtaim_4c_sp_pair_cmp(const void *pa, const void *pb)
{
    const qtaim_4c_sp_pair *a = (const qtaim_4c_sp_pair *)pa;
    const qtaim_4c_sp_pair *b = (const qtaim_4c_sp_pair *)pb;
    int32_t ka = (a->sc_center_idx >= 0) ? a->sc_center_idx : INT32_MAX;
    int32_t kb = (b->sc_center_idx >= 0) ? b->sc_center_idx : INT32_MAX;
    if (ka != kb) return (ka < kb) ? -1 : 1;
    if (a->p != b->p) return (a->p > b->p) ? -1 : 1;
    if (a->sa != b->sa) return (a->sa < b->sa) ? -1 : 1;
    if (a->sb != b->sb) return (a->sb < b->sb) ? -1 : 1;
    return 0;
}

static int32_t qtaim_4c_iqa_engine_build(
    const qtaim_wfx_4c_density *d, uint32_t flags, qtaim_4c_iqa_engine *eng)
{
    memset(eng, 0, sizeof(*eng));
    eng->E_dimless[0][0] = 1.0;
    for (int32_t n = 0; n < QTAIM_4C_IQA_SC_MAXL; ++n) {
        for (int32_t t = 0; t <= n; ++t) {
            double v = eng->E_dimless[n][t];
            if (v == 0.0) continue;
            eng->E_dimless[n + 1][t + 1] += v;
            if (t > 0) eng->E_dimless[n + 1][t - 1] += (double)t * v;
        }
    }
    for (int32_t t = 0; t < 15; ++t) {
        for (int32_t u = 0; u < 15; ++u) {
            for (int32_t v = 0; v < 15; ++v) {
                eng->tuv_lut[t][u][v] = (t + u + v <= 14) ? (uint16_t)qtaim_tuv_idx(t, u, v) : 0u;
            }
        }
    }
    eng->d = d;
    eng->flags = flags;
    eng->need_coul = (flags & QTAIM_4C_IQA_COULOMB) != 0u;
    eng->need_breit = (flags & QTAIM_4C_IQA_BREIT) != 0u;
    eng->need_gaunt = ((flags & QTAIM_4C_IQA_GAUNT) != 0u) || eng->need_breit;
    eng->need_aom = (flags & QTAIM_4C_IQA_AOM) != 0u;

    const int32_t n_shells = d->n_shells;
    const int32_t n_prims = d->n_prims;
    const int32_t n_act = d->n_active_spinors;
    eng->n_shells = n_shells;

    eng->sh_act_off = (int32_t *)calloc((size_t)n_shells + 1u, sizeof(int32_t));
    eng->prim_act_id = (int32_t *)malloc((size_t)n_prims * sizeof(int32_t));
    if (!eng->sh_act_off || !eng->prim_act_id) {
        qtaim_4c_iqa_engine_free(eng);
        return QTAIM_ERR_NOMEM;
    }

    int32_t n_act_prims = 0;
    for (int32_t sh = 0; sh < n_shells; ++sh) {
        eng->sh_act_off[sh] = n_act_prims;
        size_t sb = d->shell_off[sh], se = d->shell_off[sh + 1];
        for (size_t mu = sb; mu < se; ++mu) {
            if (d->nz_c_off[2u * mu] < d->nz_c_off[2u * mu + 2u]) {
                eng->prim_act_id[mu] = n_act_prims++;
            } else {
                eng->prim_act_id[mu] = -1;
            }
        }
    }
    eng->sh_act_off[n_shells] = n_act_prims;
    eng->n_act_prims = n_act_prims;
    eng->sh_act_prims = (int32_t *)malloc((n_act_prims > 0 ? (size_t)n_act_prims : 1u) * sizeof(int32_t));
    if (!eng->sh_act_prims) { qtaim_4c_iqa_engine_free(eng); return QTAIM_ERR_NOMEM; }
    for (int32_t mu = 0; mu < n_prims; ++mu) {
        if (eng->prim_act_id[mu] >= 0) eng->sh_act_prims[eng->prim_act_id[mu]] = mu;
    }

    if (n_act <= 0 || n_act_prims <= 0) return QTAIM_OK;

    const size_t n2 = (size_t)n_act * (size_t)n_act;
    const size_t c_span = (size_t)n_act_prims * 2u * (size_t)n_act;
    eng->d_dense_re = (double *)calloc(n2, sizeof(double));
    eng->d_dense_im = (double *)calloc(n2, sizeof(double));
    eng->c_act_re = (double *)calloc(c_span, sizeof(double));
    eng->c_act_im = (double *)calloc(c_span, sizeof(double));
    double *f_re = (double *)calloc(c_span, sizeof(double));
    double *f_im = (double *)calloc(c_span, sizeof(double));
    if (!eng->d_dense_re || !eng->d_dense_im || !eng->c_act_re || !eng->c_act_im || !f_re || !f_im) {
        free(f_re); free(f_im);
        qtaim_4c_iqa_engine_free(eng);
        return QTAIM_ERR_NOMEM;
    }
    for (size_t k = 0; k < d->n_nz; ++k) {
        size_t idx = (size_t)d->nz_ai_p[k] * (size_t)n_act + (size_t)d->nz_ai_q[k];
        eng->d_dense_re[idx] = d->nz_re[k];
        eng->d_dense_im[idx] = d->nz_im[k];
    }
    for (int32_t ap = 0; ap < n_act_prims; ++ap) {
        int32_t mu = eng->sh_act_prims[ap];
        for (int32_t sp = 0; sp < 2; ++sp) {
            size_t ch = (size_t)mu * 2u + (size_t)sp;
            size_t row = ((size_t)ap * 2u + (size_t)sp) * (size_t)n_act;
            for (size_t m = d->nz_c_off[ch]; m < d->nz_c_off[ch + 1u]; ++m) {
                int32_t ai = d->nz_c_ai[m];
                eng->c_act_re[row + (size_t)ai] = d->nz_c_re[m];
                eng->c_act_im[row + (size_t)ai] = d->nz_c_im[m];
            }
            /* f_{mu,sp,q} = sum_p conj(C_{mu,sp,p}) * D_{pq} */
            for (size_t k = 0; k < d->n_nz; ++k) {
                int32_t p = d->nz_ai_p[k], q = d->nz_ai_q[k];
                double cr = eng->c_act_re[row + (size_t)p], ci = eng->c_act_im[row + (size_t)p];
                if (cr == 0.0 && ci == 0.0) continue;
                double dr = d->nz_re[k], di = d->nz_im[k];
                f_re[row + (size_t)q] += cr * dr + ci * di;
                f_im[row + (size_t)q] += cr * di - ci * dr;
            }
        }
    }

    if (d->has_active_2rdm && d->n_k2_act > 0 && d->k2_act_spinors && d->k2_cum_re) {
        int32_t nk = d->n_k2_act;
        eng->n_k2_act = nk;
        eng->prim_k2_id = (int32_t *)malloc((size_t)n_prims * sizeof(int32_t));
        int32_t *ai_to_k2 = (int32_t *)malloc((size_t)n_act * sizeof(int32_t));
        if (!eng->prim_k2_id || !ai_to_k2) {
            free(ai_to_k2); free(f_re); free(f_im);
            qtaim_4c_iqa_engine_free(eng);
            return QTAIM_ERR_NOMEM;
        }
        for (int32_t ai = 0; ai < n_act; ++ai) ai_to_k2[ai] = -1;
        for (int32_t u = 0; u < nk; ++u) ai_to_k2[d->k2_act_spinors[u]] = u;

        int32_t nk_prims = 0;
        for (int32_t mu = 0; mu < n_prims; ++mu) {
            int k2_hit = 0;
            for (int32_t sp = 0; sp < 2 && !k2_hit; ++sp) {
                size_t ch = (size_t)mu * 2u + (size_t)sp;
                for (size_t m = d->nz_c_off[ch]; m < d->nz_c_off[ch + 1u]; ++m) {
                    if (ai_to_k2[d->nz_c_ai[m]] >= 0) { k2_hit = 1; break; }
                }
            }
            eng->prim_k2_id[mu] = k2_hit ? nk_prims++ : -1;
        }
        eng->n_k2_prims = nk_prims;
        eng->sh_ck2_comp = (double *)calloc((size_t)n_shells * 2u, sizeof(double));
        eng->sh_ck2_l2   = (double *)calloc((size_t)n_shells * 2u, sizeof(double));
        if (!eng->sh_ck2_comp || !eng->sh_ck2_l2) {
            free(ai_to_k2); free(f_re); free(f_im);
            qtaim_4c_iqa_engine_free(eng);
            return QTAIM_ERR_NOMEM;
        }
        if (nk_prims > 0) {
            size_t k2_span = (size_t)nk_prims * 4u * (size_t)nk;
            eng->c_k2_pack = (double *)calloc(k2_span, sizeof(double));
            eng->prim_ck2_l2 = (double *)calloc((size_t)nk_prims, sizeof(double));
            if (eng->need_breit) {
                eng->c_k2_xpack = (double *)calloc(k2_span, sizeof(double));
            }
            if (!eng->c_k2_pack || !eng->prim_ck2_l2 || (eng->need_breit && !eng->c_k2_xpack)) {
                free(ai_to_k2); free(f_re); free(f_im);
                qtaim_4c_iqa_engine_free(eng);
                return QTAIM_ERR_NOMEM;
            }
            for (int32_t mu = 0; mu < n_prims; ++mu) {
                int32_t kp = eng->prim_k2_id[mu];
                if (kp < 0) continue;
                double *pack = eng->c_k2_pack + (size_t)kp * 4u * (size_t)nk;
                for (int32_t sp = 0; sp < 2; ++sp) {
                    size_t ch = (size_t)mu * 2u + (size_t)sp;
                    double *dst_r = pack + (size_t)(sp * 2) * (size_t)nk;
                    double *dst_i = dst_r + (size_t)nk;
                    for (size_t m = d->nz_c_off[ch]; m < d->nz_c_off[ch + 1u]; ++m) {
                        int32_t ku = ai_to_k2[d->nz_c_ai[m]];
                        if (ku >= 0) {
                            dst_r[ku] = d->nz_c_re[m];
                            dst_i[ku] = d->nz_c_im[m];
                        }
                    }
                }
                double n2 = 0.0;
                for (int32_t j = 0; j < 4 * nk; ++j) n2 += pack[j] * pack[j];
                eng->prim_ck2_l2[kp] = sqrt(n2);
                if (eng->c_k2_xpack) {
                    double *xpk = eng->c_k2_xpack + (size_t)kp * 4u * (size_t)nk;
                    for (int32_t x = 0; x < nk; ++x) {
                        xpk[(size_t)x * 4u + 0u] = pack[0u * (size_t)nk + (size_t)x];
                        xpk[(size_t)x * 4u + 1u] = pack[1u * (size_t)nk + (size_t)x];
                        xpk[(size_t)x * 4u + 2u] = pack[2u * (size_t)nk + (size_t)x];
                        xpk[(size_t)x * 4u + 3u] = pack[3u * (size_t)nk + (size_t)x];
                    }
                }
            }
            for (int32_t sh = 0; sh < n_shells; ++sh) {
                double smax[2] = {0.0, 0.0};
                double sl2[2] = {0.0, 0.0};
                for (int32_t ia = eng->sh_act_off[sh]; ia < eng->sh_act_off[sh + 1]; ++ia) {
                    int32_t mu = eng->sh_act_prims[ia];
                    int32_t kp = eng->prim_k2_id[mu];
                    if (kp < 0) continue;
                    int32_t cb = d->prim_comp_base[mu] ? 1 : 0;
                    if (eng->prim_ck2_l2[kp] > sl2[cb]) sl2[cb] = eng->prim_ck2_l2[kp];
                    const double *pack = eng->c_k2_pack + (size_t)kp * 4u * (size_t)nk;
                    for (int32_t sp = 0; sp < 2; ++sp) {
                        const double *pr = pack + (size_t)(sp * 2) * (size_t)nk;
                        const double *pi = pr + (size_t)nk;
                        for (int32_t ku = 0; ku < nk; ++ku) {
                            double v = fabs(pr[ku]) + fabs(pi[ku]);
                            if (v > smax[cb]) smax[cb] = v;
                        }
                    }
                }
                eng->sh_ck2_comp[2 * sh + 0] = smax[0];
                eng->sh_ck2_comp[2 * sh + 1] = smax[1];
                eng->sh_ck2_l2[2 * sh + 0]   = sl2[0];
                eng->sh_ck2_l2[2 * sh + 1]   = sl2[1];
            }
        }
        free(ai_to_k2);

        size_t nk4 = (size_t)nk * (size_t)nk * (size_t)nk * (size_t)nk;
        size_t nz_k2 = 0;
        for (size_t idx = 0; idx < nk4; ++idx) {
            if (d->k2_cum_re[idx] != 0.0 || d->k2_cum_im[idx] != 0.0) ++nz_k2;
        }
        eng->n_k2_nz = nz_k2;
        if (nz_k2 > 0) {
            eng->k2_nz = (qtaim_4c_k2_nz *)malloc(nz_k2 * sizeof(qtaim_4c_k2_nz));
            if (!eng->k2_nz) { free(f_re); free(f_im); qtaim_4c_iqa_engine_free(eng); return QTAIM_ERR_NOMEM; }
            size_t pos = 0, sk = (size_t)nk;
            for (int32_t u = 0; u < nk; ++u) {
                for (int32_t v = 0; v < nk; ++v) {
                    for (int32_t x = 0; x < nk; ++x) {
                        for (int32_t y = 0; y < nk; ++y) {
                            size_t idx = (((size_t)u * sk + (size_t)v) * sk + (size_t)x) * sk + (size_t)y;
                            double lr = d->k2_cum_re[idx], li = d->k2_cum_im[idx];
                            if (lr != 0.0 || li != 0.0) {
                                eng->k2_nz[pos].u = (uint16_t)u;
                                eng->k2_nz[pos].v = (uint16_t)v;
                                eng->k2_nz[pos].x = (uint16_t)x;
                                eng->k2_nz[pos].y = (uint16_t)y;
                                eng->k2_nz[pos].lr = lr;
                                eng->k2_nz[pos].li = li;
                                ++pos;
                            }
                        }
                    }
                }
            }
        }
    }

    /* Count surviving shell pairs and buffer sizes cleanly. */
    size_t n_sp = 0, n_pp = 0, total_e = 0, total_h = 0;
    for (int32_t sa = 0; sa < n_shells; ++sa) {
        if (eng->sh_act_off[sa] == eng->sh_act_off[sa + 1]) continue;
        const qtaim_prim_term *ta = &d->terms[eng->sh_act_prims[eng->sh_act_off[sa]]];
        for (int32_t sb = sa; sb < n_shells; ++sb) {
            if (eng->sh_act_off[sb] == eng->sh_act_off[sb + 1]) continue;
            const qtaim_prim_term *tb = &d->terms[eng->sh_act_prims[eng->sh_act_off[sb]]];
            double p = ta->alpha + tb->alpha;
            double mu_ab = (ta->alpha * tb->alpha) / p;
            double dx = ta->center[0] - tb->center[0];
            double dy = ta->center[1] - tb->center[1];
            double dz = ta->center[2] - tb->center[2];
            double r2 = dx * dx + dy * dy + dz * dz;
            if (mu_ab * r2 > QTAIM_4C_IQA_SCREEN_EXP) continue;

            int32_t max_la[3] = {0, 0, 0}, max_lb[3] = {0, 0, 0};
            uint32_t pp_here = 0;
            int32_t l_pair = 0;
            for (int32_t ia = eng->sh_act_off[sa]; ia < eng->sh_act_off[sa + 1]; ++ia) {
                int32_t mu = eng->sh_act_prims[ia];
                const qtaim_prim_term *ma = &d->terms[mu];
                int32_t ca = (int32_t)d->prim_comp_base[mu];
                int32_t la = ma->exp_xyz[0] + ma->exp_xyz[1] + ma->exp_xyz[2];
                for (int32_t ib = eng->sh_act_off[sb]; ib < eng->sh_act_off[sb + 1]; ++ib) {
                    int32_t nu = eng->sh_act_prims[ib];
                    const qtaim_prim_term *mb = &d->terms[nu];
                    int32_t cb = (int32_t)d->prim_comp_base[nu];
                    int is_ls = (ca != cb);
                    if ((is_ls && !eng->need_gaunt) || (!is_ls && !eng->need_coul)) continue;
                    int32_t lb = mb->exp_xyz[0] + mb->exp_xyz[1] + mb->exp_xyz[2];
                    if (la + lb > l_pair) l_pair = la + lb;
                    for (int32_t ax = 0; ax < 3; ++ax) {
                        if (ma->exp_xyz[ax] > max_la[ax]) max_la[ax] = ma->exp_xyz[ax];
                        if (mb->exp_xyz[ax] > max_lb[ax]) max_lb[ax] = mb->exp_xyz[ax];
                    }
                    ++pp_here;
                }
            }
            if (pp_here == 0) continue;
            size_t n_tuv = (size_t)qtaim_tuv_idx(l_pair + 1, 0, 0);
            ++n_sp;
            n_pp += (size_t)pp_here;
            total_h += n_tuv;
            total_e += qtaim_4c_iqa_e1d_stride(max_la[0], max_lb[0]) +
                       qtaim_4c_iqa_e1d_stride(max_la[1], max_lb[1]) +
                       qtaim_4c_iqa_e1d_stride(max_la[2], max_lb[2]);
        }
    }

    eng->n_sp_pairs = n_sp;
    eng->n_prim_pairs = n_pp;
    if (n_sp == 0) { free(f_re); free(f_im); return QTAIM_OK; }

    eng->sp_pairs = (qtaim_4c_sp_pair *)calloc(n_sp, sizeof(qtaim_4c_sp_pair));
    eng->prim_pairs = (qtaim_4c_prim_pair *)malloc(n_pp * sizeof(qtaim_4c_prim_pair));
    eng->e_tab = (double *)malloc(total_e * sizeof(double));
    eng->h_coul_tab = eng->need_coul ? (double *)calloc(total_h, sizeof(double)) : NULL;
    eng->h_jx_tab = eng->need_gaunt ? (double *)calloc(total_h, sizeof(double)) : NULL;
    eng->h_jy_tab = eng->need_gaunt ? (double *)calloc(total_h, sizeof(double)) : NULL;
    eng->h_jz_tab = eng->need_gaunt ? (double *)calloc(total_h, sizeof(double)) : NULL;
    eng->sc_center_xyz = (double *)malloc((size_t)(n_shells > 0 ? n_shells : 1) * 3u * sizeof(double));
    eng->sc_max_mc = (int32_t *)malloc((size_t)(n_shells > 0 ? n_shells : 1) * sizeof(int32_t));
    eng->sc_max_lls = (int32_t *)malloc((size_t)(n_shells > 0 ? n_shells : 1) * sizeof(int32_t));
    if (!eng->sp_pairs || !eng->prim_pairs || !eng->e_tab ||
        !eng->sc_center_xyz || !eng->sc_max_mc || !eng->sc_max_lls ||
        (eng->need_coul && !eng->h_coul_tab) ||
        (eng->need_gaunt && (!eng->h_jx_tab || !eng->h_jy_tab || !eng->h_jz_tab))) {
        free(f_re); free(f_im);
        qtaim_4c_iqa_engine_free(eng);
        return QTAIM_ERR_NOMEM;
    }

    size_t sp_idx = 0, pp_pos = 0, e_pos = 0, h_pos = 0;
    double Ex[7][7][14], Ey[7][7][14], Ez[7][7][14];
    for (int32_t sa = 0; sa < n_shells; ++sa) {
        if (eng->sh_act_off[sa] == eng->sh_act_off[sa + 1]) continue;
        const qtaim_prim_term *ta = &d->terms[eng->sh_act_prims[eng->sh_act_off[sa]]];
        for (int32_t sb = sa; sb < n_shells; ++sb) {
            if (eng->sh_act_off[sb] == eng->sh_act_off[sb + 1]) continue;
            const qtaim_prim_term *tb = &d->terms[eng->sh_act_prims[eng->sh_act_off[sb]]];
            double p = ta->alpha + tb->alpha;
            double mu_ab = (ta->alpha * tb->alpha) / p;
            double dx = ta->center[0] - tb->center[0];
            double dy = ta->center[1] - tb->center[1];
            double dz = ta->center[2] - tb->center[2];
            double r2 = dx * dx + dy * dy + dz * dz;
            if (mu_ab * r2 > QTAIM_4C_IQA_SCREEN_EXP) continue;

            int32_t max_la[3] = {0, 0, 0}, max_lb[3] = {0, 0, 0};
            int32_t max_c_la[3] = {0, 0, 0}, max_c_lb[3] = {0, 0, 0};
            int32_t max_ls_la[3] = {0, 0, 0}, max_ls_lb[3] = {0, 0, 0};
            int32_t has_coul = 0, has_gaunt = 0, l_pair = 0, l_c = 0, l_ls = 0;
            uint64_t mask_ayz_ll = 0, mask_byz_ll = 0;
            uint64_t mask_ayz_ss = 0, mask_byz_ss = 0;
            uint64_t mask_ayz_ls = 0, mask_byz_ls = 0;
            uint8_t mask_lza_ll = 0, mask_lzb_ll = 0;
            uint8_t mask_lza_ss = 0, mask_lzb_ss = 0;
            uint8_t mask_lza_ls = 0, mask_lzb_ls = 0;
            uint32_t n_ll = 0, n_ss = 0, n_ls = 0;
            size_t pp_start = pp_pos;
            for (int grp = 0; grp < 3; ++grp) {
                for (int32_t ia = eng->sh_act_off[sa]; ia < eng->sh_act_off[sa + 1]; ++ia) {
                    int32_t mu = eng->sh_act_prims[ia];
                    const qtaim_prim_term *ma = &d->terms[mu];
                    int32_t ca = (int32_t)d->prim_comp_base[mu];
                    int32_t la = ma->exp_xyz[0] + ma->exp_xyz[1] + ma->exp_xyz[2];
                    for (int32_t ib = eng->sh_act_off[sb]; ib < eng->sh_act_off[sb + 1]; ++ib) {
                        int32_t nu = eng->sh_act_prims[ib];
                        const qtaim_prim_term *mb = &d->terms[nu];
                        int32_t cb = (int32_t)d->prim_comp_base[nu];
                        int is_ls = (ca != cb);
                        if ((is_ls && !eng->need_gaunt) || (!is_ls && !eng->need_coul)) continue;
                        int want_grp = is_ls ? 2 : (ca == 0 ? 0 : 1);
                        if (want_grp != grp) continue;
                        if (is_ls) has_gaunt = 1; else has_coul = 1;
                        int32_t lb = mb->exp_xyz[0] + mb->exp_xyz[1] + mb->exp_xyz[2];
                        if (la + lb > l_pair) l_pair = la + lb;
                        for (int32_t ax = 0; ax < 3; ++ax) {
                            if (ma->exp_xyz[ax] > max_la[ax]) max_la[ax] = ma->exp_xyz[ax];
                            if (mb->exp_xyz[ax] > max_lb[ax]) max_lb[ax] = mb->exp_xyz[ax];
                        }
                        if (grp == 2) {
                            ++n_ls;
                            if (la + lb > l_ls) l_ls = la + lb;
                            for (int32_t ax = 0; ax < 3; ++ax) {
                                if (ma->exp_xyz[ax] > max_ls_la[ax]) max_ls_la[ax] = ma->exp_xyz[ax];
                                if (mb->exp_xyz[ax] > max_ls_lb[ax]) max_ls_lb[ax] = mb->exp_xyz[ax];
                            }
                            if (ma->exp_xyz[1] < 7 && ma->exp_xyz[2] < 7)
                                mask_ayz_ls |= (UINT64_C(1) << (ma->exp_xyz[1] * 7 + ma->exp_xyz[2]));
                            if (mb->exp_xyz[1] < 7 && mb->exp_xyz[2] < 7)
                                mask_byz_ls |= (UINT64_C(1) << (mb->exp_xyz[1] * 7 + mb->exp_xyz[2]));
                            if (ma->exp_xyz[2] < 8) mask_lza_ls |= (uint8_t)(1u << ma->exp_xyz[2]);
                            if (mb->exp_xyz[2] < 8) mask_lzb_ls |= (uint8_t)(1u << mb->exp_xyz[2]);
                        } else {
                            if (la + lb > l_c) l_c = la + lb;
                            for (int32_t ax = 0; ax < 3; ++ax) {
                                if (ma->exp_xyz[ax] > max_c_la[ax]) max_c_la[ax] = ma->exp_xyz[ax];
                                if (mb->exp_xyz[ax] > max_c_lb[ax]) max_c_lb[ax] = mb->exp_xyz[ax];
                            }
                            if (grp == 0) {
                                ++n_ll;
                                if (ma->exp_xyz[1] < 7 && ma->exp_xyz[2] < 7)
                                    mask_ayz_ll |= (UINT64_C(1) << (ma->exp_xyz[1] * 7 + ma->exp_xyz[2]));
                                if (mb->exp_xyz[1] < 7 && mb->exp_xyz[2] < 7)
                                    mask_byz_ll |= (UINT64_C(1) << (mb->exp_xyz[1] * 7 + mb->exp_xyz[2]));
                                if (ma->exp_xyz[2] < 8) mask_lza_ll |= (uint8_t)(1u << ma->exp_xyz[2]);
                                if (mb->exp_xyz[2] < 8) mask_lzb_ll |= (uint8_t)(1u << mb->exp_xyz[2]);
                            } else {
                                ++n_ss;
                                if (ma->exp_xyz[1] < 7 && ma->exp_xyz[2] < 7)
                                    mask_ayz_ss |= (UINT64_C(1) << (ma->exp_xyz[1] * 7 + ma->exp_xyz[2]));
                                if (mb->exp_xyz[1] < 7 && mb->exp_xyz[2] < 7)
                                    mask_byz_ss |= (UINT64_C(1) << (mb->exp_xyz[1] * 7 + mb->exp_xyz[2]));
                                if (ma->exp_xyz[2] < 8) mask_lza_ss |= (uint8_t)(1u << ma->exp_xyz[2]);
                                if (mb->exp_xyz[2] < 8) mask_lzb_ss |= (uint8_t)(1u << mb->exp_xyz[2]);
                            }
                        }
                        qtaim_4c_prim_pair *pp = &eng->prim_pairs[pp_pos++];
                        pp->mu = mu; pp->nu = nu;
                        pp->ap = eng->prim_act_id[mu]; pp->bp = eng->prim_act_id[nu];
                        pp->kap = eng->prim_k2_id ? eng->prim_k2_id[mu] : -1;
                        pp->kbp = eng->prim_k2_id ? eng->prim_k2_id[nu] : -1;
                        pp->lxa = (uint8_t)ma->exp_xyz[0]; pp->lya = (uint8_t)ma->exp_xyz[1]; pp->lza = (uint8_t)ma->exp_xyz[2];
                        pp->lxb = (uint8_t)mb->exp_xyz[0]; pp->lyb = (uint8_t)mb->exp_xyz[1]; pp->lzb = (uint8_t)mb->exp_xyz[2];
                        pp->is_ls = (uint8_t)is_ls;
                        pp->is_k2 = (eng->prim_k2_id && eng->prim_k2_id[mu] >= 0 && eng->prim_k2_id[nu] >= 0) ? 1u : 0u;
                        {
                            int32_t nx = (int32_t)pp->lxa + (int32_t)pp->lxb;
                            int32_t ny = (int32_t)pp->lya + (int32_t)pp->lyb;
                            int32_t nz = (int32_t)pp->lza + (int32_t)pp->lzb;
                            pp->n_idx = (nx + ny + nz <= QTAIM_4C_IQA_SC_MAXL)
                                            ? (uint16_t)qtaim_tuv_idx(nx, ny, nz) : 0u;
                            pp->n_m_base = (uint8_t)(((nx + 1) >> 1) + ((ny + 1) >> 1) + ((nz + 1) >> 1));
                            pp->n_m_max  = (uint8_t)((nx >> 1) + (ny >> 1) + (nz >> 1));
                        }
                    }
                }
            }
            if (pp_pos == pp_start) continue;

            double kab = (r2 == 0.0) ? 1.0 : exp(-mu_ab * r2);
            double Px = (r2 == 0.0) ? ta->center[0] : ((ta->alpha * ta->center[0] + tb->alpha * tb->center[0]) / p);
            double Py = (r2 == 0.0) ? ta->center[1] : ((ta->alpha * ta->center[1] + tb->alpha * tb->center[1]) / p);
            double Pz = (r2 == 0.0) ? ta->center[2] : ((ta->alpha * ta->center[2] + tb->alpha * tb->center[2]) / p);
            qtaim_md_1d_gen(max_la[0], max_lb[0], p, Px - ta->center[0], Px - tb->center[0], kab, Ex);
            qtaim_md_1d_gen(max_la[1], max_lb[1], p, Py - ta->center[1], Py - tb->center[1], 1.0, Ey);
            qtaim_md_1d_gen(max_la[2], max_lb[2], p, Pz - ta->center[2], Pz - tb->center[2], 1.0, Ez);

            int32_t n_tuv = qtaim_tuv_idx(l_pair + 1, 0, 0);
            double sym_mult = (sa == sb) ? 1.0 : 2.0;

            qtaim_4c_sp_pair *sp = &eng->sp_pairs[sp_idx++];
            sp->sa = sa; sp->sb = sb;
            sp->L_pair = l_pair; sp->L_c = l_c; sp->L_ls = l_ls; sp->n_tuv = n_tuv;
            sp->has_coul = has_coul; sp->has_gaunt = has_gaunt;
            sp->has_ll = n_ll > 0u; sp->has_ss = n_ss > 0u; sp->has_ls = n_ls > 0u;
            sp->p = p; sp->P[0] = Px; sp->P[1] = Py; sp->P[2] = Pz;
            sp->inv_p32 = pow(QTAIM_PI / p, 1.5);
            sp->inv_2p  = 0.5 / p;
            sp->sym_mult = sym_mult;
            sp->sc_center_idx = -1;
            if (r2 == 0.0 && l_pair <= QTAIM_4C_IQA_SC_MAXL) {
                int32_t c_found = -1;
                for (int32_t c = 0; c < eng->n_sc_centers; ++c) {
                    const double *cc = eng->sc_center_xyz + (size_t)c * 3u;
                    if (cc[0] == Px && cc[1] == Py && cc[2] == Pz) { c_found = c; break; }
                }
                if (c_found < 0) {
                    c_found = eng->n_sc_centers++;
                    eng->sc_center_xyz[(size_t)c_found * 3u + 0u] = Px;
                    eng->sc_center_xyz[(size_t)c_found * 3u + 1u] = Py;
                    eng->sc_center_xyz[(size_t)c_found * 3u + 2u] = Pz;
                    eng->sc_max_mc[c_found] = 0;
                    eng->sc_max_lls[c_found] = -1;
                }
                sp->sc_center_idx = c_found;
                int32_t l_mc = l_c > l_ls ? l_c : l_ls;
                if (l_mc > eng->sc_max_mc[c_found]) eng->sc_max_mc[c_found] = l_mc;
                if (has_gaunt && l_ls > eng->sc_max_lls[c_found]) eng->sc_max_lls[c_found] = l_ls;
            }
            if (n_ls > 0u && l_pair <= 12 &&
                max_la[0] <= 6 && max_la[1] <= 6 && max_la[2] <= 6 &&
                max_lb[0] <= 6 && max_lb[1] <= 6 && max_lb[2] <= 6) {
                int32_t na_ls = 0, nb_ls = 0;
                for (uint64_t m = mask_ayz_ls; m; m &= (m - UINT64_C(1))) ++na_ls;
                for (uint64_t m = mask_byz_ls; m; m &= (m - UINT64_C(1))) ++nb_ls;
                if (na_ls * nb_ls > eng->max_ls_ayz_pairs) eng->max_ls_ayz_pairs = na_ls * nb_ls;
            }
            memcpy(sp->max_la, max_la, sizeof(max_la));
            memcpy(sp->max_lb, max_lb, sizeof(max_lb));
            memcpy(sp->max_c_la, max_c_la, sizeof(max_c_la));
            memcpy(sp->max_c_lb, max_c_lb, sizeof(max_c_lb));
            memcpy(sp->max_ls_la, max_ls_la, sizeof(max_ls_la));
            memcpy(sp->max_ls_lb, max_ls_lb, sizeof(max_ls_lb));
            sp->mask_ayz_ll = mask_ayz_ll; sp->mask_byz_ll = mask_byz_ll;
            sp->mask_ayz_ss = mask_ayz_ss; sp->mask_byz_ss = mask_byz_ss;
            sp->mask_ayz_ls = mask_ayz_ls; sp->mask_byz_ls = mask_byz_ls;
            sp->mask_lza_ll = mask_lza_ll; sp->mask_lzb_ll = mask_lzb_ll;
            sp->mask_lza_ss = mask_lza_ss; sp->mask_lzb_ss = mask_lzb_ss;
            sp->mask_lza_ls = mask_lza_ls; sp->mask_lzb_ls = mask_lzb_ls;
            sp->e_off = e_pos;
            sp->h_off = h_pos;
            sp->prim_pair_off = pp_start;
            sp->n_pp_ll = n_ll; sp->n_pp_ss = n_ss; sp->n_pp_ls = n_ls;
            sp->n_prim_pairs = (uint32_t)(pp_pos - pp_start);

            /* Tight per-primitive degree-wise L1 bounds: max_{pp} sum_{t+u+v=deg} |Ex[t] Ey[u] Ez[v]| */
            memset(sp->e_deg_c, 0, sizeof(sp->e_deg_c));
            memset(sp->e_deg_ls, 0, sizeof(sp->e_deg_ls));
            for (size_t k = pp_start; k < pp_pos; ++k) {
                const qtaim_4c_prim_pair *pp = &eng->prim_pairs[k];
                double *ed = pp->is_ls ? sp->e_deg_ls : sp->e_deg_c;
                double pp_d[QTAIM_MAX_LPAIR + 1] = {0};
                const int32_t tmax = (int32_t)pp->lxa + (int32_t)pp->lxb;
                const int32_t umax = (int32_t)pp->lya + (int32_t)pp->lyb;
                const int32_t vmax = (int32_t)pp->lza + (int32_t)pp->lzb;
                for (int32_t t = 0; t <= tmax; ++t) {
                    const double ax = fabs(Ex[pp->lxa][pp->lxb][t]);
                    if (ax == 0.0) continue;
                    for (int32_t u = 0; u <= umax; ++u) {
                        const double axy = ax * fabs(Ey[pp->lya][pp->lyb][u]);
                        if (axy == 0.0) continue;
                        for (int32_t v = 0; v <= vmax; ++v) {
                            int32_t deg = t + u + v;
                            if (deg <= QTAIM_MAX_LPAIR) pp_d[deg] += axy * fabs(Ez[pp->lza][pp->lzb][v]);
                        }
                    }
                }
                int32_t dmax = tmax + umax + vmax;
                if (dmax > QTAIM_MAX_LPAIR) dmax = QTAIM_MAX_LPAIR;
                for (int32_t deg = 0; deg <= dmax; ++deg) {
                    if (pp_d[deg] > ed[deg]) ed[deg] = pp_d[deg];
                }
            }

            size_t sx = qtaim_4c_iqa_e1d_stride(max_la[0], max_lb[0]);
            size_t sy = qtaim_4c_iqa_e1d_stride(max_la[1], max_lb[1]);
            size_t sz = qtaim_4c_iqa_e1d_stride(max_la[2], max_lb[2]);
            qtaim_4c_iqa_pack_1d(Ex, max_la[0], max_lb[0], eng->e_tab + e_pos);
            qtaim_4c_iqa_pack_1d(Ey, max_la[1], max_lb[1], eng->e_tab + e_pos + sx);
            qtaim_4c_iqa_pack_1d(Ez, max_la[2], max_lb[2], eng->e_tab + e_pos + sx + sy);
            e_pos += sx + sy + sz;

            /* Build Hartree Hermite densities H_coul and H_j[0..2] */
            for (size_t k = pp_start; k < pp_pos; ++k) {
                const qtaim_4c_prim_pair *pp = &eng->prim_pairs[k];
                int32_t ap = eng->prim_act_id[pp->mu], bp = eng->prim_act_id[pp->nu];
                const double *fr0 = f_re + ((size_t)ap * 2u + 0u) * (size_t)n_act;
                const double *fi0 = f_im + ((size_t)ap * 2u + 0u) * (size_t)n_act;
                const double *fr1 = f_re + ((size_t)ap * 2u + 1u) * (size_t)n_act;
                const double *fi1 = f_im + ((size_t)ap * 2u + 1u) * (size_t)n_act;
                const double *cr0 = eng->c_act_re + ((size_t)bp * 2u + 0u) * (size_t)n_act;
                const double *ci0 = eng->c_act_im + ((size_t)bp * 2u + 0u) * (size_t)n_act;
                const double *cr1 = eng->c_act_re + ((size_t)bp * 2u + 1u) * (size_t)n_act;
                const double *ci1 = eng->c_act_im + ((size_t)bp * 2u + 1u) * (size_t)n_act;

                double w_c = 0.0, w_jx = 0.0, w_jy = 0.0, w_jz = 0.0;
                if (!pp->is_ls) {
                    for (int32_t q = 0; q < n_act; ++q) {
                        w_c += (fr0[q] * cr0[q] - fi0[q] * ci0[q]) +
                               (fr1[q] * cr1[q] - fi1[q] * ci1[q]);
                    }
                    w_c *= sym_mult;
                    if (w_c == 0.0) continue;
                } else {
                    double g00_r = 0.0, g11_r = 0.0, g01_r = 0.0, g01_i = 0.0, g10_r = 0.0, g10_i = 0.0;
                    for (int32_t q = 0; q < n_act; ++q) {
                        g00_r += fr0[q] * cr0[q] - fi0[q] * ci0[q];
                        g11_r += fr1[q] * cr1[q] - fi1[q] * ci1[q];
                        g01_r += fr0[q] * cr1[q] - fi0[q] * ci1[q];
                        g01_i += fr0[q] * ci1[q] + fi0[q] * cr1[q];
                        g10_r += fr1[q] * cr0[q] - fi1[q] * ci0[q];
                        g10_i += fr1[q] * ci0[q] + fi1[q] * cr0[q];
                    }
                    w_jx = sym_mult * (g01_r + g10_r);
                    w_jy = sym_mult * (g01_i - g10_i);
                    w_jz = sym_mult * (g00_r - g11_r);
                    if (w_jx == 0.0 && w_jy == 0.0 && w_jz == 0.0) continue;
                }

                int32_t tmax = (int32_t)pp->lxa + (int32_t)pp->lxb;
                int32_t umax = (int32_t)pp->lya + (int32_t)pp->lyb;
                int32_t vmax = (int32_t)pp->lza + (int32_t)pp->lzb;
                for (int32_t t = 0; t <= tmax; ++t) {
                    double ex = Ex[pp->lxa][pp->lxb][t];
                    if (ex == 0.0) continue;
                    for (int32_t u = 0; u <= umax; ++u) {
                        double exy = ex * Ey[pp->lya][pp->lyb][u];
                        if (exy == 0.0) continue;
                        for (int32_t v = 0; v <= vmax; ++v) {
                            double e = exy * Ez[pp->lza][pp->lzb][v];
                            if (e == 0.0) continue;
                            size_t hid = h_pos + (size_t)qtaim_tuv_idx(t, u, v);
                            if (!pp->is_ls) {
                                eng->h_coul_tab[hid] += w_c * e;
                            } else {
                                eng->h_jx_tab[hid] += w_jx * e;
                                eng->h_jy_tab[hid] += w_jy * e;
                                eng->h_jz_tab[hid] += w_jz * e;
                            }
                        }
                    }
                }
            }
            uint8_t nz_hc = 0, nz_hg = 0;
            if (eng->need_coul && sp->has_coul) {
                for (int32_t tuv = 0; tuv < n_tuv; ++tuv) {
                    if (eng->h_coul_tab[h_pos + (size_t)tuv] != 0.0) { nz_hc = 1; break; }
                }
            }
            if (eng->need_gaunt && sp->has_gaunt) {
                for (int32_t tuv = 0; tuv < n_tuv; ++tuv) {
                    size_t hid = h_pos + (size_t)tuv;
                    if (eng->h_jx_tab[hid] != 0.0 || eng->h_jy_tab[hid] != 0.0 || eng->h_jz_tab[hid] != 0.0) {
                        nz_hg = 1;
                        break;
                    }
                }
            }
            sp->has_h_coul = nz_hc;
            sp->has_h_gaunt = nz_hg;
            sp->h_c_cap = 0.0;
            sp->h_g_cap = 0.0;
            if (nz_hc || nz_hg) {
                double rc_cap[QTAIM_MAX_LPAIR + 1];
                int32_t l_cap = l_pair <= QTAIM_MAX_LPAIR ? l_pair : QTAIM_MAX_LPAIR;
                rc_cap[0] = QTAIM_TWO_PI / p;
                if (l_cap >= 1) rc_cap[1] = 4.0 * sqrt(QTAIM_PI / p);
                for (int32_t deg = 2; deg <= l_cap; ++deg) {
                    rc_cap[deg] = 2.0 * (double)(deg - 1) * p * rc_cap[deg - 2];
                }
                if (nz_hc) {
                    double hc_cap = 0.0;
                    int32_t rpos = 0;
                    int32_t lc = sp->L_c <= l_cap ? sp->L_c : l_cap;
                    for (int32_t deg = 0; deg <= lc; ++deg) {
                        int32_t nd = (deg + 1) * (deg + 2) / 2;
                        double s_deg = 0.0;
                        for (int32_t j = 0; j < nd; ++j) s_deg += fabs(eng->h_coul_tab[h_pos + (size_t)rpos++]);
                        hc_cap += rc_cap[deg] * s_deg;
                    }
                    sp->h_c_cap = hc_cap;
                    eng->mol_hc_cap += hc_cap;
                }
                if (nz_hg) {
                    double hg_cap = 0.0;
                    int32_t rpos = 0;
                    int32_t lls = sp->L_ls <= l_cap ? sp->L_ls : l_cap;
                    for (int32_t deg = 0; deg <= lls; ++deg) {
                        int32_t nd = (deg + 1) * (deg + 2) / 2;
                        double s_deg = 0.0;
                        for (int32_t j = 0; j < nd; ++j) {
                            size_t hid = h_pos + (size_t)rpos++;
                            s_deg += fabs(eng->h_jx_tab[hid]) + fabs(eng->h_jy_tab[hid]) + fabs(eng->h_jz_tab[hid]);
                        }
                        hg_cap += rc_cap[deg] * s_deg;
                    }
                    sp->h_g_cap = (1.0 + (eng->need_breit ? 3.0 : 0.0)) * hg_cap;
                    eng->mol_hg_cap += sp->h_g_cap;
                }
            }
            h_pos += (size_t)n_tuv;
        }
    }

    free(f_re);
    free(f_im);
    if (eng->n_sp_pairs > 1u) {
        qsort(eng->sp_pairs, eng->n_sp_pairs, sizeof(qtaim_4c_sp_pair), qtaim_4c_sp_pair_cmp);
    }
    return QTAIM_OK;
}

typedef struct qtaim_4c_iqa_worker_ctx {
    const qtaim_4c_iqa_engine *eng;
    int32_t target_basin;
    int32_t target_atom;
    qtaim_int n_pts;
    const double *xyz;
    const double *wts;
    const double *q_override;
    double *rho1_out;
    int32_t pass_mode;             /* 0 = unified 1e+2e, 1 = 1e+V_ne+AOM (+rho1_out), 2 = 2e only */
    double pop_tol;
    int32_t n_threads;
    qtaim_4c_atom_iqa *thread_acc; /* [n_threads] */
    double *thread_aom_re;         /* [n_threads * n_act * n_act] */
    double *thread_aom_im;         /* [n_threads * n_act * n_act] */
} qtaim_4c_iqa_worker_ctx;

static inline double qtaim_4c_dot(const double * restrict a, const double * restrict b, int32_t n)
{
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    int32_t i = 0;
    for (; i + 3 < n; i += 4) {
        s0 += a[i + 0] * b[i + 0];
        s1 += a[i + 1] * b[i + 1];
        s2 += a[i + 2] * b[i + 2];
        s3 += a[i + 3] * b[i + 3];
    }
    for (; i < n; ++i) s0 += a[i] * b[i];
    return (s0 + s1) + (s2 + s3);
}

static inline double qtaim_4c_dot16(const double * restrict a, const double * restrict b)
{
    double s0 = (a[0] * b[0] + a[4] * b[4]) + (a[8] * b[8]  + a[12] * b[12]);
    double s1 = (a[1] * b[1] + a[5] * b[5]) + (a[9] * b[9]  + a[13] * b[13]);
    double s2 = (a[2] * b[2] + a[6] * b[6]) + (a[10] * b[10] + a[14] * b[14]);
    double s3 = (a[3] * b[3] + a[7] * b[7]) + (a[11] * b[11] + a[15] * b[15]);
    return (s0 + s1) + (s2 + s3);
}

typedef struct qtaim_4c_iqa_1d_ws {
    double rc_vut[13][13][14];
    double cz[7][7][13][14];
    double czy[49][49][14];
    double (*rk_vut)[15][16];
    double (*kz)[7][3][15][16];
    double (*kzy)[6][14];
} qtaim_4c_iqa_1d_ws;

static inline void qtaim_4c_asymptotic_seeds(
    int32_t L_c, int32_t L_rk, double R, double invR2, double inv_p32, double inv_2p,
    int32_t need_rk, double * restrict seedC, double * restrict seedK)
{
    int32_t L_top = (need_rk && L_rk > L_c) ? L_rk : L_c;
    double cn = 1.0 / R;
    seedC[0] = inv_p32 * cn;
    if (need_rk) {
        seedK[0] = inv_p32 * (R + inv_2p * cn);
    }
    for (int32_t n = 1; n <= L_top; ++n) {
        double prev = cn;
        cn *= (-(double)(2 * n - 1) * invR2);
        if (n <= L_c) seedC[n] = inv_p32 * cn;
        if (need_rk && n <= L_rk) seedK[n] = inv_p32 * (prev + inv_2p * cn);
    }
}

static void qtaim_4c_build_sc_mc(
    int32_t max_L, const double Ed[13][13], const double * restrict CA,
    const uint16_t tuv_lut[15][15][15], double * restrict mc_buf)
{
    for (int32_t nx = 0; nx <= max_L; ++nx) {
        int32_t tx0 = nx & 1;
        for (int32_t ny = 0; ny <= max_L - nx; ++ny) {
            int32_t ty0 = ny & 1;
            for (int32_t nz = 0; nz <= max_L - nx - ny; ++nz) {
                int32_t tz0 = nz & 1;
                double * restrict dst = mc_buf + (size_t)tuv_lut[nx][ny][nz] * 7u;
                int32_t m_max = (nx >> 1) + (ny >> 1) + (nz >> 1);
                for (int32_t m = 0; m <= m_max; ++m) dst[m] = 0.0;
                for (int32_t t = tx0; t <= nx; t += 2) {
                    double ex = Ed[nx][t];
                    int32_t ax = (t - tx0) >> 1;
                    for (int32_t u = ty0; u <= ny; u += 2) {
                        double exy = ex * Ed[ny][u];
                        int32_t axy = ax + ((u - ty0) >> 1);
                        for (int32_t v = tz0; v <= nz; v += 2) {
                            int32_t m = axy + ((v - tz0) >> 1);
                            dst[m] += exy * Ed[nz][v] * CA[tuv_lut[t][u][v]];
                        }
                    }
                }
            }
        }
    }
}

static void qtaim_4c_build_sc_mk(
    int32_t max_L_ls, const double Ed[13][13],
    const double * restrict CA, const double * restrict GA,
    const uint16_t tuv_lut[15][15][15], double * restrict mk_buf)
{
    for (int32_t nx = 0; nx <= max_L_ls; ++nx) {
        int32_t tx0 = nx & 1;
        for (int32_t ny = 0; ny <= max_L_ls - nx; ++ny) {
            int32_t ty0 = ny & 1;
            for (int32_t nz = 0; nz <= max_L_ls - nx - ny; ++nz) {
                int32_t tz0 = nz & 1;
                double * restrict dst = mk_buf + (size_t)tuv_lut[nx][ny][nz] * 48u;
                int32_t m1 = (nx >> 1) + (ny >> 1) + (nz >> 1) + 1;
                for (int32_t ab = 0; ab < 6; ++ab) {
                    for (int32_t m = 0; m <= m1; ++m) dst[(size_t)ab * 8u + (size_t)m] = 0.0;
                }
                for (int32_t t = tx0; t <= nx; t += 2) {
                    double ex = Ed[nx][t];
                    int32_t ax = (t - tx0) >> 1;
                    for (int32_t u = ty0; u <= ny; u += 2) {
                        double exy = ex * Ed[ny][u];
                        int32_t axy = ax + ((u - ty0) >> 1);
                        for (int32_t v = tz0; v <= nz; v += 2) {
                            int32_t m = axy + ((v - tz0) >> 1);
                            double w = exy * Ed[nz][v];
                            uint16_t ixx = tuv_lut[t + 2][u][v];
                            uint16_t ixy = tuv_lut[t + 1][u + 1][v];
                            uint16_t ixz = tuv_lut[t + 1][u][v + 1];
                            uint16_t iyy = tuv_lut[t][u + 2][v];
                            uint16_t iyz = tuv_lut[t][u + 1][v + 1];
                            uint16_t izz = tuv_lut[t][u][v + 2];
                            dst[0u * 8u + (size_t)m] += w * GA[ixx]; dst[0u * 8u + (size_t)(m + 1)] += w * CA[ixx];
                            dst[1u * 8u + (size_t)m] += w * GA[ixy]; dst[1u * 8u + (size_t)(m + 1)] += w * CA[ixy];
                            dst[2u * 8u + (size_t)m] += w * GA[ixz]; dst[2u * 8u + (size_t)(m + 1)] += w * CA[ixz];
                            dst[3u * 8u + (size_t)m] += w * GA[iyy]; dst[3u * 8u + (size_t)(m + 1)] += w * CA[iyy];
                            dst[4u * 8u + (size_t)m] += w * GA[iyz]; dst[4u * 8u + (size_t)(m + 1)] += w * CA[iyz];
                            dst[5u * 8u + (size_t)m] += w * GA[izz]; dst[5u * 8u + (size_t)(m + 1)] += w * CA[izz];
                        }
                    }
                }
            }
        }
    }
}

/* Computes W_diag_sum and symmetric components {W00, W01+W10, W02+W20, W11, W12+W21, W22}
 * directly from Y_pack[ap] and Y_pack[bp] without A_pack memory traffic. */
static inline void qtaim_4c_eval_W_direct(
    const double * restrict ya, const double * restrict yb,
    double * restrict W_diag_sum, double W_sym[6])
{
    static const int32_t p_xy[4] = {3, 2, 1, 0};
    static const int32_t p_z[4]  = {2, 3, 0, 1};
    const double * restrict a0r = ya, * restrict a0i = ya + 4, * restrict a1r = ya + 8, * restrict a1i = ya + 12;
    const double * restrict b0r = yb, * restrict b0i = yb + 4, * restrict b1r = yb + 8, * restrict b1i = yb + 12;

    double s00_r = 0.0, s11_r = 0.0, d00_i = 0.0, d11_i = 0.0;
    double x01_r = 0.0, x01_i = 0.0, x10_r = 0.0, x10_i = 0.0;
    double y01_r = 0.0, y01_i = 0.0, y10_r = 0.0, y10_i = 0.0;
    for (int32_t c = 0; c < 4; ++c) {
        int32_t pa = p_xy[c];
        double sgn = (c & 1) ? -1.0 : 1.0;
        double r00 = a0r[pa] * b0r[c] + a0i[pa] * b0i[c];
        double i00 = a0r[pa] * b0i[c] - a0i[pa] * b0r[c];
        double r11 = a1r[pa] * b1r[c] + a1i[pa] * b1i[c];
        double i11 = a1r[pa] * b1i[c] - a1i[pa] * b1r[c];
        double r01 = a0r[pa] * b1r[c] + a0i[pa] * b1i[c];
        double i01 = a0r[pa] * b1i[c] - a0i[pa] * b1r[c];
        double r10 = a1r[pa] * b0r[c] + a1i[pa] * b0i[c];
        double i10 = a1r[pa] * b0i[c] - a1i[pa] * b0r[c];
        s00_r += r00; s11_r += r11;
        x01_r += r01; x01_i += i01; x10_r += r10; x10_i += i10;
        d00_i += sgn * i00; d11_i += sgn * i11;
        y01_r += sgn * r01; y01_i += sgn * i01; y10_r += sgn * r10; y10_i += sgn * i10;
    }
    double w00 = x01_r + x10_r, w01 = x01_i - x10_i, w02 = s00_r - s11_r;
    double w10 = y01_i + y10_i, w11 = y10_r - y01_r, w12 = d00_i - d11_i;

    double z00_r = 0.0, z11_r = 0.0, z01_r = 0.0, z01_i = 0.0, z10_r = 0.0, z10_i = 0.0;
    for (int32_t c = 0; c < 4; ++c) {
        int32_t pa = p_z[c];
        double sgn = (c & 1) ? -1.0 : 1.0;
        z00_r += sgn * (a0r[pa] * b0r[c] + a0i[pa] * b0i[c]);
        z11_r += sgn * (a1r[pa] * b1r[c] + a1i[pa] * b1i[c]);
        z01_r += sgn * (a0r[pa] * b1r[c] + a0i[pa] * b1i[c]);
        z01_i += sgn * (a0r[pa] * b1i[c] - a0i[pa] * b1r[c]);
        z10_r += sgn * (a1r[pa] * b0r[c] + a1i[pa] * b0i[c]);
        z10_i += sgn * (a1r[pa] * b0i[c] - a1i[pa] * b0r[c]);
    }
    double w20 = z01_r + z10_r, w21 = z01_i - z10_i, w22 = z00_r - z11_r;

    *W_diag_sum = w00 + w11 + w22;
    W_sym[0] = w00; W_sym[1] = w01 + w10; W_sym[2] = w02 + w20;
    W_sym[3] = w11; W_sym[4] = w12 + w21; W_sym[5] = w22;
}

static inline double qtaim_4c_eval_wb_k2(
    const double * restrict cx, const double * restrict zx, int32_t nk,
    double ik_xx, double ik_xy, double ik_xz, double ik_yy, double ik_yz, double ik_zz)
{
    double wb = 0.0;
    for (int32_t x = 0; x < nk; ++x, cx += 4, zx += 12) {
        double z1r0 = zx[0], z1i0 = zx[1], z1r1 = zx[2],  z1i1 = zx[3];
        double z2r0 = zx[4], z2i0 = zx[5], z2r1 = zx[6],  z2i1 = zx[7];
        double z3r0 = zx[8], z3i0 = zx[9], z3r1 = zx[10], z3i1 = zx[11];
        double q0r = ik_xx * z1r1 + ik_xy * (z1i1 + z2r1) + ik_xz * (z3r1 + z1r0) +
                     ik_yy * z2i1 + ik_yz * (z2r0 + z3i1) + ik_zz * z3r0;
        double q0i = ik_xx * z1i1 + ik_xy * (-z1r1 + z2i1) + ik_xz * (z3i1 + z1i0) -
                     ik_yy * z2r1 + ik_yz * (z2i0 - z3r1) + ik_zz * z3i0;
        double q1r = ik_xx * z1r0 + ik_xy * (-z1i0 + z2r0) + ik_xz * (z3r0 - z1r1) -
                     ik_yy * z2i0 + ik_yz * (-z2r1 - z3i0) - ik_zz * z3r1;
        double q1i = ik_xx * z1i0 + ik_xy * (z1r0 + z2i0) + ik_xz * (z3i0 - z1i1) +
                     ik_yy * z2r0 + ik_yz * (-z2i1 + z3r0) - ik_zz * z3i1;
        wb += (cx[0] * q0r + cx[1] * q0i) + (cx[2] * q1r + cx[3] * q1i);
    }
    return wb;
}

static inline void qtaim_4c_eval_wgb_k2(
    const double * restrict cx, const double * restrict zx, int32_t nk,
    double ik_xx, double ik_xy, double ik_xz, double ik_yy, double ik_yz, double ik_zz,
    double * restrict wg_out, double * restrict wb_out)
{
    double wg = 0.0, wb = 0.0;
    for (int32_t x = 0; x < nk; ++x, cx += 4, zx += 12) {
        double z1r0 = zx[0], z1i0 = zx[1], z1r1 = zx[2],  z1i1 = zx[3];
        double z2r0 = zx[4], z2i0 = zx[5], z2r1 = zx[6],  z2i1 = zx[7];
        double z3r0 = zx[8], z3i0 = zx[9], z3r1 = zx[10], z3i1 = zx[11];
        double g0r = -(z1r1 + z2i1 + z3r0);
        double g0i = -(z1i1 - z2r1 + z3i0);
        double g1r = -(z1r0 - z2i0 - z3r1);
        double g1i = -(z1i0 + z2r0 - z3i1);
        double q0r = ik_xx * z1r1 + ik_xy * (z1i1 + z2r1) + ik_xz * (z3r1 + z1r0) +
                     ik_yy * z2i1 + ik_yz * (z2r0 + z3i1) + ik_zz * z3r0;
        double q0i = ik_xx * z1i1 + ik_xy * (-z1r1 + z2i1) + ik_xz * (z3i1 + z1i0) -
                     ik_yy * z2r1 + ik_yz * (z2i0 - z3r1) + ik_zz * z3i0;
        double q1r = ik_xx * z1r0 + ik_xy * (-z1i0 + z2r0) + ik_xz * (z3r0 - z1r1) -
                     ik_yy * z2i0 + ik_yz * (-z2r1 - z3i0) - ik_zz * z3r1;
        double q1i = ik_xx * z1i0 + ik_xy * (z1r0 + z2i0) + ik_xz * (z3i0 - z1i1) +
                     ik_yy * z2r0 + ik_yz * (-z2i1 + z3r0) - ik_zz * z3i1;
        double c0 = cx[0], c1 = cx[1], c2 = cx[2], c3 = cx[3];
        wg += (c0 * g0r + c1 * g0i) + (c2 * g1r + c3 * g1i);
        wb += (c0 * q0r + c1 * q0i) + (c2 * q1r + c3 * q1i);
    }
    *wg_out = wg;
    *wb_out = wb;
}

static void qtaim_4c_iqa_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    qtaim_4c_iqa_worker_ctx *w = (qtaim_4c_iqa_worker_ctx *)arg;
    const qtaim_4c_iqa_engine *eng = w->eng;
    const qtaim_wfx_4c_density *d = eng->d;
    if (tid < 0 || tid >= w->n_threads) return;

    qtaim_4c_atom_iqa *acc = &w->thread_acc[tid];
    const int32_t n_act = d->n_active_spinors;
    const int32_t nk = eng->n_k2_act;
    const int32_t n_act_prims = eng->n_act_prims;
    const int32_t nk_prims = eng->n_k2_prims;
    if (n_act <= 0) return;

    double * restrict aom_re = (eng->need_aom && w->thread_aom_re)
                                   ? w->thread_aom_re + (size_t)tid * (size_t)n_act * (size_t)n_act : NULL;
    double * restrict aom_im = (eng->need_aom && w->thread_aom_im)
                                   ? w->thread_aom_im + (size_t)tid * (size_t)n_act * (size_t)n_act : NULL;

    double *psi_re = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    double *psi_im = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    double *tilde_re = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    double *tilde_im = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    /* Y_pack[ap * 16]: ya0r[4], ya0i[4], ya1r[4], ya1i[4] */
    double *Y_pack = (double *)malloc((n_act_prims > 0 ? (size_t)n_act_prims : 1u) * 16u * sizeof(double));
    double *G_pack = eng->need_gaunt
                         ? (double *)malloc((n_act_prims > 0 ? (size_t)n_act_prims : 1u) * 16u * sizeof(double)) : NULL;

    double *T_re = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;
    double *T_im = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;
    double *A_re = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;
    double *A_im = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;
    double *Z0_pack = (nk > 0 && nk_prims > 0)
                          ? (double *)malloc((size_t)nk_prims * 4u * (size_t)nk * sizeof(double)) : NULL;
    double *Zg_pack = (nk > 0 && nk_prims > 0 && eng->need_gaunt)
                          ? (double *)malloc((size_t)nk_prims * 4u * (size_t)nk * sizeof(double)) : NULL;
    double *Zb_xpack = (nk > 0 && nk_prims > 0 && eng->need_breit)
                           ? (double *)malloc((size_t)nk_prims * 12u * (size_t)nk * sizeof(double)) : NULL;
    double *zop_tmp = (nk > 0 && nk_prims > 0 && eng->need_gaunt && !eng->need_breit)
                          ? (double *)malloc(12u * (size_t)nk * sizeof(double)) : NULL;

    double *prim_y_l2 = (double *)calloc(n_act_prims > 0 ? (size_t)n_act_prims : 1u, sizeof(double));
    double *prim_g_l2 = eng->need_gaunt
                            ? (double *)calloc(n_act_prims > 0 ? (size_t)n_act_prims : 1u, sizeof(double)) : NULL;
    double *prim_z0_l2 = (nk > 0 && nk_prims > 0)
                             ? (double *)calloc((size_t)nk_prims, sizeof(double)) : NULL;
    double *prim_zg_l2 = (nk > 0 && nk_prims > 0 && eng->need_gaunt)
                             ? (double *)calloc((size_t)nk_prims, sizeof(double)) : NULL;
    double *prim_zb_l2 = (nk > 0 && nk_prims > 0 && eng->need_breit)
                             ? (double *)calloc((size_t)nk_prims, sizeof(double)) : NULL;

    double *sh_y_l2  = (double *)calloc(eng->n_shells > 0 ? (size_t)eng->n_shells * 2u : 2u, sizeof(double));
    double *sh_g_l2  = eng->need_gaunt
                           ? (double *)calloc(eng->n_shells > 0 ? (size_t)eng->n_shells * 2u : 2u, sizeof(double)) : NULL;
    double *sh_z0_l2 = (nk > 0 && nk_prims > 0)
                           ? (double *)calloc(eng->n_shells > 0 ? (size_t)eng->n_shells * 2u : 2u, sizeof(double)) : NULL;
    double *sh_zg_l2 = (nk > 0 && nk_prims > 0 && eng->need_gaunt)
                           ? (double *)calloc(eng->n_shells > 0 ? (size_t)eng->n_shells * 2u : 2u, sizeof(double)) : NULL;
    double *sh_zb_l2 = (nk > 0 && nk_prims > 0 && eng->need_breit)
                           ? (double *)calloc(eng->n_shells > 0 ? (size_t)eng->n_shells * 2u : 2u, sizeof(double)) : NULL;

    qtaim_4c_iqa_1d_ws *ws1d = (qtaim_4c_iqa_1d_ws *)malloc(sizeof(qtaim_4c_iqa_1d_ws));
    if (ws1d) {
        ws1d->rk_vut = NULL;
        ws1d->kz = NULL;
        ws1d->kzy = NULL;
        if (eng->need_breit && eng->max_ls_ayz_pairs > 0) {
            ws1d->rk_vut = malloc(15u * sizeof(*ws1d->rk_vut));
            ws1d->kz     = malloc(7u * sizeof(*ws1d->kz));
            ws1d->kzy    = malloc((size_t)eng->max_ls_ayz_pairs * sizeof(*ws1d->kzy));
        }
    }

    int32_t max_sc_mc_L = 0, max_sc_lls_L = -1;
    for (int32_t c = 0; c < eng->n_sc_centers; ++c) {
        if (eng->sc_max_mc[c] > max_sc_mc_L) max_sc_mc_L = eng->sc_max_mc[c];
        if (eng->sc_max_lls[c] > max_sc_lls_L) max_sc_lls_L = eng->sc_max_lls[c];
    }
    size_t n_sc_mc_mono = (eng->n_sc_centers > 0) ? (size_t)qtaim_tuv_idx(max_sc_mc_L + 1, 0, 0) : 0u;
    size_t n_sc_mk_mono = (eng->n_sc_centers > 0 && eng->need_breit && max_sc_lls_L >= 0)
                              ? (size_t)qtaim_tuv_idx(max_sc_lls_L + 1, 0, 0) : 0u;
    double *sc_mc = n_sc_mc_mono > 0u ? (double *)malloc(n_sc_mc_mono * 7u * sizeof(double)) : NULL;
    double *sc_mk = n_sc_mk_mono > 0u ? (double *)malloc(n_sc_mk_mono * 48u * sizeof(double)) : NULL;

    int mem_ok = (psi_re && psi_im && tilde_re && tilde_im && Y_pack && prim_y_l2 && sh_y_l2 && ws1d &&
                  (!eng->need_gaunt || (G_pack && prim_g_l2 && sh_g_l2)) &&
                  (!(eng->need_breit && eng->max_ls_ayz_pairs > 0) || (ws1d->rk_vut && ws1d->kz && ws1d->kzy)) &&
                  (n_sc_mc_mono == 0u || sc_mc) &&
                  (n_sc_mk_mono == 0u || sc_mk) &&
                  (nk <= 0 || (T_re && T_im && A_re && A_im &&
                               (nk_prims <= 0 || (Z0_pack && prim_z0_l2 && sh_z0_l2 &&
                                                  (!eng->need_gaunt || (Zg_pack && prim_zg_l2 && sh_zg_l2 &&
                                                                        (eng->need_breit || zop_tmp) &&
                                                                        (!eng->need_breit || (Zb_xpack && prim_zb_l2 && sh_zb_l2)))))))));
    if (!mem_ok) {
        free(psi_re); free(psi_im); free(tilde_re); free(tilde_im);
        free(Y_pack); free(G_pack);
        free(T_re); free(T_im); free(A_re); free(A_im);
        free(Z0_pack); free(Zg_pack); free(Zb_xpack); free(zop_tmp);
        free(prim_y_l2); free(prim_g_l2); free(prim_z0_l2); free(prim_zg_l2); free(prim_zb_l2);
        free(sh_y_l2); free(sh_g_l2); free(sh_z0_l2); free(sh_zg_l2); free(sh_zb_l2);
        if (ws1d) { free(ws1d->rk_vut); free(ws1d->kz); free(ws1d->kzy); free(ws1d); }
        free(sc_mc); free(sc_mk);
        return;
    }

    const double eff_pop_tol = (w->pop_tol > 0.0) ? w->pop_tol : 5e-5;
    const double base_pt_tol = fmin(5e-7, fmax(1e-16, 1e-2 * eff_pop_tol * eff_pop_tol));
    const double sp_denom = fmax(1.0, sqrt((double)(eng->n_sp_pairs + 1u)));
    const double pp_denom = fmax(1.0, 2.0 * sqrt((double)(eng->n_prim_pairs + 1u)));
    const int have_k2 = (nk > 0 && eng->n_k2_nz > 0 && nk_prims > 0 && eng->c_k2_pack != NULL);

    double RC[QTAIM_NTUV_MAX], RK[QTAIM_NTUV_MAX], F[QTAIM_MAX_LPAIR + 3];
    double seed[QTAIM_MAX_LPAIR + 3], seed_k[QTAIM_MAX_LPAIR + 3];
    double sc_CA[QTAIM_NTUV_MAX], sc_GA[QTAIM_NTUV_MAX];
    double sc_deg_CA[QTAIM_MAX_LPAIR + 3], sc_deg_GA[QTAIM_MAX_LPAIR + 3];
    for (qtaim_int idx = begin; idx < end; ++idx) {
        const double *pt = &w->xyz[3u * (size_t)idx];
        const double w_in = w->q_override ? w->q_override[idx] : w->wts[idx];
        if (w_in == 0.0) continue;

        if (qtaim_wfx_4c_eval_amplitudes(d, pt, psi_re, psi_im, NULL) != QTAIM_OK) continue;
        int any_psi_nz = 0;
        for (size_t p = 0; p < (size_t)n_act * 4u; ++p) {
            if (psi_re[p] != 0.0 || psi_im[p] != 0.0) { any_psi_nz = 1; break; }
        }
        if (!any_psi_nz) continue;

        double rho1 = 0.0;
        double a1_H[3] = {0.0, 0.0, 0.0};
        memset(tilde_re, 0, (size_t)n_act * 4u * sizeof(double));
        memset(tilde_im, 0, (size_t)n_act * 4u * sizeof(double));
        for (size_t k = 0; k < d->n_nz; ++k) {
            int32_t p = d->nz_ai_p[k], s = d->nz_ai_q[k];
            double dr = d->nz_re[k], di = d->nz_im[k];
            const double *pr = psi_re + (size_t)p * 4u, *pi = psi_im + (size_t)p * 4u;
            const double *qr = psi_re + (size_t)s * 4u, *qi = psi_im + (size_t)s * 4u;
            for (int32_t c = 0; c < 4; ++c) {
                double abr = pr[c] * qr[c] + pi[c] * qi[c];
                double abi = pr[c] * qi[c] - pi[c] * qr[c];
                rho1 += dr * abr - di * abi;
                tilde_re[(size_t)s * 4u + (size_t)c] += dr * pr[c] + di * pi[c];
                tilde_im[(size_t)s * 4u + (size_t)c] += di * pr[c] - dr * pi[c];
            }
            if (eng->need_gaunt) {
                static const int partner[4] = {3, 2, 1, 0};
                double bx_r = 0.0, bx_i = 0.0, by_r = 0.0, by_i = 0.0, bz_r = 0.0, bz_i = 0.0;
                for (int32_t c = 0; c < 4; ++c) {
                    int32_t pc = partner[c];
                    double r1 = pr[c] * qr[pc] + pi[c] * qi[pc];
                    double i1 = pr[c] * qi[pc] - pi[c] * qr[pc];
                    bx_r += r1; bx_i += i1;
                    double sy_sgn = (c == 0 || c == 2) ? -1.0 : 1.0;
                    by_r += -sy_sgn * i1;
                    by_i += sy_sgn * r1;
                    int32_t zc = (c < 2) ? (c + 2) : (c - 2);
                    double sz_sgn = (c == 0 || c == 2) ? 1.0 : -1.0;
                    bz_r += sz_sgn * (pr[c] * qr[zc] + pi[c] * qi[zc]);
                    bz_i += sz_sgn * (pr[c] * qi[zc] - pi[c] * qr[zc]);
                }
                a1_H[0] += dr * bx_r - di * bx_i;
                a1_H[1] += dr * by_r - di * by_i;
                a1_H[2] += dr * bz_r - di * bz_i;
            }
        }

        if (w->q_override && rho1 <= 0.0) continue;
        const double w1 = w->q_override ? (w_in / rho1) : w_in;
        if (w1 == 0.0) continue;

        if (w->pass_mode != 2) {
            /* V_ne (point or finite Gaussian nuclear charge distribution) */
            for (int32_t b = 0; b < d->n_atoms; ++b) {
                double zb = d->atomic_Z[b];
                if (zb == 0.0) continue;
                double rx = pt[0] - d->atom_xyz[3 * b + 0];
                double ry = pt[1] - d->atom_xyz[3 * b + 1];
                double rz = pt[2] - d->atom_xyz[3 * b + 2];
                double rb = sqrt(rx * rx + ry * ry + rz * rz);
                double zeta = d->nuclear_zeta ? d->nuclear_zeta[b] : 0.0;
                double pot = 0.0;
                if (zeta > 0.0) {
                    double s = sqrt(zeta), x = s * rb;
                    if (x < 1e-5) {
                        double x2 = x * x;
                        pot = zb * (2.0 / QTAIM_SQRT_PI) * s *
                              (1.0 - x2 * (1.0 / 3.0) + x2 * x2 * (1.0 / 10.0) - x2 * x2 * x2 * (1.0 / 42.0));
                    } else {
                        pot = zb * erf(x) / rb;
                    }
                } else if (rb > 1e-14) {
                    pot = zb / rb;
                }
                if (pot != 0.0) {
                    double dv = -w1 * pot * rho1;
                    if (b == w->target_atom) acc->V_ne_self += dv;
                    else acc->V_ne_other += dv;
                }
            }

            /* AOM upper triangle S_{pq}(A) += w1 * psi_p^\dagger * psi_q */
            if (aom_re) {
                for (int32_t p = 0; p < n_act; ++p) {
                    const double *pr = psi_re + (size_t)p * 4u, *pi = psi_im + (size_t)p * 4u;
                    if ((fabs(pr[0]) + fabs(pr[1]) + fabs(pr[2]) + fabs(pr[3]) +
                         fabs(pi[0]) + fabs(pi[1]) + fabs(pi[2]) + fabs(pi[3])) == 0.0) continue;
                    double * restrict aomr = aom_re + (size_t)p * (size_t)n_act;
                    double * restrict aomi = aom_im + (size_t)p * (size_t)n_act;
                    for (int32_t q = p; q < n_act; ++q) {
                        const double *qr = psi_re + (size_t)q * 4u, *qi = psi_im + (size_t)q * 4u;
                        if ((fabs(qr[0]) + fabs(qr[1]) + fabs(qr[2]) + fabs(qr[3]) +
                             fabs(qi[0]) + fabs(qi[1]) + fabs(qi[2]) + fabs(qi[3])) == 0.0) continue;
                        double sr = 0.0, si = 0.0;
                        for (int32_t c = 0; c < 4; ++c) {
                            sr += pr[c] * qr[c] + pi[c] * qi[c];
                            si += pr[c] * qi[c] - pi[c] * qr[c];
                        }
                        aomr[q] += w1 * sr;
                        aomi[q] += w1 * si;
                    }
                }
            }
        }
        if (w->pass_mode == 1) {
            if (w->rho1_out) w->rho1_out[idx] = rho1;
            continue;
        }
        const double w_abs = fabs(w1);
        const double wt_scale = (w_abs < 1e-8) ? fmin(1e4, 1e-8 / fmax(1e-12, w_abs))
                                               : (1.0 / fmax(1.0, w_abs));
        const double pt_err_tol  = base_pt_tol * wt_scale;
        const double sp_skip_tol = pt_err_tol / sp_denom;
        const double pp_post_tol = pt_err_tol / pp_denom;
        const double pp_pre_tol  = 0.5 * pp_post_tol;

        /* Transform tilde -> Y_pack[ap, 0..15] (+ G_pack for L-S Gaunt) & exact L2 norms */
        for (int32_t ap = 0; ap < n_act_prims; ++ap) {
            double * restrict yp = Y_pack + (size_t)ap * 16u;
            for (int32_t sp = 0; sp < 2; ++sp) {
                const double * restrict cr = eng->c_act_re + ((size_t)ap * 2u + (size_t)sp) * (size_t)n_act;
                const double * restrict ci = eng->c_act_im + ((size_t)ap * 2u + (size_t)sp) * (size_t)n_act;
                double yr[4] = {0.0}, yi[4] = {0.0};
                for (int32_t s = 0; s < n_act; ++s) {
                    double crs = cr[s], cis = ci[s];
                    if (crs == 0.0 && cis == 0.0) continue;
                    const double * restrict tr = tilde_re + (size_t)s * 4u;
                    const double * restrict ti = tilde_im + (size_t)s * 4u;
                    for (int32_t c1 = 0; c1 < 4; ++c1) {
                        yr[c1] += tr[c1] * crs - ti[c1] * cis;
                        yi[c1] += tr[c1] * cis + ti[c1] * crs;
                    }
                }
                double * restrict ysp = yp + (size_t)sp * 8u;
                for (int32_t c1 = 0; c1 < 4; ++c1) {
                    ysp[c1] = yr[c1];
                    ysp[4 + c1] = yi[c1];
                }
            }
            prim_y_l2[ap] = sqrt(qtaim_4c_dot16(yp, yp));
            if (G_pack) {
                double * restrict gp = G_pack + (size_t)ap * 16u;
                const double *a0r = yp, *a0i = yp + 4, *a1r = yp + 8, *a1i = yp + 12;
                gp[0]  = 2.0 * a1r[3] + a0r[2]; gp[1]  = -a0r[3];
                gp[2]  = 2.0 * a1r[1] + a0r[0]; gp[3]  = -a0r[1];
                gp[4]  = 2.0 * a1i[3] + a0i[2]; gp[5]  = -a0i[3];
                gp[6]  = 2.0 * a1i[1] + a0i[0]; gp[7]  = -a0i[1];
                gp[8]  = -a1r[2];               gp[9]  = 2.0 * a0r[2] + a1r[3];
                gp[10] = -a1r[0];               gp[11] = 2.0 * a0r[0] + a1r[1];
                gp[12] = -a1i[2];               gp[13] = 2.0 * a0i[2] + a1i[3];
                gp[14] = -a1i[0];               gp[15] = 2.0 * a0i[0] + a1i[1];
                prim_g_l2[ap] = sqrt(qtaim_4c_dot16(gp, gp));
            }
        }
        double max_sh_y_l2 = 0.0;
        for (int32_t sh = 0; sh < eng->n_shells; ++sh) {
            double ym[2] = {0.0, 0.0}, gm[2] = {0.0, 0.0};
            for (int32_t ia = eng->sh_act_off[sh]; ia < eng->sh_act_off[sh + 1]; ++ia) {
                int32_t mu = eng->sh_act_prims[ia];
                int32_t ap = eng->prim_act_id[mu];
                int32_t cb = d->prim_comp_base[mu] ? 1 : 0;
                if (prim_y_l2[ap] > ym[cb]) ym[cb] = prim_y_l2[ap];
                if (prim_g_l2 && prim_g_l2[ap] > gm[cb]) gm[cb] = prim_g_l2[ap];
            }
            sh_y_l2[2 * sh + 0] = ym[0];
            sh_y_l2[2 * sh + 1] = ym[1];
            if (ym[0] > max_sh_y_l2) max_sh_y_l2 = ym[0];
            if (ym[1] > max_sh_y_l2) max_sh_y_l2 = ym[1];
            if (sh_g_l2) {
                sh_g_l2[2 * sh + 0] = gm[0];
                sh_g_l2[2 * sh + 1] = gm[1];
            }
        }

        /* Active 2-RDM cumulant tensors A^(op)_{uv} -> T^(op)_{xy} -> packed Z0, Zg, Zb */
        const int32_t n_op = eng->need_gaunt ? 4 : 1;
        double max_sh_z_l2 = 0.0;
        if (have_k2) {
            size_t nk2 = (size_t)nk * (size_t)nk;
            for (int32_t u = 0; u < nk; ++u) {
                int32_t pu = d->k2_act_spinors[u];
                const double *pr = psi_re + (size_t)pu * 4u, *pi = psi_im + (size_t)pu * 4u;
                for (int32_t v = 0; v < nk; ++v) {
                    int32_t pv = d->k2_act_spinors[v];
                    const double *qr = psi_re + (size_t)pv * 4u, *qi = psi_im + (size_t)pv * 4u;
                    size_t uv = (size_t)u * (size_t)nk + (size_t)v;
                    double c0r = 0.0, c0i = 0.0;
                    for (int32_t c = 0; c < 4; ++c) {
                        c0r += pr[c] * qr[c] + pi[c] * qi[c];
                        c0i += pr[c] * qi[c] - pi[c] * qr[c];
                    }
                    A_re[uv] = c0r;
                    A_im[uv] = c0i;
                    if (eng->need_gaunt) {
                        static const int partner[4] = {3, 2, 1, 0};
                        double x_r = 0.0, x_i = 0.0, y_r = 0.0, y_i = 0.0, z_r = 0.0, z_i = 0.0;
                        for (int32_t c = 0; c < 4; ++c) {
                            int32_t pc = partner[c];
                            double r1 = pr[c] * qr[pc] + pi[c] * qi[pc];
                            double i1 = pr[c] * qi[pc] - pi[c] * qr[pc];
                            x_r += r1; x_i += i1;
                            double sy_sgn = (c == 0 || c == 2) ? -1.0 : 1.0;
                            y_r += -sy_sgn * i1;
                            y_i += sy_sgn * r1;
                            int32_t zc = (c < 2) ? (c + 2) : (c - 2);
                            double sz_sgn = (c == 0 || c == 2) ? 1.0 : -1.0;
                            z_r += sz_sgn * (pr[c] * qr[zc] + pi[c] * qi[zc]);
                            z_i += sz_sgn * (pr[c] * qi[zc] - pi[c] * qr[zc]);
                        }
                        A_re[nk2 + uv] = x_r; A_im[nk2 + uv] = x_i;
                        A_re[2u * nk2 + uv] = y_r; A_im[2u * nk2 + uv] = y_i;
                        A_re[3u * nk2 + uv] = z_r; A_im[3u * nk2 + uv] = z_i;
                    }
                }
            }
            memset(T_re, 0, (size_t)n_op * nk2 * sizeof(double));
            memset(T_im, 0, (size_t)n_op * nk2 * sizeof(double));
            for (size_t nz = 0; nz < eng->n_k2_nz; ++nz) {
                const qtaim_4c_k2_nz *knz = &eng->k2_nz[nz];
                size_t uv = (size_t)knz->u * (size_t)nk + (size_t)knz->v;
                size_t xy = (size_t)knz->x * (size_t)nk + (size_t)knz->y;
                double lr = knz->lr, li = knz->li;
                for (int32_t op = 0; op < n_op; ++op) {
                    size_t off = (size_t)op * nk2;
                    double ar = A_re[off + uv], ai = A_im[off + uv];
                    T_re[off + xy] += lr * ar - li * ai;
                    T_im[off + xy] += lr * ai + li * ar;
                }
            }
            for (int32_t kp = 0; kp < nk_prims; ++kp) {
                const double * restrict ckp = eng->c_k2_pack + (size_t)kp * 4u * (size_t)nk;
                double * restrict z0p = Z0_pack + (size_t)kp * 4u * (size_t)nk;
                for (int32_t sp = 0; sp < 2; ++sp) {
                    const double * restrict ckr = ckp + (size_t)(sp * 2) * (size_t)nk;
                    const double * restrict cki = ckr + (size_t)nk;
                    double * restrict zr = z0p + (size_t)(sp * 2) * (size_t)nk;
                    double * restrict zi = zr + (size_t)nk;
                    for (int32_t x = 0; x < nk; ++x) {
                        const double * restrict tr = T_re + (size_t)x * (size_t)nk;
                        const double * restrict ti = T_im + (size_t)x * (size_t)nk;
                        double sr = 0.0, si = 0.0;
                        for (int32_t y = 0; y < nk; ++y) {
                            sr += tr[y] * ckr[y] - ti[y] * cki[y];
                            si += tr[y] * cki[y] + ti[y] * ckr[y];
                        }
                        zr[x] = sr;
                        zi[x] = si;
                    }
                }
                prim_z0_l2[kp] = sqrt(qtaim_4c_dot(z0p, z0p, 4 * nk));
                if (eng->need_gaunt) {
                    double * restrict zgp = Zg_pack + (size_t)kp * 4u * (size_t)nk;
                    double * restrict zg0r = zgp + 0u * (size_t)nk, * restrict zg0i = zgp + 1u * (size_t)nk;
                    double * restrict zg1r = zgp + 2u * (size_t)nk, * restrict zg1i = zgp + 3u * (size_t)nk;
                    if (eng->need_breit) {
                        double * restrict zbp_x = Zb_xpack + (size_t)kp * 12u * (size_t)nk;
                        double sb2 = 0.0;
                        for (int32_t op = 1; op <= 3; ++op) {
                            const double *top_r = T_re + (size_t)op * nk2;
                            const double *top_i = T_im + (size_t)op * nk2;
                            for (int32_t sp = 0; sp < 2; ++sp) {
                                const double * restrict ckr = ckp + (size_t)(sp * 2) * (size_t)nk;
                                const double * restrict cki = ckr + (size_t)nk;
                                size_t slot = (size_t)(op - 1) * 4u + (size_t)sp * 2u;
                                for (int32_t x = 0; x < nk; ++x) {
                                    const double * restrict tr = top_r + (size_t)x * (size_t)nk;
                                    const double * restrict ti = top_i + (size_t)x * (size_t)nk;
                                    double sr = 0.0, si = 0.0;
                                    for (int32_t y = 0; y < nk; ++y) {
                                        sr += tr[y] * ckr[y] - ti[y] * cki[y];
                                        si += tr[y] * cki[y] + ti[y] * ckr[y];
                                    }
                                    zbp_x[(size_t)x * 12u + slot + 0u] = sr;
                                    zbp_x[(size_t)x * 12u + slot + 1u] = si;
                                    sb2 += sr * sr + si * si;
                                }
                            }
                        }
                        prim_zb_l2[kp] = sqrt(sb2);
                        for (int32_t x = 0; x < nk; ++x) {
                            const double *zx = zbp_x + (size_t)x * 12u;
                            zg0r[x] = -(zx[2] + zx[7] + zx[8]);
                            zg0i[x] = -(zx[3] - zx[6] + zx[9]);
                            zg1r[x] = -(zx[0] - zx[5] - zx[10]);
                            zg1i[x] = -(zx[1] + zx[4] - zx[11]);
                        }
                    } else {
                        double * restrict zbp = zop_tmp;
                        for (int32_t op = 1; op <= 3; ++op) {
                            const double *top_r = T_re + (size_t)op * nk2;
                            const double *top_i = T_im + (size_t)op * nk2;
                            double *dst = zbp + (size_t)(op - 1) * 4u * (size_t)nk;
                            for (int32_t sp = 0; sp < 2; ++sp) {
                                const double * restrict ckr = ckp + (size_t)(sp * 2) * (size_t)nk;
                                const double * restrict cki = ckr + (size_t)nk;
                                double * restrict zr = dst + (size_t)(sp * 2) * (size_t)nk;
                                double * restrict zi = zr + (size_t)nk;
                                for (int32_t x = 0; x < nk; ++x) {
                                    const double * restrict tr = top_r + (size_t)x * (size_t)nk;
                                    const double * restrict ti = top_i + (size_t)x * (size_t)nk;
                                    double sr = 0.0, si = 0.0;
                                    for (int32_t y = 0; y < nk; ++y) {
                                        sr += tr[y] * ckr[y] - ti[y] * cki[y];
                                        si += tr[y] * cki[y] + ti[y] * ckr[y];
                                    }
                                    zr[x] = sr;
                                    zi[x] = si;
                                }
                            }
                        }
                        const double *z1r0 = zbp + 0u * (size_t)nk, *z1i0 = zbp + 1u * (size_t)nk;
                        const double *z1r1 = zbp + 2u * (size_t)nk, *z1i1 = zbp + 3u * (size_t)nk;
                        const double *z2r0 = zbp + 4u * (size_t)nk, *z2i0 = zbp + 5u * (size_t)nk;
                        const double *z2r1 = zbp + 6u * (size_t)nk, *z2i1 = zbp + 7u * (size_t)nk;
                        const double *z3r0 = zbp + 8u * (size_t)nk, *z3i0 = zbp + 9u * (size_t)nk;
                        const double *z3r1 = zbp + 10u * (size_t)nk, *z3i1 = zbp + 11u * (size_t)nk;
                        for (int32_t x = 0; x < nk; ++x) {
                            zg0r[x] = -(z1r1[x] + z2i1[x] + z3r0[x]);
                            zg0i[x] = -(z1i1[x] - z2r1[x] + z3i0[x]);
                            zg1r[x] = -(z1r0[x] - z2i0[x] - z3r1[x]);
                            zg1i[x] = -(z1i0[x] + z2r0[x] - z3i1[x]);
                        }
                    }
                    prim_zg_l2[kp] = sqrt(qtaim_4c_dot(zgp, zgp, 4 * nk));
                }
            }
            for (int32_t sh = 0; sh < eng->n_shells; ++sh) {
                double z0m[2] = {0.0, 0.0}, zgm[2] = {0.0, 0.0}, zbm[2] = {0.0, 0.0};
                for (int32_t ia = eng->sh_act_off[sh]; ia < eng->sh_act_off[sh + 1]; ++ia) {
                    int32_t mu = eng->sh_act_prims[ia];
                    int32_t kp = eng->prim_k2_id[mu];
                    if (kp < 0) continue;
                    int32_t cb = d->prim_comp_base[mu] ? 1 : 0;
                    if (prim_z0_l2[kp] > z0m[cb]) z0m[cb] = prim_z0_l2[kp];
                    if (prim_zg_l2 && prim_zg_l2[kp] > zgm[cb]) zgm[cb] = prim_zg_l2[kp];
                    if (prim_zb_l2 && prim_zb_l2[kp] > zbm[cb]) zbm[cb] = prim_zb_l2[kp];
                }
                sh_z0_l2[2 * sh + 0] = z0m[0]; sh_z0_l2[2 * sh + 1] = z0m[1];
                if (z0m[0] > max_sh_z_l2) max_sh_z_l2 = z0m[0];
                if (z0m[1] > max_sh_z_l2) max_sh_z_l2 = z0m[1];
                if (sh_zg_l2) {
                    sh_zg_l2[2 * sh + 0] = zgm[0]; sh_zg_l2[2 * sh + 1] = zgm[1];
                    if (zgm[0] > max_sh_z_l2) max_sh_z_l2 = zgm[0];
                    if (zgm[1] > max_sh_z_l2) max_sh_z_l2 = zgm[1];
                }
                if (sh_zb_l2) {
                    sh_zb_l2[2 * sh + 0] = zbm[0]; sh_zb_l2[2 * sh + 1] = zbm[1];
                    if (zbm[0] > max_sh_z_l2) max_sh_z_l2 = zbm[0];
                    if (zbm[1] > max_sh_z_l2) max_sh_z_l2 = zbm[1];
                }
            }
        }

        const double abs_rho1 = fabs(rho1);
        const double a1_H_max = eng->need_gaunt
                                    ? fmax(fabs(a1_H[0]), fmax(fabs(a1_H[1]), fabs(a1_H[2])))
                                    : 0.0;
        const int want_pt_hc = eng->need_coul && (abs_rho1 > 0.0) &&
                               (abs_rho1 * eng->mol_hc_cap >= 0.01 * pt_err_tol);
        const int want_pt_hg = eng->need_gaunt && (a1_H_max > 0.0) &&
                               (a1_H_max * eng->mol_hg_cap >= 0.01 * pt_err_tol);
        if (!want_pt_hc && !want_pt_hg && max_sh_y_l2 == 0.0 && max_sh_z_l2 == 0.0) {
            continue;
        }

        double phi_H_c = 0.0;
        double pot_H_g[3] = {0.0, 0.0, 0.0};
        double bk_H[3] = {0.0, 0.0, 0.0};
        double u_c_xc = 0.0, u_g_xc = 0.0, u_b_ret_xc = 0.0;

        int32_t cur_sc = -2, sc_ca_built = 0, sc_ga_built = 0, sc_mc_built = 0, sc_mk_built = 0;
        double sc_Xc = 0.0, sc_Yc = 0.0, sc_Zc = 0.0, sc_R2c = 0.0;

        for (size_t sp_i = 0; sp_i < eng->n_sp_pairs; ++sp_i) {
            const qtaim_4c_sp_pair *sp = &eng->sp_pairs[sp_i];
            const int32_t sa = sp->sa, sb = sp->sb;
            if (sp->sc_center_idx != cur_sc) {
                cur_sc = sp->sc_center_idx;
                sc_ca_built = 0; sc_ga_built = 0; sc_mc_built = 0; sc_mk_built = 0;
                if (cur_sc >= 0) {
                    const double *cc = eng->sc_center_xyz + (size_t)cur_sc * 3u;
                    sc_Xc = cc[0] - pt[0]; sc_Yc = cc[1] - pt[1]; sc_Zc = cc[2] - pt[2];
                    sc_R2c = sc_Xc * sc_Xc + sc_Yc * sc_Yc + sc_Zc * sc_Zc;
                }
            }
            const int do_h_c = sp->has_h_coul && want_pt_hc && (abs_rho1 * sp->h_c_cap >= 0.1 * sp_skip_tol);
            const int do_h_g = sp->has_h_gaunt && want_pt_hg && (a1_H_max * sp->h_g_cap >= 0.1 * sp_skip_tol);
            const int has_y_ll = sp->has_ll && eng->need_coul && (sh_y_l2[2 * sa] > 0.0 && sh_y_l2[2 * sb] > 0.0);
            const int has_y_ss = sp->has_ss && eng->need_coul && (sh_y_l2[2 * sa + 1] > 0.0 && sh_y_l2[2 * sb + 1] > 0.0);
            const int has_z_ll = have_k2 && sp->has_ll && eng->need_coul &&
                                 (eng->sh_ck2_l2[2 * sa] > 0.0 && sh_z0_l2[2 * sb] > 0.0);
            const int has_z_ss = have_k2 && sp->has_ss && eng->need_coul &&
                                 (eng->sh_ck2_l2[2 * sa + 1] > 0.0 && sh_z0_l2[2 * sb + 1] > 0.0);
            const int has_y_ls = sp->has_ls && eng->need_gaunt &&
                                 ((sh_y_l2[2 * sa] > 0.0 && sh_y_l2[2 * sb + 1] > 0.0) ||
                                  (sh_y_l2[2 * sa + 1] > 0.0 && sh_y_l2[2 * sb] > 0.0));
            const int has_z_ls_g = have_k2 && sp->has_ls && eng->need_gaunt &&
                                   ((eng->sh_ck2_l2[2 * sa] > 0.0 && sh_zg_l2[2 * sb + 1] > 0.0) ||
                                    (eng->sh_ck2_l2[2 * sa + 1] > 0.0 && sh_zg_l2[2 * sb] > 0.0));
            const int has_z_ls_b = have_k2 && sp->has_ls && eng->need_breit &&
                                   ((eng->sh_ck2_l2[2 * sa] > 0.0 && sh_zb_l2[2 * sb + 1] > 0.0) ||
                                    (eng->sh_ck2_l2[2 * sa + 1] > 0.0 && sh_zb_l2[2 * sb] > 0.0));
            const int has_z_ls = has_z_ls_g || has_z_ls_b;
            if (!do_h_c && !do_h_g && !has_y_ll && !has_y_ss && !has_z_ll && !has_z_ss && !has_y_ls && !has_z_ls) {
                continue;
            }

            const int is_sc_far = (cur_sc >= 0) && (sc_R2c > 0.0) && ((sp->p * sc_R2c) >= QTAIM_4C_IQA_ASYM_T);
            double bound_c = 0.0, bound_ls_c = 0.0, bound_ls_k = 0.0;
            int need_ll_ex = 0, need_ll_k2 = 0, need_ss_ex = 0, need_ss_k2 = 0;
            int need_ls_ex_g = 0, need_ls_k2_g = 0, need_ls_ex_b = 0, need_ls_k2_b = 0;
            double inv2p_pow[10] = {0.0};

            if (is_sc_far) {
                const double Rc = sqrt(sc_R2c), invR2c = 1.0 / sc_R2c;
                if (!sc_ca_built) {
                    int32_t max_ca_L = eng->sc_max_mc[cur_sc];
                    if (eng->need_breit && eng->sc_max_lls[cur_sc] >= 0 && eng->sc_max_lls[cur_sc] + 2 > max_ca_L) {
                        max_ca_L = eng->sc_max_lls[cur_sc] + 2;
                    }
                    qtaim_4c_asymptotic_seeds(max_ca_L, 0, Rc, invR2c, 1.0, 0.0, 0, seed, NULL);
                    qtaim_hermite_seeded_R(max_ca_L, sc_Xc, sc_Yc, sc_Zc, seed, sc_CA);
                    int32_t rpos = 0;
                    for (int32_t deg = 0; deg <= max_ca_L; ++deg) {
                        int32_t nd = (deg + 1) * (deg + 2) / 2;
                        double mr = 0.0;
                        for (int32_t j = 0; j < nd; ++j) {
                            double a = fabs(sc_CA[rpos++]);
                            if (a > mr) mr = a;
                        }
                        sc_deg_CA[deg] = mr;
                    }
                    sc_ca_built = 1;
                }
                if (eng->need_breit && eng->sc_max_lls[cur_sc] >= 0 && !sc_ga_built &&
                    (do_h_g || has_y_ls || has_z_ls_b)) {
                    int32_t max_ga_L = eng->sc_max_lls[cur_sc] + 2;
                    qtaim_4c_asymptotic_seeds(0, max_ga_L, Rc, invR2c, 1.0, 0.0, 1, seed, seed_k);
                    qtaim_hermite_seeded_R(max_ga_L, sc_Xc, sc_Yc, sc_Zc, seed_k, sc_GA);
                    int32_t kpos = 0;
                    for (int32_t deg = 0; deg <= max_ga_L; ++deg) {
                        int32_t nd = (deg + 1) * (deg + 2) / 2;
                        double mr = 0.0;
                        for (int32_t j = 0; j < nd; ++j) {
                            double a = fabs(sc_GA[kpos++]);
                            if (a > mr) mr = a;
                        }
                        sc_deg_GA[deg] = mr;
                    }
                    sc_ga_built = 1;
                }
                const double inv_p32 = sp->inv_p32;
                const double inv_2p = sp->inv_2p;
                if (do_h_c) {
                    int32_t n_tuv_c = eng->tuv_lut[sp->L_c + 1][0][0];
                    phi_H_c += inv_p32 * qtaim_4c_dot(eng->h_coul_tab + sp->h_off, sc_CA, n_tuv_c);
                }
                if (do_h_g) {
                    const double * restrict hx = eng->h_jx_tab + sp->h_off;
                    const double * restrict hy = eng->h_jy_tab + sp->h_off;
                    const double * restrict hz = eng->h_jz_tab + sp->h_off;
                    int32_t n_tuv_ls = eng->tuv_lut[sp->L_ls + 1][0][0];
                    double hx_c = 0.0, hy_c = 0.0, hz_c = 0.0;
                    for (int32_t tuv = 0; tuv < n_tuv_ls; ++tuv) {
                        double cv = sc_CA[tuv];
                        hx_c += hx[tuv] * cv; hy_c += hy[tuv] * cv; hz_c += hz[tuv] * cv;
                    }
                    pot_H_g[0] += inv_p32 * hx_c; pot_H_g[1] += inv_p32 * hy_c; pot_H_g[2] += inv_p32 * hz_c;
                    if (eng->need_breit) {
                        double bg0 = 0.0, bg1 = 0.0, bg2 = 0.0, bc0 = 0.0, bc1 = 0.0, bc2 = 0.0;
                        for (int32_t t = 0; t <= sp->L_ls; ++t) {
                            for (int32_t u = 0; u <= sp->L_ls - t; ++u) {
                                for (int32_t v = 0; v <= sp->L_ls - t - u; ++v) {
                                    uint16_t hid = eng->tuv_lut[t][u][v];
                                    double h0 = hx[hid], h1 = hy[hid], h2 = hz[hid];
                                    if (h0 == 0.0 && h1 == 0.0 && h2 == 0.0) continue;
                                    uint16_t ixx = eng->tuv_lut[t + 2][u][v], ixy = eng->tuv_lut[t + 1][u + 1][v];
                                    uint16_t ixz = eng->tuv_lut[t + 1][u][v + 1], iyy = eng->tuv_lut[t][u + 2][v];
                                    uint16_t iyz = eng->tuv_lut[t][u + 1][v + 1], izz = eng->tuv_lut[t][u][v + 2];
                                    bg0 += h0 * sc_GA[ixx] + h1 * sc_GA[ixy] + h2 * sc_GA[ixz];
                                    bg1 += h0 * sc_GA[ixy] + h1 * sc_GA[iyy] + h2 * sc_GA[iyz];
                                    bg2 += h0 * sc_GA[ixz] + h1 * sc_GA[iyz] + h2 * sc_GA[izz];
                                    bc0 += h0 * sc_CA[ixx] + h1 * sc_CA[ixy] + h2 * sc_CA[ixz];
                                    bc1 += h0 * sc_CA[ixy] + h1 * sc_CA[iyy] + h2 * sc_CA[iyz];
                                    bc2 += h0 * sc_CA[ixz] + h1 * sc_CA[iyz] + h2 * sc_CA[izz];
                                }
                            }
                        }
                        bk_H[0] += inv_p32 * (bg0 + inv_2p * bc0);
                        bk_H[1] += inv_p32 * (bg1 + inv_2p * bc1);
                        bk_H[2] += inv_p32 * (bg2 + inv_2p * bc2);
                    }
                }
                for (int32_t deg = 0; deg <= sp->L_c && deg <= QTAIM_MAX_LPAIR; ++deg) {
                    bound_c += sp->e_deg_c[deg] * sc_deg_CA[deg];
                }
                bound_c *= inv_p32;
                if (has_y_ls || has_z_ls) {
                    for (int32_t deg = 0; deg <= sp->L_ls && deg <= QTAIM_MAX_LPAIR; ++deg) {
                        bound_ls_c += sp->e_deg_ls[deg] * sc_deg_CA[deg];
                    }
                    bound_ls_c *= inv_p32;
                    if (eng->need_breit) {
                        for (int32_t deg = 0; deg <= sp->L_ls && deg <= QTAIM_MAX_LPAIR; ++deg) {
                            bound_ls_k += sp->e_deg_ls[deg] * (sc_deg_GA[deg + 2] + inv_2p * sc_deg_CA[deg + 2]);
                        }
                        bound_ls_k *= inv_p32;
                    }
                }
            } else {
                double X_PC = sp->P[0] - pt[0], Y_PC = sp->P[1] - pt[1], Z_PC = sp->P[2] - pt[2];
                double p = sp->p;
                double R2 = X_PC * X_PC + Y_PC * Y_PC + Z_PC * Z_PC;
                double T = p * R2;
                const int32_t need_rk_raw = eng->need_breit && (do_h_g || (eng->need_gaunt && (has_y_ls || has_z_ls_b)));
                const int32_t L_top_rk = sp->L_ls + 2;
                const int32_t L_rc_need = (do_h_g || has_y_ls || has_z_ls_g) ? sp->L_pair : sp->L_c;
                if (T >= QTAIM_4C_IQA_ASYM_T && R2 > 0.0) {
                    qtaim_4c_asymptotic_seeds(L_rc_need, L_top_rk, sqrt(R2), 1.0 / R2, sp->inv_p32, sp->inv_2p,
                                              need_rk_raw, seed, seed_k);
                    qtaim_hermite_seeded_R(L_rc_need, X_PC, Y_PC, Z_PC, seed, RC);
                    if (need_rk_raw) qtaim_hermite_seeded_R(L_top_rk, X_PC, Y_PC, Z_PC, seed_k, RK);
                } else {
                    const int32_t L_boys = need_rk_raw ? (L_top_rk > L_rc_need ? L_top_rk : L_rc_need) : L_rc_need;
                    qtaim_boys_vec(L_boys, T, F);
                    double prefC = QTAIM_TWO_PI / p, m2p = 1.0;
                    for (int32_t n = 0; n <= L_rc_need; ++n) {
                        seed[n] = prefC * m2p * F[n];
                        m2p *= (-2.0 * p);
                    }
                    qtaim_hermite_seeded_R(L_rc_need, X_PC, Y_PC, Z_PC, seed, RC);
                    if (need_rk_raw) {
                        double prefK = -QTAIM_PI / (p * p);
                        seed[0] = prefK * (-((2.0 * T + 1.0) * F[0] + exp(-T)));
                        double m2pk = -2.0 * p;
                        for (int32_t n = 1; n <= L_top_rk; ++n) {
                            seed[n] = prefK * m2pk * (F[n - 1] - F[n]);
                            m2pk *= (-2.0 * p);
                        }
                        qtaim_hermite_seeded_R(L_top_rk, X_PC, Y_PC, Z_PC, seed, RK);
                    }
                }
                if (do_h_c && do_h_g) {
                    const double * restrict hc = eng->h_coul_tab + sp->h_off;
                    const double * restrict hx = eng->h_jx_tab + sp->h_off;
                    const double * restrict hy = eng->h_jy_tab + sp->h_off;
                    const double * restrict hz = eng->h_jz_tab + sp->h_off;
                    for (int32_t tuv = 0; tuv < sp->n_tuv; ++tuv) {
                        double rc_v = RC[tuv];
                        phi_H_c += hc[tuv] * rc_v;
                        pot_H_g[0] += hx[tuv] * rc_v;
                        pot_H_g[1] += hy[tuv] * rc_v;
                        pot_H_g[2] += hz[tuv] * rc_v;
                    }
                } else if (do_h_c) {
                    phi_H_c += qtaim_4c_dot(eng->h_coul_tab + sp->h_off, RC, sp->n_tuv);
                } else if (do_h_g) {
                    const double * restrict hx = eng->h_jx_tab + sp->h_off;
                    const double * restrict hy = eng->h_jy_tab + sp->h_off;
                    const double * restrict hz = eng->h_jz_tab + sp->h_off;
                    for (int32_t tuv = 0; tuv < sp->n_tuv; ++tuv) {
                        double rc_v = RC[tuv];
                        pot_H_g[0] += hx[tuv] * rc_v; pot_H_g[1] += hy[tuv] * rc_v; pot_H_g[2] += hz[tuv] * rc_v;
                    }
                }
                if (eng->need_breit && do_h_g) {
                    for (int32_t t = 0; t <= sp->L_ls; ++t) {
                        for (int32_t u = 0; u <= sp->L_ls - t; ++u) {
                            for (int32_t v = 0; v <= sp->L_ls - t - u; ++v) {
                                size_t hid = sp->h_off + (size_t)eng->tuv_lut[t][u][v];
                                double h0 = eng->h_jx_tab[hid], h1 = eng->h_jy_tab[hid], h2 = eng->h_jz_tab[hid];
                                if (h0 == 0.0 && h1 == 0.0 && h2 == 0.0) continue;
                                double rxx = RK[eng->tuv_lut[t + 2][u][v]];
                                double rxy = RK[eng->tuv_lut[t + 1][u + 1][v]];
                                double rxz = RK[eng->tuv_lut[t + 1][u][v + 1]];
                                double ryy = RK[eng->tuv_lut[t][u + 2][v]];
                                double ryz = RK[eng->tuv_lut[t][u + 1][v + 1]];
                                double rzz = RK[eng->tuv_lut[t][u][v + 2]];
                                bk_H[0] += h0 * rxx + h1 * rxy + h2 * rxz;
                                bk_H[1] += h0 * rxy + h1 * ryy + h2 * ryz;
                                bk_H[2] += h0 * rxz + h1 * ryz + h2 * rzz;
                            }
                        }
                    }
                }
                double deg_rc[QTAIM_MAX_LPAIR + 1] = {0};
                int32_t rpos = 0;
                for (int32_t deg = 0; deg <= L_rc_need && deg <= QTAIM_MAX_LPAIR; ++deg) {
                    int32_t nd = (deg + 1) * (deg + 2) / 2;
                    double mr = 0.0;
                    for (int32_t j = 0; j < nd; ++j) {
                        double a = fabs(RC[rpos++]);
                        if (a > mr) mr = a;
                    }
                    deg_rc[deg] = mr;
                }
                for (int32_t deg = 0; deg <= sp->L_c && deg <= QTAIM_MAX_LPAIR; ++deg) {
                    bound_c += sp->e_deg_c[deg] * deg_rc[deg];
                }
                if (has_y_ls || has_z_ls) {
                    for (int32_t deg = 0; deg <= sp->L_ls && deg <= QTAIM_MAX_LPAIR; ++deg) {
                        bound_ls_c += sp->e_deg_ls[deg] * deg_rc[deg];
                    }
                    if (eng->need_breit) {
                        double deg_rk[QTAIM_MAX_LPAIR + 3] = {0};
                        int32_t kpos = 0;
                        for (int32_t deg = 0; deg <= sp->L_ls + 2 && deg <= QTAIM_MAX_LPAIR + 2; ++deg) {
                            int32_t nd = (deg + 1) * (deg + 2) / 2;
                            double mr = 0.0;
                            for (int32_t j = 0; j < nd; ++j) {
                                double a = fabs(RK[kpos++]);
                                if (a > mr) mr = a;
                            }
                            deg_rk[deg] = mr;
                        }
                        for (int32_t deg = 0; deg <= sp->L_ls && deg <= QTAIM_MAX_LPAIR; ++deg) {
                            bound_ls_k += sp->e_deg_ls[deg] * deg_rk[deg + 2];
                        }
                    }
                }
            }

            /* Exact Cauchy-Schwarz shell screening separated per operator (C, G, B) */
            const double scale_ll = sp->sym_mult * (double)sp->n_pp_ll * bound_c;
            const double scale_ss = sp->sym_mult * (double)sp->n_pp_ss * bound_c;
            need_ll_ex = has_y_ll && (scale_ll * sh_y_l2[2 * sa] * sh_y_l2[2 * sb]) >= sp_skip_tol;
            need_ll_k2 = has_z_ll && (scale_ll * eng->sh_ck2_l2[2 * sa] * sh_z0_l2[2 * sb]) >= sp_skip_tol;
            need_ss_ex = has_y_ss && (scale_ss * sh_y_l2[2 * sa + 1] * sh_y_l2[2 * sb + 1]) >= sp_skip_tol;
            need_ss_k2 = has_z_ss && (scale_ss * eng->sh_ck2_l2[2 * sa + 1] * sh_z0_l2[2 * sb + 1]) >= sp_skip_tol;
            const int need_ll = need_ll_ex || need_ll_k2;
            const int need_ss = need_ss_ex || need_ss_k2;

            if (has_y_ls) {
                double g_ls = sh_g_l2[2 * sa] * sh_y_l2[2 * sb + 1] + sh_g_l2[2 * sa + 1] * sh_y_l2[2 * sb];
                need_ls_ex_g = (sp->sym_mult * (double)sp->n_pp_ls * bound_ls_c * g_ls) >= sp_skip_tol;
                if (eng->need_breit) {
                    double b_ls = sh_y_l2[2 * sa] * sh_y_l2[2 * sb + 1] + sh_y_l2[2 * sa + 1] * sh_y_l2[2 * sb];
                    need_ls_ex_b = (0.5 * sp->sym_mult * (double)sp->n_pp_ls * 7.5 * bound_ls_k * b_ls) >= sp_skip_tol;
                }
            }
            if (has_z_ls) {
                if (has_z_ls_g) {
                    double kg_ls = eng->sh_ck2_l2[2 * sa] * sh_zg_l2[2 * sb + 1] +
                                   eng->sh_ck2_l2[2 * sa + 1] * sh_zg_l2[2 * sb];
                    need_ls_k2_g = (sp->sym_mult * (double)sp->n_pp_ls * bound_ls_c * kg_ls) >= sp_skip_tol;
                }
                if (has_z_ls_b) {
                    double kb_ls = eng->sh_ck2_l2[2 * sa] * sh_zb_l2[2 * sb + 1] +
                                   eng->sh_ck2_l2[2 * sa + 1] * sh_zb_l2[2 * sb];
                    need_ls_k2_b = (0.5 * sp->sym_mult * (double)sp->n_pp_ls * 4.5 * bound_ls_k * kb_ls) >= sp_skip_tol;
                }
            }
            const int need_ls_g = need_ls_ex_g || need_ls_k2_g;
            const int need_ls_b = need_ls_ex_b || need_ls_k2_b;
            const int need_ls   = need_ls_g || need_ls_b;
            if (!need_ll && !need_ss && !need_ls) continue;

            size_t sx = qtaim_4c_iqa_e1d_stride(sp->max_la[0], sp->max_lb[0]);
            size_t sy = qtaim_4c_iqa_e1d_stride(sp->max_la[1], sp->max_lb[1]);
            const double *ex_tab = eng->e_tab + sp->e_off;
            const double *ey_tab = ex_tab + sx;
            const double *ez_tab = ey_tab + sy;
            const int32_t ntx = sp->max_la[0] + sp->max_lb[0] + 1;
            const int32_t nty = sp->max_la[1] + sp->max_lb[1] + 1;
            const int32_t ntz = sp->max_la[2] + sp->max_lb[2] + 1;

            const int can_geom_1d = !is_sc_far && (sp->n_prim_pairs > 2u && sp->L_pair <= 12 &&
                                                   sp->max_la[0] <= 6 && sp->max_la[1] <= 6 && sp->max_la[2] <= 6 &&
                                                   sp->max_lb[0] <= 6 && sp->max_lb[1] <= 6 && sp->max_lb[2] <= 6);
            int can_1d_c = 0, can_1d_b = 0;
            int8_t ls_a_map[49], ls_b_map[49];
            int32_t n_ls_b = 0;
            const double pp_ex_env_c = sp->sym_mult * bound_c;
            const double env_ls_c = sp->sym_mult * bound_ls_c;
            const double env_ls_b = 0.5 * sp->sym_mult * bound_ls_k;

            if (is_sc_far) {
                if ((need_ll || need_ss || need_ls_g) && !sc_mc_built) {
                    qtaim_4c_build_sc_mc(eng->sc_max_mc[cur_sc], eng->E_dimless, sc_CA, eng->tuv_lut, sc_mc);
                    sc_mc_built = 1;
                }
                if (need_ls_b && !sc_mk_built) {
                    qtaim_4c_build_sc_mk(eng->sc_max_lls[cur_sc], eng->E_dimless, sc_CA, sc_GA, eng->tuv_lut, sc_mk);
                    sc_mk_built = 1;
                }
                inv2p_pow[0] = 1.0;
                for (int32_t k = 1; k < 10; ++k) inv2p_pow[k] = inv2p_pow[k - 1] * sp->inv_2p;
            } else if (can_geom_1d) {
                uint64_t act_ayz_c = 0, act_byz_c = 0, act_ayz_b = 0, act_byz_b = 0;
                uint8_t act_lza_c = 0, act_lzb_c = 0, act_lza_b = 0, act_lzb_b = 0;
                uint32_t n_act_c = 0, n_act_b = 0;
                int has_act_ls_c = 0;

                for (int grp = 0; grp < 2; ++grp) {
                    const int do_ex = (grp == 0) ? need_ll_ex : need_ss_ex;
                    const int do_k2 = (grp == 0) ? need_ll_k2 : need_ss_k2;
                    if (!do_ex && !do_k2) continue;
                    const size_t beg_k = sp->prim_pair_off + ((grp == 0) ? 0u : (size_t)sp->n_pp_ll);
                    const size_t end_k = beg_k + (size_t)((grp == 0) ? sp->n_pp_ll : sp->n_pp_ss);
                    for (size_t k = beg_k; k < end_k; ++k) {
                        const qtaim_4c_prim_pair *pp = &eng->prim_pairs[k];
                        const int do_ex_pp = do_ex && (pp_ex_env_c * prim_y_l2[pp->ap] * prim_y_l2[pp->bp] >= pp_pre_tol);
                        const int do_k2_pp = do_k2 && pp->is_k2 &&
                                             (pp_ex_env_c * eng->prim_ck2_l2[pp->kap] * prim_z0_l2[pp->kbp] >= pp_pre_tol);
                        if (!do_ex_pp && !do_k2_pp) continue;
                        ++n_act_c;
                        act_ayz_c |= (UINT64_C(1) << ((int32_t)pp->lya * 7 + (int32_t)pp->lza));
                        act_byz_c |= (UINT64_C(1) << ((int32_t)pp->lyb * 7 + (int32_t)pp->lzb));
                        act_lza_c |= (uint8_t)(1u << pp->lza);
                        act_lzb_c |= (uint8_t)(1u << pp->lzb);
                    }
                }
                if (need_ls) {
                    const size_t beg_k = sp->prim_pair_off + (size_t)sp->n_pp_ll + (size_t)sp->n_pp_ss;
                    const size_t end_k = sp->prim_pair_off + (size_t)sp->n_prim_pairs;
                    for (size_t k = beg_k; k < end_k; ++k) {
                        const qtaim_4c_prim_pair *pp = &eng->prim_pairs[k];
                        const int do_pp_ex_g = need_ls_ex_g && (env_ls_c * prim_g_l2[pp->ap] * prim_y_l2[pp->bp] >= pp_pre_tol);
                        const int do_pp_k2_g = need_ls_k2_g && pp->is_k2 &&
                                               (env_ls_c * eng->prim_ck2_l2[pp->kap] * prim_zg_l2[pp->kbp] >= pp_pre_tol);
                        const int do_pp_ex_b = need_ls_ex_b && (7.5 * env_ls_b * prim_y_l2[pp->ap] * prim_y_l2[pp->bp] >= pp_pre_tol);
                        const int do_pp_k2_b = need_ls_k2_b && pp->is_k2 &&
                                               (4.5 * env_ls_b * eng->prim_ck2_l2[pp->kap] * prim_zb_l2[pp->kbp] >= pp_pre_tol);
                        if (do_pp_ex_g || do_pp_k2_g) {
                            ++n_act_c;
                            has_act_ls_c = 1;
                            act_ayz_c |= (UINT64_C(1) << ((int32_t)pp->lya * 7 + (int32_t)pp->lza));
                            act_byz_c |= (UINT64_C(1) << ((int32_t)pp->lyb * 7 + (int32_t)pp->lzb));
                            act_lza_c |= (uint8_t)(1u << pp->lza);
                            act_lzb_c |= (uint8_t)(1u << pp->lzb);
                        }
                        if (do_pp_ex_b || do_pp_k2_b) {
                            ++n_act_b;
                            act_ayz_b |= (UINT64_C(1) << ((int32_t)pp->lya * 7 + (int32_t)pp->lza));
                            act_byz_b |= (UINT64_C(1) << ((int32_t)pp->lyb * 7 + (int32_t)pp->lzb));
                            act_lza_b |= (uint8_t)(1u << pp->lza);
                            act_lzb_b |= (uint8_t)(1u << pp->lzb);
                        }
                    }
                }
                if (n_act_c == 0u && n_act_b == 0u) continue;

                can_1d_c = (n_act_c > 4u);
                can_1d_b = (n_act_b > 8u);
                if (can_1d_c) {
                    const int32_t L_top_c = has_act_ls_c ? sp->L_pair : sp->L_c;
                    const int32_t mt_c = (L_top_c == sp->L_pair) ? (sp->max_la[0] + sp->max_lb[0])
                                                                 : (sp->max_c_la[0] + sp->max_c_lb[0]);
                    const int32_t mu_c = (L_top_c == sp->L_pair) ? (sp->max_la[1] + sp->max_lb[1])
                                                                 : (sp->max_c_la[1] + sp->max_c_lb[1]);
                    const uint64_t mask_ayz_all = act_ayz_c;
                    const uint64_t mask_byz_all = act_byz_c;
                    const uint8_t mask_lza_all = act_lza_c;
                    const uint8_t mask_lzb_all = act_lzb_c;
                    const int32_t sp_max_lz_c = sp->max_la[2] + sp->max_lb[2];
                    const int32_t v_cap_c = sp_max_lz_c < L_top_c ? sp_max_lz_c : L_top_c;

                    for (int32_t v = 0; v <= v_cap_c; ++v) {
                        int32_t u_lim = L_top_c - v;
                        if (mu_c < u_lim) u_lim = mu_c;
                        for (int32_t u = 0; u <= u_lim; ++u) {
                            int32_t t_lim = L_top_c - v - u;
                            if (mt_c < t_lim) t_lim = mt_c;
                            double * restrict dst = ws1d->rc_vut[v][u];
                            for (int32_t t = 0; t <= t_lim; ++t) dst[t] = RC[eng->tuv_lut[t][u][v]];
                        }
                    }
                    for (int32_t lza = 0; lza <= sp->max_la[2]; ++lza) {
                        if (!(mask_lza_all & (uint8_t)(1u << lza))) continue;
                        for (int32_t lzb = 0; lzb <= sp->max_lb[2]; ++lzb) {
                            if (!(mask_lzb_all & (uint8_t)(1u << lzb))) continue;
                            const double * restrict ez_row = ez_tab + ((size_t)lza * (size_t)(sp->max_lb[2] + 1) + (size_t)lzb) * (size_t)ntz;
                            int32_t vmax = lza + lzb;
                            if (vmax > L_top_c) vmax = L_top_c;
                            double ez0 = ez_row[0];
                            for (int32_t u = 0; u <= mu_c && u <= L_top_c; ++u) {
                                int32_t t_lim = L_top_c - u;
                                if (mt_c < t_lim) t_lim = mt_c;
                                double * restrict czu = ws1d->cz[lza][lzb][u];
                                const double * restrict rcu = ws1d->rc_vut[0][u];
                                for (int32_t t = 0; t <= t_lim; ++t) czu[t] = ez0 * rcu[t];
                            }
                            for (int32_t v = 1; v <= vmax; ++v) {
                                double ezv = ez_row[v];
                                if (ezv == 0.0) continue;
                                int32_t u_lim = L_top_c - v;
                                if (mu_c < u_lim) u_lim = mu_c;
                                for (int32_t u = 0; u <= u_lim; ++u) {
                                    int32_t t_lim = L_top_c - v - u;
                                    if (mt_c < t_lim) t_lim = mt_c;
                                    double * restrict czu = ws1d->cz[lza][lzb][u];
                                    const double * restrict rcu = ws1d->rc_vut[v][u];
                                    for (int32_t t = 0; t <= t_lim; ++t) czu[t] += ezv * rcu[t];
                                }
                            }
                        }
                    }
                    for (int32_t lya = 0; lya <= sp->max_la[1]; ++lya) {
                        for (int32_t lza = 0; lza <= sp->max_la[2]; ++lza) {
                            int32_t ayz = lya * 7 + lza;
                            if (!(mask_ayz_all & (UINT64_C(1) << ayz))) continue;
                            for (int32_t lyb = 0; lyb <= sp->max_lb[1]; ++lyb) {
                                for (int32_t lzb = 0; lzb <= sp->max_lb[2]; ++lzb) {
                                    int32_t byz = lyb * 7 + lzb;
                                    if (!(mask_byz_all & (UINT64_C(1) << byz))) continue;
                                    const double * restrict ey_row = ey_tab + ((size_t)lya * (size_t)(sp->max_lb[1] + 1) + (size_t)lyb) * (size_t)nty;
                                    int32_t umax = lya + lyb;
                                    int32_t tmax_rem = L_top_c - (lya + lza + lyb + lzb);
                                    if (tmax_rem < 0) continue;
                                    if (tmax_rem > mt_c) tmax_rem = mt_c;
                                    double * restrict czy_ab = ws1d->czy[ayz][byz];
                                    {
                                        double ey0 = ey_row[0];
                                        const double * restrict cz0 = ws1d->cz[lza][lzb][0];
                                        for (int32_t t = 0; t <= tmax_rem; ++t) czy_ab[t] = ey0 * cz0[t];
                                    }
                                    for (int32_t u = 1; u <= umax && u <= L_top_c; ++u) {
                                        double eyu = ey_row[u];
                                        if (eyu == 0.0) continue;
                                        int32_t t_lim = L_top_c - u;
                                        if (tmax_rem < t_lim) t_lim = tmax_rem;
                                        const double * restrict czu = ws1d->cz[lza][lzb][u];
                                        for (int32_t t = 0; t <= t_lim; ++t) czy_ab[t] += eyu * czu[t];
                                    }
                                }
                            }
                        }
                    }
                }

                if (can_1d_b) {
                    const int32_t l_ls = sp->L_ls;
                    const int32_t l_top_b = l_ls + 2;
                    const int32_t mt_ls = sp->max_ls_la[0] + sp->max_ls_lb[0];
                    const int32_t mu_ls = sp->max_ls_la[1] + sp->max_ls_lb[1];
                    const int32_t vmax_ls = sp->max_ls_la[2] + sp->max_ls_lb[2];
                    int32_t v_rk_cap = vmax_ls + 2;
                    if (v_rk_cap > l_top_b) v_rk_cap = l_top_b;
                    for (int32_t v = 0; v <= v_rk_cap; ++v) {
                        int32_t U_lim = l_top_b - v;
                        if (mu_ls + 2 < U_lim) U_lim = mu_ls + 2;
                        for (int32_t U = 0; U <= U_lim; ++U) {
                            int32_t T_lim = l_top_b - v - U;
                            if (mt_ls + 2 < T_lim) T_lim = mt_ls + 2;
                            double * restrict dst = ws1d->rk_vut[v][U];
                            for (int32_t T_i = 0; T_i <= T_lim; ++T_i) {
                                dst[T_i] = RK[eng->tuv_lut[T_i][U][v]];
                            }
                        }
                    }
                    for (int32_t lza = 0; lza <= sp->max_ls_la[2]; ++lza) {
                        if (!(act_lza_b & (uint8_t)(1u << lza))) continue;
                        for (int32_t lzb = 0; lzb <= sp->max_ls_lb[2]; ++lzb) {
                            if (!(act_lzb_b & (uint8_t)(1u << lzb))) continue;
                            const double * restrict ez_row = ez_tab + ((size_t)lza * (size_t)(sp->max_lb[2] + 1) + (size_t)lzb) * (size_t)ntz;
                            int32_t vmax = lza + lzb;
                            if (vmax > l_ls) vmax = l_ls;
                            double ez0 = ez_row[0];
                            for (int32_t U = 0; U <= mu_ls + 2 && U <= l_top_b; ++U) {
                                int32_t T_lim0 = l_top_b - U;
                                if (mt_ls + 2 < T_lim0) T_lim0 = mt_ls + 2;
                                double * restrict kz0u = ws1d->kz[lza][lzb][0][U];
                                const double * restrict rku0 = ws1d->rk_vut[0][U];
                                for (int32_t T_i = 0; T_i <= T_lim0; ++T_i) kz0u[T_i] = ez0 * rku0[T_i];

                                if (1 <= l_top_b - U) {
                                    int32_t T_lim1 = l_top_b - 1 - U;
                                    if (mt_ls + 1 < T_lim1) T_lim1 = mt_ls + 1;
                                    double * restrict kz1u = ws1d->kz[lza][lzb][1][U];
                                    const double * restrict rku1 = ws1d->rk_vut[1][U];
                                    for (int32_t T_i = 0; T_i <= T_lim1; ++T_i) kz1u[T_i] = ez0 * rku1[T_i];
                                }
                                if (2 <= l_top_b - U) {
                                    int32_t T_lim2 = l_top_b - 2 - U;
                                    if (mt_ls < T_lim2) T_lim2 = mt_ls;
                                    double * restrict kz2u = ws1d->kz[lza][lzb][2][U];
                                    const double * restrict rku2 = ws1d->rk_vut[2][U];
                                    for (int32_t T_i = 0; T_i <= T_lim2; ++T_i) kz2u[T_i] = ez0 * rku2[T_i];
                                }
                            }
                            for (int32_t v = 1; v <= vmax; ++v) {
                                double ezv = ez_row[v];
                                if (ezv == 0.0) continue;
                                int32_t U_lim0 = l_top_b - v;
                                if (mu_ls + 2 < U_lim0) U_lim0 = mu_ls + 2;
                                for (int32_t U = 0; U <= U_lim0; ++U) {
                                    int32_t T_lim0 = l_top_b - v - U;
                                    if (mt_ls + 2 < T_lim0) T_lim0 = mt_ls + 2;
                                    double * restrict kz0u = ws1d->kz[lza][lzb][0][U];
                                    const double * restrict rku0 = ws1d->rk_vut[v][U];
                                    for (int32_t T_i = 0; T_i <= T_lim0; ++T_i) kz0u[T_i] += ezv * rku0[T_i];
                                }
                                if (v + 1 <= l_top_b) {
                                    int32_t U_lim1 = l_top_b - v - 1;
                                    if (mu_ls + 1 < U_lim1) U_lim1 = mu_ls + 1;
                                    for (int32_t U = 0; U <= U_lim1; ++U) {
                                        int32_t T_lim1 = l_top_b - v - 1 - U;
                                        if (mt_ls + 1 < T_lim1) T_lim1 = mt_ls + 1;
                                        double * restrict kz1u = ws1d->kz[lza][lzb][1][U];
                                        const double * restrict rku1 = ws1d->rk_vut[v + 1][U];
                                        for (int32_t T_i = 0; T_i <= T_lim1; ++T_i) kz1u[T_i] += ezv * rku1[T_i];
                                    }
                                }
                                if (v + 2 <= l_top_b) {
                                    int32_t U_lim2 = l_top_b - v - 2;
                                    if (mu_ls < U_lim2) U_lim2 = mu_ls;
                                    for (int32_t U = 0; U <= U_lim2; ++U) {
                                        int32_t T_lim2 = l_top_b - v - 2 - U;
                                        if (mt_ls < T_lim2) T_lim2 = mt_ls;
                                        double * restrict kz2u = ws1d->kz[lza][lzb][2][U];
                                        const double * restrict rku2 = ws1d->rk_vut[v + 2][U];
                                        for (int32_t T_i = 0; T_i <= T_lim2; ++T_i) kz2u[T_i] += ezv * rku2[T_i];
                                    }
                                }
                            }
                        }
                    }

                    int32_t n_ls_a = 0;
                    for (int32_t ayz = 0; ayz < 49; ++ayz) {
                        ls_a_map[ayz] = (act_ayz_b & (UINT64_C(1) << ayz)) ? (int8_t)(n_ls_a++) : -1;
                    }
                    n_ls_b = 0;
                    for (int32_t byz = 0; byz < 49; ++byz) {
                        ls_b_map[byz] = (act_byz_b & (UINT64_C(1) << byz)) ? (int8_t)(n_ls_b++) : -1;
                    }

                    for (int32_t lya = 0; lya <= sp->max_ls_la[1]; ++lya) {
                        for (int32_t lza = 0; lza <= sp->max_ls_la[2]; ++lza) {
                            int32_t ayz = lya * 7 + lza;
                            int32_t ia_ls = ls_a_map[ayz];
                            if (ia_ls < 0) continue;
                            for (int32_t lyb = 0; lyb <= sp->max_ls_lb[1]; ++lyb) {
                                for (int32_t lzb = 0; lzb <= sp->max_ls_lb[2]; ++lzb) {
                                    int32_t byz = lyb * 7 + lzb;
                                    int32_t ib_ls = ls_b_map[byz];
                                    if (ib_ls < 0) continue;
                                    int32_t umax = lya + lyb;
                                    int32_t tmax_rem = l_ls - (lya + lza + lyb + lzb);
                                    if (tmax_rem < 0) continue;
                                    if (tmax_rem > mt_ls) tmax_rem = mt_ls;
                                    const double * restrict ey_row = ey_tab + ((size_t)lya * (size_t)(sp->max_lb[1] + 1) + (size_t)lyb) * (size_t)nty;
                                    double (* restrict kzy_ab)[14] = ws1d->kzy[(size_t)ia_ls * (size_t)n_ls_b + (size_t)ib_ls];
                                    double * restrict k0 = kzy_ab[0], * restrict k1 = kzy_ab[1], * restrict k2 = kzy_ab[2];
                                    double * restrict k3 = kzy_ab[3], * restrict k4 = kzy_ab[4], * restrict k5 = kzy_ab[5];
                                    {
                                        double ey0 = ey_row[0];
                                        const double * restrict z0_0 = ws1d->kz[lza][lzb][0][0];
                                        const double * restrict z0_1 = ws1d->kz[lza][lzb][0][1];
                                        const double * restrict z0_2 = ws1d->kz[lza][lzb][0][2];
                                        const double * restrict z1_0 = ws1d->kz[lza][lzb][1][0];
                                        const double * restrict z1_1 = ws1d->kz[lza][lzb][1][1];
                                        const double * restrict z2_0 = ws1d->kz[lza][lzb][2][0];
                                        for (int32_t t = 0; t <= tmax_rem; ++t) {
                                            k0[t] = ey0 * z0_0[t + 2];
                                            k1[t] = ey0 * z0_1[t + 1];
                                            k2[t] = ey0 * z1_0[t + 1];
                                            k3[t] = ey0 * z0_2[t];
                                            k4[t] = ey0 * z1_1[t];
                                            k5[t] = ey0 * z2_0[t];
                                        }
                                    }
                                    for (int32_t u = 1; u <= umax && u <= l_ls; ++u) {
                                        double eyu = ey_row[u];
                                        if (eyu == 0.0) continue;
                                        int32_t t_lim = l_ls - u;
                                        if (tmax_rem < t_lim) t_lim = tmax_rem;
                                        const double * restrict z0_0 = ws1d->kz[lza][lzb][0][u];
                                        const double * restrict z0_1 = ws1d->kz[lza][lzb][0][u + 1];
                                        const double * restrict z0_2 = ws1d->kz[lza][lzb][0][u + 2];
                                        const double * restrict z1_0 = ws1d->kz[lza][lzb][1][u];
                                        const double * restrict z1_1 = ws1d->kz[lza][lzb][1][u + 1];
                                        const double * restrict z2_0 = ws1d->kz[lza][lzb][2][u];
                                        for (int32_t t = 0; t <= t_lim; ++t) {
                                            k0[t] += eyu * z0_0[t + 2];
                                            k1[t] += eyu * z0_1[t + 1];
                                            k2[t] += eyu * z1_0[t + 1];
                                            k3[t] += eyu * z0_2[t];
                                            k4[t] += eyu * z1_1[t];
                                            k5[t] += eyu * z2_0[t];
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            /* 1) Partitioned L-L and S-S Coulomb loops with decoupled pre/post Cauchy-Schwarz screening */
            for (int grp = 0; grp < 2; ++grp) {
                const int do_ex = (grp == 0) ? need_ll_ex : need_ss_ex;
                const int do_k2 = (grp == 0) ? need_ll_k2 : need_ss_k2;
                if (!do_ex && !do_k2) continue;
                const uint32_t n_pp_grp = (grp == 0) ? sp->n_pp_ll : sp->n_pp_ss;
                const size_t beg_k = sp->prim_pair_off + ((grp == 0) ? 0u : (size_t)sp->n_pp_ll);
                const size_t end_k = beg_k + (size_t)n_pp_grp;
                for (size_t k = beg_k; k < end_k; ++k) {
                    const qtaim_4c_prim_pair *pp = &eng->prim_pairs[k];
                    const int32_t ap = pp->ap, bp = pp->bp, kap = pp->kap, kbp = pp->kbp;
                    int do_ex_pp = do_ex && (pp_ex_env_c * prim_y_l2[ap] * prim_y_l2[bp] >= pp_pre_tol);
                    int do_k2_pp = do_k2 && pp->is_k2 &&
                                   (pp_ex_env_c * eng->prim_ck2_l2[kap] * prim_z0_l2[kbp] >= pp_pre_tol);
                    if (!do_ex_pp && !do_k2_pp) continue;

                    double ic = 0.0;
                    if (is_sc_far) {
                        const double * restrict mp = sc_mc + (size_t)pp->n_idx * 7u;
                        int32_t m_max = (int32_t)pp->n_m_max;
                        double val = mp[m_max];
                        for (int32_t m = m_max - 1; m >= 0; --m) val = val * sp->inv_2p + mp[m];
                        ic = sp->inv_p32 * inv2p_pow[pp->n_m_base] * val;
                    } else if (can_1d_c) {
                        const int32_t tmax = (int32_t)pp->lxa + (int32_t)pp->lxb;
                        const int32_t ayz = (int32_t)pp->lya * 7 + (int32_t)pp->lza;
                        const int32_t byz = (int32_t)pp->lyb * 7 + (int32_t)pp->lzb;
                        const double * restrict cz_row = ws1d->czy[ayz][byz];
                        const double * restrict ex_row = ex_tab + ((size_t)pp->lxa * (size_t)(sp->max_lb[0] + 1) + (size_t)pp->lxb) * (size_t)ntx;
                        ic = qtaim_4c_dot(ex_row, cz_row, tmax + 1);
                    } else {
                        int32_t tmax = (int32_t)pp->lxa + (int32_t)pp->lxb;
                        int32_t umax = (int32_t)pp->lya + (int32_t)pp->lyb;
                        int32_t vmax = (int32_t)pp->lza + (int32_t)pp->lzb;
                        const int use_lut = (tmax + umax + vmax) <= 14;
                        for (int32_t t = 0; t <= tmax; ++t) {
                            double ex = qtaim_4c_iqa_e1d(ex_tab, sp->max_lb[0], ntx, pp->lxa, pp->lxb, t);
                            if (ex == 0.0) continue;
                            for (int32_t u = 0; u <= umax; ++u) {
                                double exy = ex * qtaim_4c_iqa_e1d(ey_tab, sp->max_lb[1], nty, pp->lya, pp->lyb, u);
                                if (exy == 0.0) continue;
                                for (int32_t v = 0; v <= vmax; ++v) {
                                    double e = exy * qtaim_4c_iqa_e1d(ez_tab, sp->max_lb[2], ntz, pp->lza, pp->lzb, v);
                                    if (e != 0.0) ic += e * RC[use_lut ? eng->tuv_lut[t][u][v] : (uint16_t)qtaim_tuv_idx(t, u, v)];
                                }
                            }
                        }
                    }
                    if (ic == 0.0) continue;
                    const double abs_w = sp->sym_mult * fabs(ic);
                    if (do_ex_pp && (abs_w * prim_y_l2[ap] * prim_y_l2[bp] >= pp_post_tol)) {
                        u_c_xc -= sp->sym_mult * ic *
                                  qtaim_4c_dot16(Y_pack + (size_t)ap * 16u, Y_pack + (size_t)bp * 16u);
                    }
                    if (do_k2_pp && (abs_w * eng->prim_ck2_l2[kap] * prim_z0_l2[kbp] >= pp_post_tol)) {
                        u_c_xc += sp->sym_mult * ic *
                                  qtaim_4c_dot(eng->c_k2_pack + (size_t)kap * 4u * (size_t)nk,
                                               Z0_pack + (size_t)kbp * 4u * (size_t)nk, 4 * nk);
                    }
                }
            }

            /* 2) Partitioned L-S / S-L Gaunt + Breit loop with decoupled pre/post screening */
            if (need_ls) {
                const size_t beg_k = sp->prim_pair_off + (size_t)sp->n_pp_ll + (size_t)sp->n_pp_ss;
                const size_t end_k = sp->prim_pair_off + (size_t)sp->n_prim_pairs;
                const double tol2 = pp_post_tol * pp_post_tol;
                for (size_t k = beg_k; k < end_k; ++k) {
                    const qtaim_4c_prim_pair *pp = &eng->prim_pairs[k];
                    const int32_t ap = pp->ap, bp = pp->bp, kap = pp->kap, kbp = pp->kbp;
                    int do_pp_ex_g = need_ls_ex_g && (env_ls_c * prim_g_l2[ap] * prim_y_l2[bp] >= pp_pre_tol);
                    int do_pp_k2_g = need_ls_k2_g && pp->is_k2 &&
                                     (env_ls_c * eng->prim_ck2_l2[kap] * prim_zg_l2[kbp] >= pp_pre_tol);
                    int do_pp_ex_b = need_ls_ex_b && (7.5 * env_ls_b * prim_y_l2[ap] * prim_y_l2[bp] >= pp_pre_tol);
                    int do_pp_k2_b = need_ls_k2_b && pp->is_k2 &&
                                     (4.5 * env_ls_b * eng->prim_ck2_l2[kap] * prim_zb_l2[kbp] >= pp_pre_tol);
                    const int want_ic = do_pp_ex_g || do_pp_k2_g;
                    const int want_ik = do_pp_ex_b || do_pp_k2_b;
                    if (!want_ic && !want_ik) continue;

                    double ic = 0.0, ik_xx = 0.0, ik_xy = 0.0, ik_xz = 0.0, ik_yy = 0.0, ik_yz = 0.0, ik_zz = 0.0;
                    if (is_sc_far) {
                        const double fac = sp->inv_p32 * inv2p_pow[pp->n_m_base];
                        if (want_ic) {
                            const double * restrict mp = sc_mc + (size_t)pp->n_idx * 7u;
                            int32_t m_max = (int32_t)pp->n_m_max;
                            double val = mp[m_max];
                            for (int32_t m = m_max - 1; m >= 0; --m) val = val * sp->inv_2p + mp[m];
                            ic = fac * val;
                        }
                        if (want_ik) {
                            const double * restrict mk = sc_mk + (size_t)pp->n_idx * 48u;
                            int32_t m1 = (int32_t)pp->n_m_max + 1;
                            double v0 = mk[0u * 8u + (size_t)m1], v1 = mk[1u * 8u + (size_t)m1];
                            double v2 = mk[2u * 8u + (size_t)m1], v3 = mk[3u * 8u + (size_t)m1];
                            double v4 = mk[4u * 8u + (size_t)m1], v5 = mk[5u * 8u + (size_t)m1];
                            for (int32_t m = m1 - 1; m >= 0; --m) {
                                v0 = v0 * sp->inv_2p + mk[0u * 8u + (size_t)m];
                                v1 = v1 * sp->inv_2p + mk[1u * 8u + (size_t)m];
                                v2 = v2 * sp->inv_2p + mk[2u * 8u + (size_t)m];
                                v3 = v3 * sp->inv_2p + mk[3u * 8u + (size_t)m];
                                v4 = v4 * sp->inv_2p + mk[4u * 8u + (size_t)m];
                                v5 = v5 * sp->inv_2p + mk[5u * 8u + (size_t)m];
                            }
                            ik_xx = fac * v0; ik_xy = fac * v1; ik_xz = fac * v2;
                            ik_yy = fac * v3; ik_yz = fac * v4; ik_zz = fac * v5;
                        }
                    } else {
                        const int32_t tmax = (int32_t)pp->lxa + (int32_t)pp->lxb;
                        const int32_t ayz = (int32_t)pp->lya * 7 + (int32_t)pp->lza;
                        const int32_t byz = (int32_t)pp->lyb * 7 + (int32_t)pp->lzb;
                        const double * restrict ex_row = ex_tab + ((size_t)pp->lxa * (size_t)(sp->max_lb[0] + 1) + (size_t)pp->lxb) * (size_t)ntx;
                        if (want_ic && can_1d_c) {
                            ic = qtaim_4c_dot(ex_row, ws1d->czy[ayz][byz], tmax + 1);
                        }
                        if (want_ik && can_1d_b) {
                            const double * restrict kz_flat = ws1d->kzy[(size_t)ls_a_map[ayz] * (size_t)n_ls_b + (size_t)ls_b_map[byz]][0];
                            const double * restrict k0 = kz_flat;
                            const double * restrict k1 = kz_flat + 14;
                            const double * restrict k2 = kz_flat + 28;
                            const double * restrict k3 = kz_flat + 42;
                            const double * restrict k4 = kz_flat + 56;
                            const double * restrict k5 = kz_flat + 70;
                            for (int32_t t = 0; t <= tmax; ++t) {
                                double ex = ex_row[t];
                                ik_xx += ex * k0[t]; ik_xy += ex * k1[t]; ik_xz += ex * k2[t];
                                ik_yy += ex * k3[t]; ik_yz += ex * k4[t]; ik_zz += ex * k5[t];
                            }
                        }
                        if ((want_ic && !can_1d_c) || (want_ik && !can_1d_b)) {
                            const int d_c = want_ic && !can_1d_c;
                            const int d_k = want_ik && !can_1d_b;
                            const int32_t umax = (int32_t)pp->lya + (int32_t)pp->lyb;
                            const int32_t vmax = (int32_t)pp->lza + (int32_t)pp->lzb;
                            const int use_lut = (tmax + umax + vmax + 2) <= 14;
                            for (int32_t t = 0; t <= tmax; ++t) {
                                double ex = qtaim_4c_iqa_e1d(ex_tab, sp->max_lb[0], ntx, pp->lxa, pp->lxb, t);
                                if (ex == 0.0) continue;
                                for (int32_t u = 0; u <= umax; ++u) {
                                    double exy = ex * qtaim_4c_iqa_e1d(ey_tab, sp->max_lb[1], nty, pp->lya, pp->lyb, u);
                                    if (exy == 0.0) continue;
                                    for (int32_t v = 0; v <= vmax; ++v) {
                                        double e = exy * qtaim_4c_iqa_e1d(ez_tab, sp->max_lb[2], ntz, pp->lza, pp->lzb, v);
                                        if (e == 0.0) continue;
                                        if (use_lut) {
                                            if (d_c) ic += e * RC[eng->tuv_lut[t][u][v]];
                                            if (d_k) {
                                                ik_xx += e * RK[eng->tuv_lut[t + 2][u][v]];
                                                ik_xy += e * RK[eng->tuv_lut[t + 1][u + 1][v]];
                                                ik_xz += e * RK[eng->tuv_lut[t + 1][u][v + 1]];
                                                ik_yy += e * RK[eng->tuv_lut[t][u + 2][v]];
                                                ik_yz += e * RK[eng->tuv_lut[t][u + 1][v + 1]];
                                                ik_zz += e * RK[eng->tuv_lut[t][u][v + 2]];
                                            }
                                        } else {
                                            if (d_c) ic += e * RC[qtaim_tuv_idx(t, u, v)];
                                            if (d_k) {
                                                ik_xx += e * RK[qtaim_tuv_idx(t + 2, u, v)];
                                                ik_xy += e * RK[qtaim_tuv_idx(t + 1, u + 1, v)];
                                                ik_xz += e * RK[qtaim_tuv_idx(t + 1, u, v + 1)];
                                                ik_yy += e * RK[qtaim_tuv_idx(t, u + 2, v)];
                                                ik_yz += e * RK[qtaim_tuv_idx(t, u + 1, v + 1)];
                                                ik_zz += e * RK[qtaim_tuv_idx(t, u, v + 2)];
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    if (ic != 0.0) {
                        const double abs_w = sp->sym_mult * fabs(ic);
                        if (do_pp_ex_g && (abs_w * prim_g_l2[ap] * prim_y_l2[bp] < pp_post_tol)) do_pp_ex_g = 0;
                        if (do_pp_k2_g && (abs_w * eng->prim_ck2_l2[kap] * prim_zg_l2[kbp] < pp_post_tol)) do_pp_k2_g = 0;
                    } else {
                        do_pp_ex_g = 0; do_pp_k2_g = 0;
                    }
                    if (want_ik) {
                        double ik_frob2 = ik_xx * ik_xx + ik_yy * ik_yy + ik_zz * ik_zz +
                                          2.0 * (ik_xy * ik_xy + ik_xz * ik_xz + ik_yz * ik_yz);
                        if (ik_frob2 <= 0.0) {
                            do_pp_ex_b = 0; do_pp_k2_b = 0;
                        } else {
                            if (do_pp_ex_b) {
                                double b = 1.25 * sp->sym_mult * prim_y_l2[ap] * prim_y_l2[bp];
                                if (b * b * ik_frob2 < tol2) do_pp_ex_b = 0;
                            }
                            if (do_pp_k2_b) {
                                double b = 0.75 * sp->sym_mult * eng->prim_ck2_l2[kap] * prim_zb_l2[kbp];
                                if (b * b * ik_frob2 < tol2) do_pp_k2_b = 0;
                            }
                        }
                    }

                    if (do_pp_ex_b) {
                        double W_diag_sum = 0.0, W_sym[6];
                        qtaim_4c_eval_W_direct(Y_pack + (size_t)ap * 16u, Y_pack + (size_t)bp * 16u,
                                               &W_diag_sum, W_sym);
                        if (do_pp_ex_g) u_g_xc += sp->sym_mult * ic * W_diag_sum;
                        u_b_ret_xc -= 0.5 * sp->sym_mult *
                                      (ik_xx * W_sym[0] + ik_xy * W_sym[1] + ik_xz * W_sym[2] +
                                       ik_yy * W_sym[3] + ik_yz * W_sym[4] + ik_zz * W_sym[5]);
                    } else if (do_pp_ex_g) {
                        u_g_xc += sp->sym_mult * ic *
                                  qtaim_4c_dot16(G_pack + (size_t)ap * 16u, Y_pack + (size_t)bp * 16u);
                    }

                    if (do_pp_k2_g && do_pp_k2_b) {
                        double wg = 0.0, wb = 0.0;
                        qtaim_4c_eval_wgb_k2(eng->c_k2_xpack + (size_t)kap * 4u * (size_t)nk,
                                             Zb_xpack + (size_t)kbp * 12u * (size_t)nk,
                                             nk, ik_xx, ik_xy, ik_xz, ik_yy, ik_yz, ik_zz, &wg, &wb);
                        u_g_xc     += sp->sym_mult * ic * wg;
                        u_b_ret_xc += 0.5 * sp->sym_mult * wb;
                    } else if (do_pp_k2_g) {
                        const double * restrict ckp = eng->c_k2_pack + (size_t)kap * 4u * (size_t)nk;
                        const double * restrict zgp = Zg_pack + (size_t)kbp * 4u * (size_t)nk;
                        u_g_xc += sp->sym_mult * ic * qtaim_4c_dot(ckp, zgp, 4 * nk);
                    } else if (do_pp_k2_b) {
                        const double * restrict cx = eng->c_k2_xpack + (size_t)kap * 4u * (size_t)nk;
                        const double * restrict zx = Zb_xpack + (size_t)kbp * 12u * (size_t)nk;
                        u_b_ret_xc += 0.5 * sp->sym_mult *
                                      qtaim_4c_eval_wb_k2(cx, zx, nk, ik_xx, ik_xy, ik_xz, ik_yy, ik_yz, ik_zz);
                    }
                }
            }
        }

        const double h5 = 0.5 * w1;
        if (eng->need_coul) {
            acc->V_ee_coulomb_hartree += h5 * (rho1 * phi_H_c);
            acc->V_ee_coulomb_xc      += h5 * u_c_xc;
        }
        if (eng->need_gaunt) {
            double ug_H = -(a1_H[0] * pot_H_g[0] + a1_H[1] * pot_H_g[1] + a1_H[2] * pot_H_g[2]);
            acc->V_ee_gaunt_hartree += h5 * ug_H;
            acc->V_ee_gaunt_xc      += h5 * u_g_xc;
        }
        if (eng->need_breit) {
            double ubr_H = 0.5 * (a1_H[0] * bk_H[0] + a1_H[1] * bk_H[1] + a1_H[2] * bk_H[2]);
            acc->V_ee_breit_retard_hartree += h5 * ubr_H;
            acc->V_ee_breit_retard_xc      += h5 * u_b_ret_xc;
        }
    }

    free(psi_re); free(psi_im); free(tilde_re); free(tilde_im);
    free(Y_pack); free(G_pack);
    free(T_re); free(T_im); free(A_re); free(A_im);
    free(Z0_pack); free(Zg_pack); free(Zb_xpack); free(zop_tmp);
    free(prim_y_l2); free(prim_g_l2); free(prim_z0_l2); free(prim_zg_l2); free(prim_zb_l2);
    free(sh_y_l2); free(sh_g_l2); free(sh_z0_l2); free(sh_zg_l2); free(sh_zb_l2);
    free(ws1d->rk_vut); free(ws1d->kz); free(ws1d->kzy); free(ws1d);
    free(sc_mc); free(sc_mk);
}

typedef struct qtaim_4c_mol_ref_data {
    const qtaim_wfx_4c_density *d;
    int32_t n_threads;
    int32_t n_act;
    size_t  n_ch;
    double *C_re;
    double *C_im;
    double *T_re;
    double *T_im;
    size_t *row_off;
    int32_t *col_q;
    double *d_re;
    double *d_im;
    double *t_N;
    double *t_T;
    double *t_Vne;
    double *t_dx;
    double *t_dy;
    double *t_dz;
} qtaim_4c_mol_ref_data;

static void qtaim_4c_mol_tc_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *user)
{
    (void)tid;
    qtaim_4c_mol_ref_data *mr = (qtaim_4c_mol_ref_data *)user;
    const int32_t n_act = mr->n_act;
    for (qtaim_int ch = begin; ch < end; ++ch) {
        const size_t base = (size_t)ch * (size_t)n_act;
        const double *cr = mr->C_re + base, *ci = mr->C_im + base;
        double *tr = mr->T_re + base, *ti = mr->T_im + base;
        for (int32_t p = 0; p < n_act; ++p) {
            double sr = 0.0, si = 0.0;
            const size_t r0 = mr->row_off[p], r1 = mr->row_off[p + 1];
            for (size_t k = r0; k < r1; ++k) {
                int32_t q = mr->col_q[k];
                double dr = mr->d_re[k], di = mr->d_im[k];
                double cqr = cr[q], cqi = ci[q];
                sr += dr * cqr - di * cqi;
                si += dr * cqi + di * cqr;
            }
            tr[p] = sr;
            ti[p] = si;
        }
    }
}

static void qtaim_4c_mol_int_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *user)
{
    qtaim_4c_mol_ref_data *mr = (qtaim_4c_mol_ref_data *)user;
    const qtaim_wfx_4c_density *d = mr->d;
    const int32_t n_act = mr->n_act;
    const int32_t n_shells = d->n_shells;
    const double c_light = (d->c_light > 0.0) ? d->c_light : QTAIM_C_AU;
    const double two_c2 = 2.0 * c_light * c_light;
    const int32_t tid_ok = (tid >= 0 && tid < mr->n_threads) ? tid : 0;

    double acc_N = 0.0, acc_T = 0.0, acc_Vne = 0.0;
    double acc_dx = 0.0, acc_dy = 0.0, acc_dz = 0.0;
    double E_herm[QTAIM_NTUV_MAX];
    double RC[QTAIM_NTUV_MAX], F[QTAIM_MAX_LPAIR + 3], seed[QTAIM_MAX_LPAIR + 3];

    /* 1. Same-component block integrals: N, dipole (-r rho), V_ne, -2c^2 S_SS (4c) or T_2c (X2C) */
    for (qtaim_int sai = begin; sai < end; ++sai) {
        const int32_t sa = (int32_t)sai;
        const size_t a0 = d->shell_off[sa], a1 = d->shell_off[sa + 1];
        if (a0 >= a1) continue;
        const double alpha = d->terms[a0].alpha;
        const double *A = d->terms[a0].center;
        int32_t max_la = 0, sa_has_l = 0, sa_has_s = 0;
        for (size_t mu = a0; mu < a1; ++mu) {
            const int32_t *e = d->terms[mu].exp_xyz;
            if (e[0] > max_la) max_la = e[0];
            if (e[1] > max_la) max_la = e[1];
            if (e[2] > max_la) max_la = e[2];
            if (d->prim_comp_base[mu] == 0u) sa_has_l = 1; else sa_has_s = 1;
        }

        for (int32_t sb = sa; sb < n_shells; ++sb) {
            const size_t b0 = d->shell_off[sb], b1 = d->shell_off[sb + 1];
            if (b0 >= b1) continue;
            const double beta = d->terms[b0].alpha;
            const double *B = d->terms[b0].center;
            const double p = alpha + beta, inv_p = 1.0 / p;
            const double dx = A[0] - B[0], dy = A[1] - B[1], dz = A[2] - B[2];
            const double r2 = dx * dx + dy * dy + dz * dz;
            const double K_ab = exp(-(alpha * beta * inv_p) * r2);
            if (K_ab < 1e-30) continue;

            int32_t max_lb = 0, sb_has_l = 0, sb_has_s = 0;
            for (size_t nu = b0; nu < b1; ++nu) {
                const int32_t *e = d->terms[nu].exp_xyz;
                if (e[0] > max_lb) max_lb = e[0];
                if (e[1] > max_lb) max_lb = e[1];
                if (e[2] > max_lb) max_lb = e[2];
                if (d->prim_comp_base[nu] == 0u) sb_has_l = 1; else sb_has_s = 1;
            }
            const int same_ll = sa_has_l && sb_has_l;
            const int same_ss = sa_has_s && sb_has_s;
            if (!same_ll && !same_ss) continue;

            const double P[3] = {
                (alpha * A[0] + beta * B[0]) * inv_p,
                (alpha * A[1] + beta * B[1]) * inv_p,
                (alpha * A[2] + beta * B[2]) * inv_p
            };
            double ex[7][7][14], ey[7][7][14], ez[7][7][14];
            qtaim_md_1d_gen(max_la, max_lb, p, P[0] - A[0], P[0] - B[0], K_ab, ex);
            qtaim_md_1d_gen(max_la, max_lb, p, P[1] - A[1], P[1] - B[1], 1.0, ey);
            qtaim_md_1d_gen(max_la, max_lb, p, P[2] - A[2], P[2] - B[2], 1.0, ez);

            const double ov_pref = (QTAIM_SQRT_PI * sqrt(inv_p)) * (QTAIM_PI * inv_p);
            const double v_pref_base = 2.0 * QTAIM_PI * inv_p;
            int32_t max_lpair = 0;
            for (size_t mu = a0; mu < a1; ++mu) {
                const int32_t lsum_a = d->terms[mu].exp_xyz[0] + d->terms[mu].exp_xyz[1] + d->terms[mu].exp_xyz[2];
                for (size_t nu = b0; nu < b1; ++nu) {
                    if (d->prim_comp_base[mu] != d->prim_comp_base[nu]) continue;
                    const int32_t lsum_b = d->terms[nu].exp_xyz[0] + d->terms[nu].exp_xyz[1] + d->terms[nu].exp_xyz[2];
                    if (lsum_a + lsum_b > max_lpair) max_lpair = lsum_a + lsum_b;
                }
            }
            const size_t nh = (size_t)qtaim_tuv_idx(max_lpair + 1, 0, 0);
            memset(E_herm, 0, nh * sizeof(double));

            for (size_t mu = a0; mu < a1; ++mu) {
                const int32_t ax = d->terms[mu].exp_xyz[0], ay = d->terms[mu].exp_xyz[1], az = d->terms[mu].exp_xyz[2];
                const uint8_t ca = d->prim_comp_base[mu];
                const size_t ma0 = (mu * 2u + 0u) * (size_t)n_act, ma1 = (mu * 2u + 1u) * (size_t)n_act;
                for (size_t nu = b0; nu < b1; ++nu) {
                    if (d->prim_comp_base[nu] != ca) continue;
                    const int32_t bx = d->terms[nu].exp_xyz[0], by = d->terms[nu].exp_xyz[1], bz = d->terms[nu].exp_xyz[2];
                    const size_t nb0 = (nu * 2u + 0u) * (size_t)n_act, nb1 = (nu * 2u + 1u) * (size_t)n_act;
                    double gam = 0.0;
                    for (int32_t k = 0; k < n_act; ++k) {
                        gam += (mr->C_re[ma0 + k] * mr->T_re[nb0 + k] + mr->C_im[ma0 + k] * mr->T_im[nb0 + k]) +
                               (mr->C_re[ma1 + k] * mr->T_re[nb1 + k] + mr->C_im[ma1 + k] * mr->T_im[nb1 + k]);
                    }
                    if (sa != sb) {
                        double gam_rev = 0.0;
                        for (int32_t k = 0; k < n_act; ++k) {
                            gam_rev += (mr->C_re[nb0 + k] * mr->T_re[ma0 + k] + mr->C_im[nb0 + k] * mr->T_im[ma0 + k]) +
                                       (mr->C_re[nb1 + k] * mr->T_re[ma1 + k] + mr->C_im[nb1 + k] * mr->T_im[ma1 + k]);
                        }
                        gam += gam_rev;
                    }
                    if (gam == 0.0) continue;

                    const double sx0 = ex[ax][bx][0], sy0 = ey[ay][by][0], sz0 = ez[az][bz][0];
                    const double S_mn = ov_pref * sx0 * sy0 * sz0;
                    acc_N += gam * S_mn;
                    if (ca == 2u) acc_T -= two_c2 * gam * S_mn;

                    const double sx1 = P[0] * sx0 + ex[ax][bx][1];
                    const double sy1 = P[1] * sy0 + ey[ay][by][1];
                    const double sz1 = P[2] * sz0 + ez[az][bz][1];
                    acc_dx -= gam * ov_pref * sx1 * sy0 * sz0;
                    acc_dy -= gam * ov_pref * sx0 * sy1 * sz0;
                    acc_dz -= gam * ov_pref * sx0 * sy0 * sz1;

                    if (d->n_prim_s == 0) {
                        /* 2c X2C gradient kinetic: 0.5 sum_k <d_k mu | d_k nu> */
                        const double pa = P[0] - A[0], pb = P[0] - B[0];
                        const double pay = P[1] - A[1], pby = P[1] - B[1];
                        const double paz = P[2] - A[2], pbz = P[2] - B[2];
                        const double ip2 = 0.5 * inv_p;
                        double e11x = pa * (pb * sx0 + ex[ax][bx][1]) + (pb * ex[ax][bx][1] + 2.0 * ex[ax][bx][2] + ip2 * sx0);
                        double d2x = (ax > 0 && bx > 0 ? (double)(ax * bx) * ex[ax - 1][bx - 1][0] : 0.0)
                                     - 2.0 * alpha * (bx > 0 ? (double)bx * (pa * ex[ax][bx - 1][0] + ex[ax][bx - 1][1]) : 0.0)
                                     - 2.0 * beta * (ax > 0 ? (double)ax * (pb * ex[ax - 1][bx][0] + ex[ax - 1][bx][1]) : 0.0)
                                     + 4.0 * alpha * beta * e11x;
                        double e11y = pay * (pby * sy0 + ey[ay][by][1]) + (pby * ey[ay][by][1] + 2.0 * ey[ay][by][2] + ip2 * sy0);
                        double d2y = (ay > 0 && by > 0 ? (double)(ay * by) * ey[ay - 1][by - 1][0] : 0.0)
                                     - 2.0 * alpha * (by > 0 ? (double)by * (pay * ey[ay][by - 1][0] + ey[ay][by - 1][1]) : 0.0)
                                     - 2.0 * beta * (ay > 0 ? (double)ay * (pby * ey[ay - 1][by][0] + ey[ay - 1][by][1]) : 0.0)
                                     + 4.0 * alpha * beta * e11y;
                        double e11z = paz * (pbz * sz0 + ez[az][bz][1]) + (pbz * ez[az][bz][1] + 2.0 * ez[az][bz][2] + ip2 * sz0);
                        double d2z = (az > 0 && bz > 0 ? (double)(az * bz) * ez[az - 1][bz - 1][0] : 0.0)
                                     - 2.0 * alpha * (bz > 0 ? (double)bz * (paz * ez[az][bz - 1][0] + ez[az][bz - 1][1]) : 0.0)
                                     - 2.0 * beta * (az > 0 ? (double)az * (pbz * ez[az - 1][bz][0] + ez[az - 1][bz][1]) : 0.0)
                                     + 4.0 * alpha * beta * e11z;
                        acc_T += 0.5 * gam * ov_pref * (d2x * sy0 * sz0 + sx0 * d2y * sz0 + sx0 * sy0 * d2z);
                    }

                    for (int32_t t = 0; t <= ax + bx; ++t) {
                        double exv = ex[ax][bx][t] * gam;
                        if (exv == 0.0) continue;
                        for (int32_t u = 0; u <= ay + by; ++u) {
                            double exy = exv * ey[ay][by][u];
                            if (exy == 0.0) continue;
                            for (int32_t v = 0; v <= az + bz; ++v) {
                                double ezv = ez[az][bz][v];
                                if (ezv != 0.0) E_herm[qtaim_tuv_idx(t, u, v)] += exy * ezv;
                            }
                        }
                    }
                }
            }

            /* Nuclear attraction sum over all atoms for this shell pair */
            for (int32_t atom = 0; atom < d->n_atoms; ++atom) {
                double zb = d->atomic_Z[atom];
                if (zb == 0.0) continue;
                double zeta = d->nuclear_zeta ? d->nuclear_zeta[atom] : 0.0;
                double p_eff = (zeta > 0.0) ? (p * zeta) / (p + zeta) : p;
                double v_pref = v_pref_base * ((zeta > 0.0) ? sqrt(zeta / (p + zeta)) : 1.0);
                double X = P[0] - d->atom_xyz[3 * atom + 0];
                double Y = P[1] - d->atom_xyz[3 * atom + 1];
                double Z = P[2] - d->atom_xyz[3 * atom + 2];
                double T = p_eff * (X * X + Y * Y + Z * Z);
                qtaim_boys_vec(max_lpair, T, F);
                double f = v_pref;
                for (int32_t n = 0; n <= max_lpair; ++n) {
                    seed[n] = f * F[n];
                    f *= -2.0 * p_eff;
                }
                qtaim_hermite_seeded_R(max_lpair, X, Y, Z, seed, RC);
                double sum_r = 0.0;
                for (size_t h = 0; h < nh; ++h) sum_r += E_herm[h] * RC[h];
                acc_Vne -= zb * sum_r;
            }
        }

        /* 2. 4c Dirac alpha . grad kinetic coupling L <-> S */
        if (d->n_prim_s > 0 && sa_has_l) {
            for (int32_t sb = 0; sb < n_shells; ++sb) {
                const size_t b0 = d->shell_off[sb], b1 = d->shell_off[sb + 1];
                if (b0 >= b1) continue;
                const double beta = d->terms[b0].alpha;
                const double *B = d->terms[b0].center;
                const double p = alpha + beta, inv_p = 1.0 / p;
                const double dx = A[0] - B[0], dy = A[1] - B[1], dz = A[2] - B[2];
                const double r2 = dx * dx + dy * dy + dz * dz;
                const double K_ab = exp(-(alpha * beta * inv_p) * r2);
                if (K_ab < 1e-30) continue;

                int32_t max_lb = 0, sb_has_s = 0;
                for (size_t nu = b0; nu < b1; ++nu) {
                    const int32_t *e = d->terms[nu].exp_xyz;
                    if (e[0] > max_lb) max_lb = e[0];
                    if (e[1] > max_lb) max_lb = e[1];
                    if (e[2] > max_lb) max_lb = e[2];
                    if (d->prim_comp_base[nu] == 2u) sb_has_s = 1;
                }
                if (!sb_has_s) continue;

                const double P[3] = {
                    (alpha * A[0] + beta * B[0]) * inv_p,
                    (alpha * A[1] + beta * B[1]) * inv_p,
                    (alpha * A[2] + beta * B[2]) * inv_p
                };
                double ex[7][7][14], ey[7][7][14], ez[7][7][14];
                qtaim_md_1d_gen(max_la, max_lb, p, P[0] - A[0], P[0] - B[0], K_ab, ex);
                qtaim_md_1d_gen(max_la, max_lb, p, P[1] - A[1], P[1] - B[1], 1.0, ey);
                qtaim_md_1d_gen(max_la, max_lb, p, P[2] - A[2], P[2] - B[2], 1.0, ez);
                const double ov_pref = (QTAIM_SQRT_PI * sqrt(inv_p)) * (QTAIM_PI * inv_p);
                const double pbx = P[0] - B[0], pby = P[1] - B[1], pbz = P[2] - B[2];

                for (size_t mu = a0; mu < a1; ++mu) {
                    if (d->prim_comp_base[mu] != 0u) continue;
                    const int32_t ax = d->terms[mu].exp_xyz[0], ay = d->terms[mu].exp_xyz[1], az = d->terms[mu].exp_xyz[2];
                    const size_t ma0 = (mu * 2u + 0u) * (size_t)n_act, ma1 = (mu * 2u + 1u) * (size_t)n_act;
                    for (size_t nu = b0; nu < b1; ++nu) {
                        if (d->prim_comp_base[nu] != 2u) continue;
                        const int32_t bx = d->terms[nu].exp_xyz[0], by = d->terms[nu].exp_xyz[1], bz = d->terms[nu].exp_xyz[2];
                        const size_t nb0 = (nu * 2u + 0u) * (size_t)n_act, nb1 = (nu * 2u + 1u) * (size_t)n_act;

                        const double sx0 = ex[ax][bx][0], sy0 = ey[ay][by][0], sz0 = ez[az][bz][0];
                        const double dx_1d = (bx > 0 ? (double)bx * ex[ax][bx - 1][0] : 0.0) -
                                             2.0 * beta * (pbx * sx0 + ex[ax][bx][1]);
                        const double dy_1d = (by > 0 ? (double)by * ey[ay][by - 1][0] : 0.0) -
                                             2.0 * beta * (pby * sy0 + ey[ay][by][1]);
                        const double dz_1d = (bz > 0 ? (double)bz * ez[az][bz - 1][0] : 0.0) -
                                             2.0 * beta * (pbz * sz0 + ez[az][bz][1]);
                        const double Dx = ov_pref * dx_1d * sy0 * sz0;
                        const double Dy = ov_pref * sx0 * dy_1d * sz0;
                        const double Dz = ov_pref * sx0 * sy0 * dz_1d;

                        /* W_0(bra L, ket S) and W_1(bra S, ket L): W_AB(i, j) = sum_p C_{i, p}^* T_{j, p} */
                        double w0_01_r = 0.0, w0_01_i = 0.0, w0_10_r = 0.0, w0_10_i = 0.0;
                        double w0_00_i = 0.0, w0_11_i = 0.0;
                        double w1_01_r = 0.0, w1_01_i = 0.0, w1_10_r = 0.0, w1_10_i = 0.0;
                        double w1_00_i = 0.0, w1_11_i = 0.0;
                        for (int32_t k = 0; k < n_act; ++k) {
                            const double ca0r = mr->C_re[ma0 + k], ca0i = mr->C_im[ma0 + k];
                            const double ca1r = mr->C_re[ma1 + k], ca1i = mr->C_im[ma1 + k];
                            const double ta0r = mr->T_re[ma0 + k], ta0i = mr->T_im[ma0 + k];
                            const double ta1r = mr->T_re[ma1 + k], ta1i = mr->T_im[ma1 + k];
                            const double cb0r = mr->C_re[nb0 + k], cb0i = mr->C_im[nb0 + k];
                            const double cb1r = mr->C_re[nb1 + k], cb1i = mr->C_im[nb1 + k];
                            const double tb0r = mr->T_re[nb0 + k], tb0i = mr->T_im[nb0 + k];
                            const double tb1r = mr->T_re[nb1 + k], tb1i = mr->T_im[nb1 + k];

                            w0_01_r += ca0r * tb1r + ca0i * tb1i;
                            w0_01_i += ca0r * tb1i - ca0i * tb1r;
                            w0_10_r += ca1r * tb0r + ca1i * tb0i;
                            w0_10_i += ca1r * tb0i - ca1i * tb0r;
                            w0_00_i += ca0r * tb0i - ca0i * tb0r;
                            w0_11_i += ca1r * tb1i - ca1i * tb1r;

                            w1_01_r += cb0r * ta1r + cb0i * ta1i;
                            w1_01_i += cb0r * ta1i - cb0i * ta1r;
                            w1_10_r += cb1r * ta0r + cb1i * ta0i;
                            w1_10_i += cb1r * ta0i - cb1i * ta0r;
                            w1_00_i += cb0r * ta0i - cb0i * ta0r;
                            w1_11_i += cb1r * ta1i - cb1i * ta1r;
                        }
                        const double gx = w0_01_i + w0_10_i - (w1_01_i + w1_10_i);
                        const double gy = -w0_01_r + w0_10_r - (-w1_01_r + w1_10_r);
                        const double gz = w0_00_i - w0_11_i - (w1_00_i - w1_11_i);
                        acc_T += c_light * (gx * Dx + gy * Dy + gz * Dz);
                    }
                }
            }
        }
    }

    mr->t_N[tid_ok]   += acc_N;
    mr->t_T[tid_ok]   += acc_T;
    mr->t_Vne[tid_ok] += acc_Vne;
    mr->t_dx[tid_ok]  += acc_dx;
    mr->t_dy[tid_ok]  += acc_dy;
    mr->t_dz[tid_ok]  += acc_dz;
}

static int32_t qtaim_4c_mol_ref_1e(
    qtaim_ctx *ctx, const qtaim_wfx_4c_density *d,
    double *ref_N_out, double *ref_T_out, double *ref_Vne_out, double ref_dipole_out[3])
{
    *ref_N_out = 0.0; *ref_T_out = 0.0; *ref_Vne_out = 0.0;
    ref_dipole_out[0] = ref_dipole_out[1] = ref_dipole_out[2] = 0.0;
    if (d->n_active_spinors <= 0 || d->n_prims <= 0 || d->n_shells <= 0) return QTAIM_OK;

    const int32_t n_act = d->n_active_spinors;
    const size_t n_ch = (size_t)d->n_prims * 2u;
    const int32_t nt = qtaim_ctx_num_threads(ctx) > 0 ? qtaim_ctx_num_threads(ctx) : 1;

    double *C_re = (double *)calloc(n_ch * (size_t)n_act, sizeof(double));
    double *C_im = (double *)calloc(n_ch * (size_t)n_act, sizeof(double));
    double *T_re = (double *)calloc(n_ch * (size_t)n_act, sizeof(double));
    double *T_im = (double *)calloc(n_ch * (size_t)n_act, sizeof(double));
    size_t *row_off = (size_t *)calloc((size_t)n_act + 1u, sizeof(size_t));
    size_t *row_pos = (size_t *)calloc((size_t)n_act, sizeof(size_t));
    int32_t *col_q = (int32_t *)malloc((d->n_nz > 0 ? d->n_nz : 1u) * sizeof(int32_t));
    double *d_re = (double *)malloc((d->n_nz > 0 ? d->n_nz : 1u) * sizeof(double));
    double *d_im = (double *)malloc((d->n_nz > 0 ? d->n_nz : 1u) * sizeof(double));
    double *t_N = (double *)calloc((size_t)nt, sizeof(double));
    double *t_T = (double *)calloc((size_t)nt, sizeof(double));
    double *t_V = (double *)calloc((size_t)nt, sizeof(double));
    double *tdx = (double *)calloc((size_t)nt, sizeof(double));
    double *tdy = (double *)calloc((size_t)nt, sizeof(double));
    double *tdz = (double *)calloc((size_t)nt, sizeof(double));

    if (!C_re || !C_im || !T_re || !T_im || !row_off || !row_pos || !col_q || !d_re || !d_im ||
        !t_N || !t_T || !t_V || !tdx || !tdy || !tdz) {
        free(C_re); free(C_im); free(T_re); free(T_im); free(row_off); free(row_pos);
        free(col_q); free(d_re); free(d_im);
        free(t_N); free(t_T); free(t_V); free(tdx); free(tdy); free(tdz);
        return QTAIM_ERR_NOMEM;
    }

    for (size_t ch = 0; ch < n_ch; ++ch) {
        for (size_t idx = d->nz_c_off[ch]; idx < d->nz_c_off[ch + 1u]; ++idx) {
            int32_t ai = d->nz_c_ai[idx];
            C_re[ch * (size_t)n_act + (size_t)ai] = d->nz_c_re[idx];
            C_im[ch * (size_t)n_act + (size_t)ai] = d->nz_c_im[idx];
        }
    }
    for (size_t k = 0; k < d->n_nz; ++k) ++row_off[d->nz_ai_p[k] + 1];
    for (int32_t p = 0; p < n_act; ++p) row_off[p + 1] += row_off[p];
    memcpy(row_pos, row_off, (size_t)n_act * sizeof(size_t));
    for (size_t k = 0; k < d->n_nz; ++k) {
        int32_t p = d->nz_ai_p[k];
        size_t dst = row_pos[p]++;
        col_q[dst] = d->nz_ai_q[k];
        d_re[dst] = d->nz_re[k];
        d_im[dst] = d->nz_im[k];
    }

    qtaim_4c_mol_ref_data mr = {
        d, nt, n_act, n_ch, C_re, C_im, T_re, T_im, row_off, col_q, d_re, d_im,
        t_N, t_T, t_V, tdx, tdy, tdz
    };
    qtaim_parallel_for(ctx, (qtaim_int)n_ch, qtaim_4c_mol_tc_worker, &mr);
    qtaim_parallel_for(ctx, (qtaim_int)d->n_shells, qtaim_4c_mol_int_worker, &mr);

    for (int32_t t = 0; t < nt; ++t) {
        *ref_N_out += t_N[t];
        *ref_T_out += t_T[t];
        *ref_Vne_out += t_V[t];
        ref_dipole_out[0] += tdx[t];
        ref_dipole_out[1] += tdy[t];
        ref_dipole_out[2] += tdz[t];
    }
    free(C_re); free(C_im); free(T_re); free(T_im); free(row_off); free(row_pos);
    free(col_q); free(d_re); free(d_im);
    free(t_N); free(t_T); free(t_V); free(tdx); free(tdy); free(tdz);
    return QTAIM_OK;
}

typedef struct qtaim_4c_ref_herm_tab {
    int32_t max_L;
    int32_t nh;
    uint8_t *rec_axis;
    int32_t *rec_i1;
    int32_t *rec_i2;
    double *rec_c2;
} qtaim_4c_ref_herm_tab;

static int32_t qtaim_4c_ref_herm_tab_init(int32_t max_L, qtaim_4c_ref_herm_tab *tab)
{
    memset(tab, 0, sizeof(*tab));
    if (max_L < 0) max_L = 0;
    tab->max_L = max_L;
    tab->nh = (max_L + 1) * (max_L + 2) * (max_L + 3) / 6;
    tab->rec_axis = (uint8_t *)calloc((size_t)tab->nh, sizeof(uint8_t));
    tab->rec_i1 = (int32_t *)calloc((size_t)tab->nh, sizeof(int32_t));
    tab->rec_i2 = (int32_t *)calloc((size_t)tab->nh, sizeof(int32_t));
    tab->rec_c2 = (double *)calloc((size_t)tab->nh, sizeof(double));
    if (!tab->rec_axis || !tab->rec_i1 || !tab->rec_i2 || !tab->rec_c2) {
        free(tab->rec_axis); free(tab->rec_i1); free(tab->rec_i2); free(tab->rec_c2);
        memset(tab, 0, sizeof(*tab));
        return QTAIM_ERR_NOMEM;
    }
    for (int32_t s = 1; s <= max_L; ++s) {
        for (int32_t t = s; t >= 0; --t) {
            for (int32_t u = s - t; u >= 0; --u) {
                int32_t v = s - t - u;
                int32_t h = qtaim_tuv_idx(t, u, v);
                if (t > 0) {
                    tab->rec_axis[h] = 0;
                    tab->rec_i1[h] = qtaim_tuv_idx(t - 1, u, v);
                    tab->rec_c2[h] = (double)(t - 1);
                    tab->rec_i2[h] = (t > 1) ? qtaim_tuv_idx(t - 2, u, v) : 0;
                } else if (u > 0) {
                    tab->rec_axis[h] = 1;
                    tab->rec_i1[h] = qtaim_tuv_idx(0, u - 1, v);
                    tab->rec_c2[h] = (double)(u - 1);
                    tab->rec_i2[h] = (u > 1) ? qtaim_tuv_idx(0, u - 2, v) : 0;
                } else {
                    tab->rec_axis[h] = 2;
                    tab->rec_i1[h] = qtaim_tuv_idx(0, 0, v - 1);
                    tab->rec_c2[h] = (double)(v - 1);
                    tab->rec_i2[h] = (v > 1) ? qtaim_tuv_idx(0, 0, v - 2) : 0;
                }
            }
        }
    }
    return QTAIM_OK;
}

static void qtaim_4c_ref_herm_tab_free(qtaim_4c_ref_herm_tab *tab)
{
    free(tab->rec_axis); free(tab->rec_i1); free(tab->rec_i2); free(tab->rec_c2);
    memset(tab, 0, sizeof(*tab));
}

static void qtaim_4c_boys_arb(int32_t m_max, double T, double *F)
{
    if (T <= 1e-15) {
        for (int32_t m = 0; m <= m_max; ++m) {
            F[m] = 1.0 / (double)(2 * m + 1) - T / (double)(2 * m + 3);
        }
        return;
    }
    const double asym_T = (m_max > 13) ? (2.5 * (double)m_max + 70.0) : 62.0;
    if (T >= asym_T) {
        const double inv_2T = 0.5 / T;
        F[0] = 0.5 * QTAIM_SQRT_PI / sqrt(T);
        for (int32_t m = 1; m <= m_max; ++m) F[m] = (double)(2 * m - 1) * inv_2T * F[m - 1];
        return;
    }
    const double exp_mT = exp(-T);
    const double down_T = (m_max > 13) ? ((double)m_max + 20.0) : 18.0;
    if (T < down_T) {
        const int32_t m_seed = m_max + 24;
        const double two_T = 2.0 * T;
        double denom = (double)(2 * m_seed + 1);
        double term = 1.0 / denom;
        double sum = term;
        for (int32_t k = 1; k < 200; ++k) {
            denom += 2.0;
            term *= two_T / denom;
            sum += term;
            if (term <= 1e-16 * sum) break;
        }
        double fm = exp_mT * sum;
        for (int32_t m = m_seed - 1; m >= 0; --m) {
            fm = (two_T * fm + exp_mT) / (double)(2 * m + 1);
            if (m <= m_max) F[m] = fm;
        }
    } else {
        const double sT = sqrt(T);
        const double inv_2T = 0.5 / T;
        F[0] = (0.5 * QTAIM_SQRT_PI / sT) * erf(sT);
        for (int32_t m = 0; m < m_max; ++m) F[m + 1] = ((double)(2 * m + 1) * F[m] - exp_mT) * inv_2T;
    }
}

static void qtaim_4c_hermite_R_arb(
    int32_t L, const double X[3], const double *seed,
    const qtaim_4c_ref_herm_tab *tab, double *R)
{
    R[0] = seed[L];
    for (int32_t n = L - 1; n >= 0; --n) {
        const int32_t k = L - n;
        const int32_t nh = (k + 1) * (k + 2) * (k + 3) / 6;
        for (int32_t h = nh - 1; h > 0; --h) {
            R[h] = X[tab->rec_axis[h]] * R[tab->rec_i1[h]] + tab->rec_c2[h] * R[tab->rec_i2[h]];
        }
        R[0] = seed[n];
    }
}

typedef struct qtaim_4c_nz_h_entry {
    uint8_t t, u, v;
    double val;
} qtaim_4c_nz_h_entry;

typedef struct qtaim_4c_ref_hartree_ctx {
    const qtaim_4c_iqa_engine *eng;
    const qtaim_4c_ref_herm_tab *htab;
    const size_t *hc_off;
    const qtaim_4c_nz_h_entry *hc_nz;
    const qtaim_4c_nz_h_entry *hc_nz_sgn;
    const size_t *hg_off;
    const qtaim_4c_nz_h_entry *hgx_nz, *hgy_nz, *hgz_nz;
    const qtaim_4c_nz_h_entry *hgx_sgn, *hgy_sgn, *hgz_sgn;
    int32_t n_threads;
    double *thr_hc, *thr_hg, *thr_hb;
} qtaim_4c_ref_hartree_ctx;

static void qtaim_4c_ref_hartree_row(
    const qtaim_4c_ref_hartree_ctx *hc, size_t i,
    double *F, double *seed, double *RC, double *RK,
    double *acc_c, double *acc_g, double *acc_b)
{
    const qtaim_4c_iqa_engine *eng = hc->eng;
    const qtaim_4c_sp_pair *sp1 = &eng->sp_pairs[i];
    const size_t c1_b = hc->hc_off[i], c1_e = hc->hc_off[i + 1u];
    const size_t g1_b = hc->hg_off[i], g1_e = hc->hg_off[i + 1u];
    const int do1_c = (eng->need_coul && c1_b < c1_e);
    const int do1_g = (eng->need_gaunt && g1_b < g1_e);
    if (!do1_c && !do1_g) return;

    const double p1 = sp1->p;
    for (size_t j = i; j < eng->n_sp_pairs; ++j) {
        const qtaim_4c_sp_pair *sp2 = &eng->sp_pairs[j];
        const size_t c2_b = hc->hc_off[j], c2_e = hc->hc_off[j + 1u];
        const size_t g2_b = hc->hg_off[j], g2_e = hc->hg_off[j + 1u];
        const int do_c = do1_c && (c2_b < c2_e);
        const int do_g = do1_g && (g2_b < g2_e);
        const int do_b = eng->need_breit && do_g;
        if (!do_c && !do_g) continue;

        const double p2 = sp2->p;
        const double sum_p = p1 + p2;
        const double theta = (p1 * p2) / sum_p;
        const double X[3] = {
            sp1->P[0] - sp2->P[0],
            sp1->P[1] - sp2->P[1],
            sp1->P[2] - sp2->P[2]
        };
        const double T = theta * (X[0] * X[0] + X[1] * X[1] + X[2] * X[2]);
        const int32_t L_c = do_c ? (sp1->L_c + sp2->L_c) : 0;
        const int32_t L_g = do_g ? (sp1->L_ls + sp2->L_ls) : 0;
        const int32_t L_rc = L_c > L_g ? L_c : L_g;
        const int32_t L_rk = do_b ? (L_g + 2) : 0;
        const int32_t L_boys = L_rk > L_rc ? L_rk : L_rc;

        qtaim_4c_boys_arb(L_boys, T, F);
        const double gfac = pow(QTAIM_PI / sum_p, 1.5);
        const double prefC2 = gfac * (QTAIM_TWO_PI / theta);
        double m2t = 1.0;
        for (int32_t n = 0; n <= L_rc; ++n) {
            seed[n] = prefC2 * m2t * F[n];
            m2t *= (-2.0 * theta);
        }
        qtaim_4c_hermite_R_arb(L_rc, X, seed, hc->htab, RC);

        const double mult = (i == j) ? 0.5 : 1.0;
        if (do_c) {
            double vc = 0.0;
            for (size_t k1 = c1_b; k1 < c1_e; ++k1) {
                const int32_t t1 = hc->hc_nz[k1].t, u1 = hc->hc_nz[k1].u, v1 = hc->hc_nz[k1].v;
                double s2 = 0.0;
                for (size_t k2 = c2_b; k2 < c2_e; ++k2) {
                    const qtaim_4c_nz_h_entry *e2 = &hc->hc_nz_sgn[k2];
                    s2 += e2->val * RC[qtaim_tuv_idx(t1 + e2->t, u1 + e2->u, v1 + e2->v)];
                }
                vc += hc->hc_nz[k1].val * s2;
            }
            *acc_c += mult * vc;
        }
        if (do_g) {
            const qtaim_4c_nz_h_entry *g1[3] = {hc->hgx_nz, hc->hgy_nz, hc->hgz_nz};
            const qtaim_4c_nz_h_entry *g2[3] = {hc->hgx_sgn, hc->hgy_sgn, hc->hgz_sgn};
            double vg = 0.0;
            for (int32_t ax = 0; ax < 3; ++ax) {
                for (size_t k1 = g1_b; k1 < g1_e; ++k1) {
                    const double w1 = g1[ax][k1].val;
                    if (w1 == 0.0) continue;
                    const int32_t t1 = g1[ax][k1].t, u1 = g1[ax][k1].u, v1 = g1[ax][k1].v;
                    double s2 = 0.0;
                    for (size_t k2 = g2_b; k2 < g2_e; ++k2) {
                        const double w2 = g2[ax][k2].val;
                        if (w2 != 0.0) {
                            s2 += w2 * RC[qtaim_tuv_idx(t1 + g2[ax][k2].t, u1 + g2[ax][k2].u, v1 + g2[ax][k2].v)];
                        }
                    }
                    vg += w1 * s2;
                }
            }
            *acc_g -= mult * vg;

            if (do_b) {
                const double prefK2 = gfac * (-QTAIM_PI / (theta * theta));
                const double Km0 = -((2.0 * T + 1.0) * F[0] + exp(-T));
                seed[0] = prefK2 * Km0;
                double m2tk = -2.0 * theta;
                for (int32_t n = 1; n <= L_rk; ++n) {
                    seed[n] = prefK2 * m2tk * (F[n - 1] - F[n]);
                    m2tk *= (-2.0 * theta);
                }
                qtaim_4c_hermite_R_arb(L_rk, X, seed, hc->htab, RK);
                double vb = 0.0;
                for (size_t k1 = g1_b; k1 < g1_e; ++k1) {
                    const int32_t t1 = g1[0][k1].t, u1 = g1[0][k1].u, v1 = g1[0][k1].v;
                    const double a0 = g1[0][k1].val, a1 = g1[1][k1].val, a2 = g1[2][k1].val;
                    for (size_t k2 = g2_b; k2 < g2_e; ++k2) {
                        const int32_t tt = t1 + g2[0][k2].t;
                        const int32_t uu = u1 + g2[0][k2].u;
                        const int32_t vv = v1 + g2[0][k2].v;
                        const double b0 = g2[0][k2].val, b1 = g2[1][k2].val, b2 = g2[2][k2].val;
                        const double rxx = RK[qtaim_tuv_idx(tt + 2, uu, vv)];
                        const double rxy = RK[qtaim_tuv_idx(tt + 1, uu + 1, vv)];
                        const double rxz = RK[qtaim_tuv_idx(tt + 1, uu, vv + 1)];
                        const double ryy = RK[qtaim_tuv_idx(tt, uu + 2, vv)];
                        const double ryz = RK[qtaim_tuv_idx(tt, uu + 1, vv + 1)];
                        const double rzz = RK[qtaim_tuv_idx(tt, uu, vv + 2)];
                        vb += b0 * (a0 * rxx + a1 * rxy + a2 * rxz) +
                              b1 * (a0 * rxy + a1 * ryy + a2 * ryz) +
                              b2 * (a0 * rxz + a1 * ryz + a2 * rzz);
                    }
                }
                *acc_b += 0.5 * mult * vb;
            }
        }
    }
}

static void qtaim_4c_ref_hartree_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    const qtaim_4c_ref_hartree_ctx *hc = (const qtaim_4c_ref_hartree_ctx *)arg;
    const int32_t t_ok = (tid >= 0 && tid < hc->n_threads) ? tid : 0;
    const size_t n_sp = hc->eng->n_sp_pairs;
    const size_t nh = (size_t)hc->htab->nh;
    const size_t l_sz = (size_t)(hc->htab->max_L + 3);
    double *F = (double *)malloc(l_sz * sizeof(double));
    double *seed = (double *)malloc(l_sz * sizeof(double));
    double *RC = (double *)malloc(nh * sizeof(double));
    double *RK = hc->eng->need_breit ? (double *)malloc(nh * sizeof(double)) : NULL;
    if (!F || !seed || !RC || (hc->eng->need_breit && !RK)) {
        free(F); free(seed); free(RC); free(RK);
        return;
    }
    double ac = 0.0, ag = 0.0, ab = 0.0;
    for (qtaim_int item = begin; item < end; ++item) {
        const size_t i0 = (size_t)item;
        qtaim_4c_ref_hartree_row(hc, i0, F, seed, RC, RK, &ac, &ag, &ab);
        const size_t i1 = n_sp - 1u - i0;
        if (i1 != i0) qtaim_4c_ref_hartree_row(hc, i1, F, seed, RC, RK, &ac, &ag, &ab);
    }
    hc->thr_hc[t_ok] += ac;
    hc->thr_hg[t_ok] += ag;
    hc->thr_hb[t_ok] += ab;
    free(F); free(seed); free(RC); free(RK);
}

static int32_t qtaim_4c_mol_ref_2e_hartree(
    const qtaim_ctx *ctx, const qtaim_4c_iqa_engine *eng,
    const qtaim_4c_ref_herm_tab *htab,
    double *h_coul_out, double *h_gaunt_out, double *h_breit_out)
{
    *h_coul_out = 0.0;
    *h_gaunt_out = 0.0;
    *h_breit_out = 0.0;
    const size_t n_sp = eng->n_sp_pairs;
    if (n_sp == 0u) return QTAIM_OK;

    size_t *hc_off = (size_t *)calloc(n_sp + 1u, sizeof(size_t));
    size_t *hg_off = (size_t *)calloc(n_sp + 1u, sizeof(size_t));
    if (!hc_off || !hg_off) { free(hc_off); free(hg_off); return QTAIM_ERR_NOMEM; }

    for (size_t i = 0; i < n_sp; ++i) {
        const qtaim_4c_sp_pair *sp = &eng->sp_pairs[i];
        size_t nc = 0, ng = 0;
        if (eng->need_coul && sp->has_h_coul) {
            const double *hc = eng->h_coul_tab + sp->h_off;
            const int32_t n_tuv_c = qtaim_tuv_idx(sp->L_c + 1, 0, 0);
            for (int32_t tuv = 0; tuv < n_tuv_c; ++tuv) if (hc[tuv] != 0.0) ++nc;
        }
        if (eng->need_gaunt && sp->has_h_gaunt) {
            const double *hx = eng->h_jx_tab + sp->h_off;
            const double *hy = eng->h_jy_tab + sp->h_off;
            const double *hz = eng->h_jz_tab + sp->h_off;
            const int32_t n_tuv_g = qtaim_tuv_idx(sp->L_ls + 1, 0, 0);
            for (int32_t tuv = 0; tuv < n_tuv_g; ++tuv) {
                if (hx[tuv] != 0.0 || hy[tuv] != 0.0 || hz[tuv] != 0.0) ++ng;
            }
        }
        hc_off[i + 1u] = hc_off[i] + nc;
        hg_off[i + 1u] = hg_off[i] + ng;
    }

    const size_t nnz_c = hc_off[n_sp], nnz_g = hg_off[n_sp];
    if (nnz_c == 0u && nnz_g == 0u) {
        free(hc_off); free(hg_off);
        return QTAIM_OK;
    }

    qtaim_4c_nz_h_entry *hc_nz = nnz_c > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_c * sizeof(*hc_nz)) : NULL;
    qtaim_4c_nz_h_entry *hc_sgn = nnz_c > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_c * sizeof(*hc_sgn)) : NULL;
    qtaim_4c_nz_h_entry *hgx_nz = nnz_g > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_g * sizeof(*hgx_nz)) : NULL;
    qtaim_4c_nz_h_entry *hgy_nz = nnz_g > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_g * sizeof(*hgy_nz)) : NULL;
    qtaim_4c_nz_h_entry *hgz_nz = nnz_g > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_g * sizeof(*hgz_nz)) : NULL;
    qtaim_4c_nz_h_entry *hgx_sgn = nnz_g > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_g * sizeof(*hgx_sgn)) : NULL;
    qtaim_4c_nz_h_entry *hgy_sgn = nnz_g > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_g * sizeof(*hgy_sgn)) : NULL;
    qtaim_4c_nz_h_entry *hgz_sgn = nnz_g > 0u ? (qtaim_4c_nz_h_entry *)malloc(nnz_g * sizeof(*hgz_sgn)) : NULL;

    int32_t n_threads = qtaim_ctx_num_threads(ctx);
    if (n_threads < 1) n_threads = 1;
    double *thr_hc = (double *)calloc((size_t)n_threads, sizeof(double));
    double *thr_hg = (double *)calloc((size_t)n_threads, sizeof(double));
    double *thr_hb = (double *)calloc((size_t)n_threads, sizeof(double));

    if ((nnz_c > 0u && (!hc_nz || !hc_sgn)) ||
        (nnz_g > 0u && (!hgx_nz || !hgy_nz || !hgz_nz || !hgx_sgn || !hgy_sgn || !hgz_sgn)) ||
        !thr_hc || !thr_hg || !thr_hb) {
        free(hc_off); free(hg_off);
        free(hc_nz); free(hc_sgn);
        free(hgx_nz); free(hgy_nz); free(hgz_nz);
        free(hgx_sgn); free(hgy_sgn); free(hgz_sgn);
        free(thr_hc); free(thr_hg); free(thr_hb);
        return QTAIM_ERR_NOMEM;
    }

    size_t pc = 0, pg = 0;
    for (size_t i = 0; i < n_sp; ++i) {
        const qtaim_4c_sp_pair *sp = &eng->sp_pairs[i];
        if (eng->need_coul && sp->has_h_coul) {
            const double *hc = eng->h_coul_tab + sp->h_off;
            for (int32_t s = 0; s <= sp->L_c; ++s) {
                const double sgn = (s & 1) ? -1.0 : 1.0;
                for (int32_t t = s; t >= 0; --t) {
                    for (int32_t u = s - t; u >= 0; --u) {
                        const int32_t v = s - t - u;
                        const double w = hc[qtaim_tuv_idx(t, u, v)];
                        if (w != 0.0) {
                            hc_nz[pc] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, w};
                            hc_sgn[pc] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, sgn * w};
                            ++pc;
                        }
                    }
                }
            }
        }
        if (eng->need_gaunt && sp->has_h_gaunt) {
            const double *hx = eng->h_jx_tab + sp->h_off;
            const double *hy = eng->h_jy_tab + sp->h_off;
            const double *hz = eng->h_jz_tab + sp->h_off;
            for (int32_t s = 0; s <= sp->L_ls; ++s) {
                const double sgn = (s & 1) ? -1.0 : 1.0;
                for (int32_t t = s; t >= 0; --t) {
                    for (int32_t u = s - t; u >= 0; --u) {
                        const int32_t v = s - t - u;
                        const int32_t id = qtaim_tuv_idx(t, u, v);
                        const double wx = hx[id], wy = hy[id], wz = hz[id];
                        if (wx != 0.0 || wy != 0.0 || wz != 0.0) {
                            hgx_nz[pg] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, wx};
                            hgy_nz[pg] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, wy};
                            hgz_nz[pg] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, wz};
                            hgx_sgn[pg] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, sgn * wx};
                            hgy_sgn[pg] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, sgn * wy};
                            hgz_sgn[pg] = (qtaim_4c_nz_h_entry){(uint8_t)t, (uint8_t)u, (uint8_t)v, sgn * wz};
                            ++pg;
                        }
                    }
                }
            }
        }
    }

    qtaim_4c_ref_hartree_ctx hctx = {
        eng, htab, hc_off, hc_nz, hc_sgn, hg_off,
        hgx_nz, hgy_nz, hgz_nz, hgx_sgn, hgy_sgn, hgz_sgn,
        n_threads, thr_hc, thr_hg, thr_hb
    };
    const size_t n_pairs = (n_sp + 1u) / 2u;
    qtaim_parallel_for(ctx, (qtaim_int)n_pairs, qtaim_4c_ref_hartree_worker, &hctx);

    for (int32_t t = 0; t < n_threads; ++t) {
        *h_coul_out += thr_hc[t];
        *h_gaunt_out += thr_hg[t];
        *h_breit_out += thr_hb[t];
    }

    free(hc_off); free(hg_off);
    free(hc_nz); free(hc_sgn);
    free(hgx_nz); free(hgy_nz); free(hgz_nz);
    free(hgx_sgn); free(hgy_sgn); free(hgz_sgn);
    free(thr_hc); free(thr_hg); free(thr_hb);
    return QTAIM_OK;
}

typedef struct qtaim_4c_pp_nz_term {
    uint8_t t, u, v;
    double w;
    double w_sgn;
} qtaim_4c_pp_nz_term;

typedef struct qtaim_4c_ref_eri_ctx {
    const qtaim_4c_iqa_engine *eng;
    const qtaim_4c_ref_herm_tab *htab;
    const double *P_re;
    const double *P_im;
    int32_t p_dim;
    const double *q_sp_c;
    const double *q_sp_ls;
    double p_bound;
    double screen_tol;
    const size_t *pp_term_off;
    const qtaim_4c_pp_nz_term *pp_terms;
    int32_t n_threads;
    double *thr_xc_c, *thr_xc_g, *thr_xc_b;
} qtaim_4c_ref_eri_ctx;

static void qtaim_4c_eval_pp_eri(
    const qtaim_4c_pp_nz_term *t1, size_t n1,
    const qtaim_4c_pp_nz_term *t2, size_t n2,
    const double *RC, const double *RK, int need_breit,
    double *ic_out, double ik_out[3][3])
{
    double ic = 0.0;
    double k00 = 0.0, k01 = 0.0, k02 = 0.0, k11 = 0.0, k12 = 0.0, k22 = 0.0;
    for (size_t a = 0; a < n1; ++a) {
        const int32_t t_a = t1[a].t, u_a = t1[a].u, v_a = t1[a].v;
        const double w1 = t1[a].w;
        double s2_c = 0.0;
        double s00 = 0.0, s01 = 0.0, s02 = 0.0, s11 = 0.0, s12 = 0.0, s22 = 0.0;
        for (size_t b = 0; b < n2; ++b) {
            const int32_t tt = t_a + t2[b].t, uu = u_a + t2[b].u, vv = v_a + t2[b].v;
            const double w2 = t2[b].w_sgn;
            s2_c += w2 * RC[qtaim_tuv_idx(tt, uu, vv)];
            if (need_breit) {
                s00 += w2 * RK[qtaim_tuv_idx(tt + 2, uu, vv)];
                s01 += w2 * RK[qtaim_tuv_idx(tt + 1, uu + 1, vv)];
                s02 += w2 * RK[qtaim_tuv_idx(tt + 1, uu, vv + 1)];
                s11 += w2 * RK[qtaim_tuv_idx(tt, uu + 2, vv)];
                s12 += w2 * RK[qtaim_tuv_idx(tt, uu + 1, vv + 1)];
                s22 += w2 * RK[qtaim_tuv_idx(tt, uu, vv + 2)];
            }
        }
        ic += w1 * s2_c;
        if (need_breit) {
            k00 += w1 * s00; k01 += w1 * s01; k02 += w1 * s02;
            k11 += w1 * s11; k12 += w1 * s12; k22 += w1 * s22;
        }
    }
    *ic_out = ic;
    if (need_breit) {
        ik_out[0][0] = k00; ik_out[0][1] = k01; ik_out[0][2] = k02;
        ik_out[1][0] = k01; ik_out[1][1] = k11; ik_out[1][2] = k12;
        ik_out[2][0] = k02; ik_out[2][1] = k12; ik_out[2][2] = k22;
    }
}

static void qtaim_4c_ref_eri_accum_pair(
    const qtaim_4c_ref_eri_ctx *ec, size_t i,
    double *F, double *seed, double *RC, double *RK,
    double *acc_c, double *acc_g, double *acc_b)
{
    const qtaim_4c_iqa_engine *eng = ec->eng;
    const qtaim_4c_sp_pair *sp1 = &eng->sp_pairs[i];
    const double p1 = sp1->p;
    const int sym1 = (sp1->sa < sp1->sb);
    const int have_k2 = (eng->n_k2_act > 0 && eng->n_k2_nz > 0 && eng->c_k2_pack != NULL);
    const int32_t nk = eng->n_k2_act;

    for (size_t j = i; j < eng->n_sp_pairs; ++j) {
        const qtaim_4c_sp_pair *sp2 = &eng->sp_pairs[j];
        const int do_c = eng->need_coul && (sp1->has_ll || sp1->has_ss) && (sp2->has_ll || sp2->has_ss) &&
                         (ec->q_sp_c[i] * ec->q_sp_c[j] * ec->p_bound >= ec->screen_tol);
        const int do_ls = eng->need_gaunt && sp1->has_ls && sp2->has_ls &&
                          (ec->q_sp_ls[i] * ec->q_sp_ls[j] * ec->p_bound >= ec->screen_tol);
        if (!do_c && !do_ls) continue;

        const double p2 = sp2->p;
        const double sum_p = p1 + p2;
        const double theta = (p1 * p2) / sum_p;
        const double X[3] = {
            sp1->P[0] - sp2->P[0],
            sp1->P[1] - sp2->P[1],
            sp1->P[2] - sp2->P[2]
        };
        const double T = theta * (X[0] * X[0] + X[1] * X[1] + X[2] * X[2]);
        const int32_t L_c = do_c ? (sp1->L_c + sp2->L_c) : 0;
        const int32_t L_ls = do_ls ? (sp1->L_ls + sp2->L_ls) : 0;
        const int32_t L_rc = L_c > L_ls ? L_c : L_ls;
        const int32_t L_rk = (eng->need_breit && do_ls) ? (L_ls + 2) : 0;
        const int32_t L_boys = L_rk > L_rc ? L_rk : L_rc;

        qtaim_4c_boys_arb(L_boys, T, F);
        const double gfac = pow(QTAIM_PI / sum_p, 1.5);
        const double prefC2 = gfac * (QTAIM_TWO_PI / theta);
        double m2t = 1.0;
        for (int32_t n = 0; n <= L_rc; ++n) {
            seed[n] = prefC2 * m2t * F[n];
            m2t *= (-2.0 * theta);
        }
        qtaim_4c_hermite_R_arb(L_rc, X, seed, ec->htab, RC);
        if (eng->need_breit && do_ls) {
            const double prefK2 = gfac * (-QTAIM_PI / (theta * theta));
            const double Km0 = -((2.0 * T + 1.0) * F[0] + exp(-T));
            seed[0] = prefK2 * Km0;
            double m2tk = -2.0 * theta;
            for (int32_t n = 1; n <= L_rk; ++n) {
                seed[n] = prefK2 * m2tk * (F[n - 1] - F[n]);
                m2tk *= (-2.0 * theta);
            }
            qtaim_4c_hermite_R_arb(L_rk, X, seed, ec->htab, RK);
        }

        const int sym2 = (sp2->sa < sp2->sb);
        const double sym12 = (i == j) ? 1.0 : 2.0;

        for (uint32_t a1 = 0; a1 < sp1->n_prim_pairs; ++a1) {
            const size_t idx1 = sp1->prim_pair_off + (size_t)a1;
            const qtaim_4c_prim_pair *pp1 = &eng->prim_pairs[idx1];
            if ((pp1->is_ls && !do_ls) || (!pp1->is_ls && !do_c)) continue;
            const size_t tb1 = ec->pp_term_off[idx1], te1 = ec->pp_term_off[idx1 + 1u];
            if (tb1 >= te1) continue;

            for (uint32_t a2 = 0; a2 < sp2->n_prim_pairs; ++a2) {
                const size_t idx2 = sp2->prim_pair_off + (size_t)a2;
                const qtaim_4c_prim_pair *pp2 = &eng->prim_pairs[idx2];
                if (pp2->is_ls != pp1->is_ls) continue;
                const size_t tb2 = ec->pp_term_off[idx2], te2 = ec->pp_term_off[idx2 + 1u];
                if (tb2 >= te2) continue;

                double ic = 0.0;
                double ik[3][3] = {{0.0}};
                const int need_b_pp = eng->need_breit && pp1->is_ls;
                qtaim_4c_eval_pp_eri(ec->pp_terms + tb1, te1 - tb1,
                                     ec->pp_terms + tb2, te2 - tb2,
                                     RC, RK, need_b_pp, &ic, ik);

                const int32_t ord1[2][2] = {{pp1->mu, pp1->nu}, {pp1->nu, pp1->mu}};
                const int32_t o2[2][2] = {{pp2->mu, pp2->nu}, {pp2->nu, pp2->mu}};
                const int n_o1 = sym1 ? 2 : 1;
                const int n_o2 = sym2 ? 2 : 1;

                if (!pp1->is_ls) {
                    double wc_ex = 0.0;
                    for (int p1_i = 0; p1_i < n_o1; ++p1_i) {
                        const int32_t am1 = eng->prim_act_id[ord1[p1_i][0]];
                        const int32_t an1 = eng->prim_act_id[ord1[p1_i][1]];
                        for (int p2_i = 0; p2_i < n_o2; ++p2_i) {
                            const int32_t am2 = eng->prim_act_id[o2[p2_i][0]];
                            const int32_t an2 = eng->prim_act_id[o2[p2_i][1]];
                            for (int32_t s1 = 0; s1 < 2; ++s1) {
                                const size_t r1 = (size_t)(am1 * 2 + s1) * (size_t)ec->p_dim;
                                const size_t c1 = (size_t)(an1 * 2 + s1);
                                for (int32_t s2 = 0; s2 < 2; ++s2) {
                                    const size_t r2 = (size_t)(am2 * 2 + s2) * (size_t)ec->p_dim;
                                    const size_t c2 = (size_t)(an2 * 2 + s2);
                                    const double p1_re = ec->P_re[r1 + c2], p1_im = ec->P_im[r1 + c2];
                                    const double p2_re = ec->P_re[r2 + c1], p2_im = ec->P_im[r2 + c1];
                                    wc_ex += p1_re * p2_re - p1_im * p2_im;
                                }
                            }
                        }
                    }
                    *acc_c += -0.5 * sym12 * ic * wc_ex;
                    if (have_k2 && pp1->is_k2 && pp2->is_k2) {
                        double wk2 = 0.0;
                        for (int p1_i = 0; p1_i < n_o1; ++p1_i) {
                            const int32_t km1 = eng->prim_k2_id[ord1[p1_i][0]];
                            const int32_t kn1 = eng->prim_k2_id[ord1[p1_i][1]];
                            const double *cm1 = eng->c_k2_pack + (size_t)km1 * 4u * (size_t)nk;
                            const double *cn1 = eng->c_k2_pack + (size_t)kn1 * 4u * (size_t)nk;
                            for (int p2_i = 0; p2_i < n_o2; ++p2_i) {
                                const int32_t km2 = eng->prim_k2_id[o2[p2_i][0]];
                                const int32_t kn2 = eng->prim_k2_id[o2[p2_i][1]];
                                const double *cm2 = eng->c_k2_pack + (size_t)km2 * 4u * (size_t)nk;
                                const double *cn2 = eng->c_k2_pack + (size_t)kn2 * 4u * (size_t)nk;
                                for (size_t nz = 0; nz < eng->n_k2_nz; ++nz) {
                                    const qtaim_4c_k2_nz *knz = &eng->k2_nz[nz];
                                    double a1r = 0.0, a1i = 0.0, a2r = 0.0, a2i = 0.0;
                                    for (int32_t s = 0; s < 2; ++s) {
                                        const double umr = cm1[(size_t)(s * 2) * (size_t)nk + knz->u];
                                        const double umi = cm1[(size_t)(s * 2 + 1) * (size_t)nk + knz->u];
                                        const double vnr = cn1[(size_t)(s * 2) * (size_t)nk + knz->v];
                                        const double vni = cn1[(size_t)(s * 2 + 1) * (size_t)nk + knz->v];
                                        a1r += umr * vnr + umi * vni;
                                        a1i += umr * vni - umi * vnr;
                                        const double xmr = cm2[(size_t)(s * 2) * (size_t)nk + knz->x];
                                        const double xmi = cm2[(size_t)(s * 2 + 1) * (size_t)nk + knz->x];
                                        const double ynr = cn2[(size_t)(s * 2) * (size_t)nk + knz->y];
                                        const double yni = cn2[(size_t)(s * 2 + 1) * (size_t)nk + knz->y];
                                        a2r += xmr * ynr + xmi * yni;
                                        a2i += xmr * yni - xmi * ynr;
                                    }
                                    const double p12r = a1r * a2r - a1i * a2i;
                                    const double p12i = a1r * a2i + a1i * a2r;
                                    wk2 += knz->lr * p12r - knz->li * p12i;
                                }
                            }
                        }
                        *acc_c += 0.5 * sym12 * ic * wk2;
                    }
                } else {
                    double tr_m_diag = 0.0;
                    double tr_m_ik = 0.0;
                    for (int p1_i = 0; p1_i < n_o1; ++p1_i) {
                        const int32_t am1 = eng->prim_act_id[ord1[p1_i][0]];
                        const int32_t an1 = eng->prim_act_id[ord1[p1_i][1]];
                        for (int p2_i = 0; p2_i < n_o2; ++p2_i) {
                            const int32_t am2 = eng->prim_act_id[o2[p2_i][0]];
                            const int32_t an2 = eng->prim_act_id[o2[p2_i][1]];
                            double Ar[2][2], Ai[2][2], Br[2][2], Bi[2][2];
                            for (int32_t r = 0; r < 2; ++r) {
                                for (int32_t c = 0; c < 2; ++c) {
                                    const size_t ia = (size_t)(am1 * 2 + r) * (size_t)ec->p_dim + (size_t)(an2 * 2 + c);
                                    const size_t ib = (size_t)(am2 * 2 + r) * (size_t)ec->p_dim + (size_t)(an1 * 2 + c);
                                    Ar[r][c] = ec->P_re[ia]; Ai[r][c] = ec->P_im[ia];
                                    Br[r][c] = ec->P_re[ib]; Bi[r][c] = ec->P_im[ib];
                                }
                            }
                            for (int32_t j_op = 0; j_op < 3; ++j_op) {
                                double SBr[2][2], SBi[2][2];
                                if (j_op == 0) {
                                    for (int c = 0; c < 2; ++c) {
                                        SBr[0][c] = Br[1][c]; SBi[0][c] = Bi[1][c];
                                        SBr[1][c] = Br[0][c]; SBi[1][c] = Bi[0][c];
                                    }
                                } else if (j_op == 1) {
                                    for (int c = 0; c < 2; ++c) {
                                        SBr[0][c] = -Bi[1][c]; SBi[0][c] =  Br[1][c];
                                        SBr[1][c] =  Bi[0][c]; SBi[1][c] = -Br[0][c];
                                    }
                                } else {
                                    for (int c = 0; c < 2; ++c) {
                                        SBr[0][c] =  Br[0][c]; SBi[0][c] =  Bi[0][c];
                                        SBr[1][c] = -Br[1][c]; SBi[1][c] = -Bi[1][c];
                                    }
                                }
                                double Cr[2][2] = {{0.0}}, Ci[2][2] = {{0.0}};
                                for (int r = 0; r < 2; ++r) {
                                    for (int c = 0; c < 2; ++c) {
                                        for (int m = 0; m < 2; ++m) {
                                            Cr[r][c] += Ar[r][m] * SBr[m][c] - Ai[r][m] * SBi[m][c];
                                            Ci[r][c] += Ar[r][m] * SBi[m][c] + Ai[r][m] * SBr[m][c];
                                        }
                                    }
                                }
                                const double m0j = Cr[0][1] + Cr[1][0];
                                const double m1j = Ci[0][1] - Ci[1][0];
                                const double m2j = Cr[0][0] - Cr[1][1];
                                if (j_op == 0) tr_m_diag += m0j;
                                else if (j_op == 1) tr_m_diag += m1j;
                                else tr_m_diag += m2j;
                                if (need_b_pp) {
                                    tr_m_ik += m0j * ik[0][j_op] + m1j * ik[1][j_op] + m2j * ik[2][j_op];
                                }
                            }
                        }
                    }
                    *acc_g += 0.5 * sym12 * ic * tr_m_diag;
                    if (need_b_pp) *acc_b += -0.25 * sym12 * tr_m_ik;

                    if (have_k2 && pp1->is_k2 && pp2->is_k2) {
                        double wk2_g = 0.0, wk2_b = 0.0;
                        for (int p1_i = 0; p1_i < n_o1; ++p1_i) {
                            const int32_t km1 = eng->prim_k2_id[ord1[p1_i][0]];
                            const int32_t kn1 = eng->prim_k2_id[ord1[p1_i][1]];
                            const double *cm1 = eng->c_k2_pack + (size_t)km1 * 4u * (size_t)nk;
                            const double *cn1 = eng->c_k2_pack + (size_t)kn1 * 4u * (size_t)nk;
                            for (int p2_i = 0; p2_i < n_o2; ++p2_i) {
                                const int32_t km2 = eng->prim_k2_id[o2[p2_i][0]];
                                const int32_t kn2 = eng->prim_k2_id[o2[p2_i][1]];
                                const double *cm2 = eng->c_k2_pack + (size_t)km2 * 4u * (size_t)nk;
                                const double *cn2 = eng->c_k2_pack + (size_t)kn2 * 4u * (size_t)nk;
                                for (size_t nz = 0; nz < eng->n_k2_nz; ++nz) {
                                    const qtaim_4c_k2_nz *knz = &eng->k2_nz[nz];
                                    const double c1r[2] = {cm1[knz->u], cm1[2 * nk + knz->u]};
                                    const double c1i[2] = {cm1[nk + knz->u], cm1[3 * nk + knz->u]};
                                    const double d1r[2] = {cn1[knz->v], cn1[2 * nk + knz->v]};
                                    const double d1i[2] = {cn1[nk + knz->v], cn1[3 * nk + knz->v]};
                                    const double c2r[2] = {cm2[knz->x], cm2[2 * nk + knz->x]};
                                    const double c2i[2] = {cm2[nk + knz->x], cm2[3 * nk + knz->x]};
                                    const double d2r[2] = {cn2[knz->y], cn2[2 * nk + knz->y]};
                                    const double d2i[2] = {cn2[nk + knz->y], cn2[3 * nk + knz->y]};
                                    double s1r[3], s1i[3], s2r[3], s2i[3];
                                    const double p1_01r = c1r[0]*d1r[1]+c1i[0]*d1i[1], p1_01i = c1r[0]*d1i[1]-c1i[0]*d1r[1];
                                    const double p1_10r = c1r[1]*d1r[0]+c1i[1]*d1i[0], p1_10i = c1r[1]*d1i[0]-c1i[1]*d1r[0];
                                    const double p1_00r = c1r[0]*d1r[0]+c1i[0]*d1i[0], p1_00i = c1r[0]*d1i[0]-c1i[0]*d1r[0];
                                    const double p1_11r = c1r[1]*d1r[1]+c1i[1]*d1i[1], p1_11i = c1r[1]*d1i[1]-c1i[1]*d1r[1];
                                    s1r[0] = p1_01r + p1_10r; s1i[0] = p1_01i + p1_10i;
                                    s1r[1] = p1_01i - p1_10i; s1i[1] = -p1_01r + p1_10r;
                                    s1r[2] = p1_00r - p1_11r; s1i[2] = p1_00i - p1_11i;

                                    const double p2_01r = c2r[0]*d2r[1]+c2i[0]*d2i[1], p2_01i = c2r[0]*d2i[1]-c2i[0]*d2r[1];
                                    const double p2_10r = c2r[1]*d2r[0]+c2i[1]*d2i[0], p2_10i = c2r[1]*d2i[0]-c2i[1]*d2r[0];
                                    const double p2_00r = c2r[0]*d2r[0]+c2i[0]*d2i[0], p2_00i = c2r[0]*d2i[0]-c2i[0]*d2r[0];
                                    const double p2_11r = c2r[1]*d2r[1]+c2i[1]*d2i[1], p2_11i = c2r[1]*d2i[1]-c2i[1]*d2r[1];
                                    s2r[0] = p2_01r + p2_10r; s2i[0] = p2_01i + p2_10i;
                                    s2r[1] = p2_01i - p2_10i; s2i[1] = -p2_01r + p2_10r;
                                    s2r[2] = p2_00r - p2_11r; s2i[2] = p2_00i - p2_11i;

                                    for (int a = 0; a < 3; ++a) {
                                        const double gpr = s1r[a]*s2r[a] - s1i[a]*s2i[a];
                                        const double gpi = s1r[a]*s2i[a] + s1i[a]*s2r[a];
                                        wk2_g += knz->lr * gpr - knz->li * gpi;
                                        if (need_b_pp) {
                                            for (int b = 0; b < 3; ++b) {
                                                const double bpr = s1r[a]*s2r[b] - s1i[a]*s2i[b];
                                                const double bpi = s1r[a]*s2i[b] + s1i[a]*s2r[b];
                                                wk2_b += ik[a][b] * (knz->lr * bpr - knz->li * bpi);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        *acc_g += -0.5 * sym12 * ic * wk2_g;
                        if (need_b_pp) *acc_b += 0.25 * sym12 * wk2_b;
                    }
                }
            }
        }
    }
}

static void qtaim_4c_ref_eri_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    const qtaim_4c_ref_eri_ctx *ec = (const qtaim_4c_ref_eri_ctx *)arg;
    const int32_t t_ok = (tid >= 0 && tid < ec->n_threads) ? tid : 0;
    const size_t n_sp = ec->eng->n_sp_pairs;
    const size_t nh = (size_t)ec->htab->nh;
    const size_t l_sz = (size_t)(ec->htab->max_L + 3);
    double *F = (double *)malloc(l_sz * sizeof(double));
    double *seed = (double *)malloc(l_sz * sizeof(double));
    double *RC = (double *)malloc(nh * sizeof(double));
    double *RK = ec->eng->need_breit ? (double *)malloc(nh * sizeof(double)) : NULL;
    if (!F || !seed || !RC || (ec->eng->need_breit && !RK)) {
        free(F); free(seed); free(RC); free(RK);
        return;
    }
    double ac = 0.0, ag = 0.0, ab = 0.0;
    for (qtaim_int item = begin; item < end; ++item) {
        const size_t i0 = (size_t)item;
        qtaim_4c_ref_eri_accum_pair(ec, i0, F, seed, RC, RK, &ac, &ag, &ab);
        const size_t i1 = n_sp - 1u - i0;
        if (i1 != i0) qtaim_4c_ref_eri_accum_pair(ec, i1, F, seed, RC, RK, &ac, &ag, &ab);
    }
    ec->thr_xc_c[t_ok] += ac;
    ec->thr_xc_g[t_ok] += ag;
    ec->thr_xc_b[t_ok] += ab;
    free(F); free(seed); free(RC); free(RK);
}

static int32_t qtaim_4c_mol_ref_2e_becke_xc(
    const qtaim_ctx *ctx, const qtaim_wfx_4c_density *d,
    const qtaim_4c_iqa_engine *eng, double h_coul_exact, double pop_tol,
    double *xc_coul_out, double *xc_gaunt_out, double *xc_breit_out)
{
    static const double bragg_bohr[131] = {
        3.78, 0.66, 2.65, 2.74, 1.98, 1.61, 1.32, 1.23, 1.13, 0.94,
        2.83, 3.40, 2.83, 2.36, 2.08, 1.89, 1.89, 1.89, 3.40, 4.16,
        3.40, 3.02, 2.65, 2.55, 2.65, 2.65, 2.65, 2.55, 2.55, 2.55,
        2.55, 2.46, 2.36, 2.17, 2.17, 2.17, 3.59, 4.44, 3.78, 3.40,
        2.93, 2.74, 2.74, 2.55, 2.46, 2.55, 2.65, 3.02, 2.93, 2.93,
        2.74, 2.74, 2.74, 2.65, 2.65, 4.06, 4.91, 4.06, 3.69, 3.50,
        3.50, 3.50, 3.50, 3.50, 3.50, 3.40, 3.31, 3.31, 3.31, 3.31,
        3.31, 3.31, 3.31, 2.93, 2.74, 2.55, 2.55, 2.55, 2.55, 2.55,
        2.55, 2.83, 3.59, 3.02, 3.59, 3.02, 2.83, 3.78, 4.06, 4.06,
        3.69, 3.40, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31,
        3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31,
        3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31,
        3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31, 3.31
    };
    const int32_t na = d->n_atoms;
    double *rab = (double *)calloc((size_t)na * (size_t)na, sizeof(double));
    double *aab = (double *)calloc((size_t)na * (size_t)na, sizeof(double));
    double *dist = (double *)malloc((size_t)na * sizeof(double));
    double *P_w = (double *)malloc((size_t)na * sizeof(double));
    if (!rab || !aab || !dist || !P_w) {
        free(rab); free(aab); free(dist); free(P_w);
        return QTAIM_ERR_NOMEM;
    }
    for (int32_t i = 0; i < na; ++i) {
        int zi = (int)llround(d->atomic_Z[i]);
        double ri = bragg_bohr[(zi >= 0 && zi <= 130) ? zi : 0];
        for (int32_t j = 0; j < na; ++j) {
            if (i == j) continue;
            int zj = (int)llround(d->atomic_Z[j]);
            double rj = bragg_bohr[(zj >= 0 && zj <= 130) ? zj : 0];
            double dx = d->atom_xyz[3 * i + 0] - d->atom_xyz[3 * j + 0];
            double dy = d->atom_xyz[3 * i + 1] - d->atom_xyz[3 * j + 1];
            double dz = d->atom_xyz[3 * i + 2] - d->atom_xyz[3 * j + 2];
            rab[i * na + j] = sqrt(dx * dx + dy * dy + dz * dz);
            double chi = (ri > 0.0 && rj > 0.0) ? (ri / rj) : 1.0;
            double uij = (chi - 1.0) / (chi + 1.0);
            double a = uij / (uij * uij - 1.0);
            if (a > 0.5) a = 0.5;
            if (a < -0.5) a = -0.5;
            aab[i * na + j] = a;
        }
    }

    qtaim_4c_iqa_engine eng_ref = *eng;
    eng_ref.need_aom = 0;

    int32_t n_threads = qtaim_ctx_num_threads(ctx);
    if (n_threads < 1) n_threads = 1;
    qtaim_4c_atom_iqa *thread_acc = (qtaim_4c_atom_iqa *)calloc((size_t)n_threads, sizeof(qtaim_4c_atom_iqa));
    if (!thread_acc) {
        free(rab); free(aab); free(dist); free(P_w);
        return QTAIM_ERR_NOMEM;
    }

    static const int32_t grid_nrad[3] = {24, 32, 44};
    static const int32_t grid_ntheta[3] = {6, 7, 9};
    double prev_c = 0.0, prev_g = 0.0, prev_b = 0.0;
    double best_c = 0.0, best_g = 0.0, best_b = 0.0;

    for (int level = 0; level < 3; ++level) {
        const int32_t nrad = grid_nrad[level];
        const int32_t nt = grid_ntheta[level];
        const int32_t np = 2 * nt;
        const int32_t n_ang = nt * np;
        const size_t n_tot = (size_t)na * (size_t)nrad * (size_t)n_ang;

        double *x_rad = (double *)malloc((size_t)nrad * sizeof(double));
        double *w_rad = (double *)malloc((size_t)nrad * sizeof(double));
        double *x_th = (double *)malloc((size_t)nt * sizeof(double));
        double *w_th = (double *)malloc((size_t)nt * sizeof(double));
        double *xyz = (double *)malloc(n_tot * 3u * sizeof(double));
        double *wts = (double *)malloc(n_tot * sizeof(double));
        if (!x_rad || !w_rad || !x_th || !w_th || !xyz || !wts) {
            free(x_rad); free(w_rad); free(x_th); free(w_th); free(xyz); free(wts);
            free(thread_acc); free(rab); free(aab); free(dist); free(P_w);
            return QTAIM_ERR_NOMEM;
        }
        qtaim_gauss_legendre(nrad, x_rad, w_rad);
        qtaim_gauss_legendre(nt, x_th, w_th);

        size_t pos = 0;
        const double R_mk = 5.0;
        for (int32_t a = 0; a < na; ++a) {
            const double *Ac = &d->atom_xyz[3 * a];
            for (int32_t ir = 0; ir < nrad; ++ir) {
                const double xm = 0.5 * (1.0 + x_rad[ir]);
                const double wx = 0.5 * w_rad[ir];
                const double x3 = xm * xm * xm;
                if (x3 >= 1.0 - 1e-15) continue;
                const double r = -R_mk * log(1.0 - x3);
                const double dr_dx = (3.0 * R_mk * xm * xm) / (1.0 - x3);
                const double wr_shell = wx * dr_dx * r * r;
                for (int32_t it = 0; it < nt; ++it) {
                    const double ct = x_th[it];
                    const double st = sqrt(fmax(0.0, 1.0 - ct * ct));
                    const double wt_a = w_th[it] * (QTAIM_TWO_PI / (double)np);
                    for (int32_t ip = 0; ip < np; ++ip) {
                        const double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)np;
                        const double pt[3] = {
                            Ac[0] + r * st * cos(phi),
                            Ac[1] + r * st * sin(phi),
                            Ac[2] + r * ct
                        };
                        double wb = 1.0;
                        if (na > 1) {
                            for (int32_t b = 0; b < na; ++b) {
                                const double dx = pt[0] - d->atom_xyz[3 * b + 0];
                                const double dy = pt[1] - d->atom_xyz[3 * b + 1];
                                const double dz = pt[2] - d->atom_xyz[3 * b + 2];
                                dist[b] = sqrt(dx * dx + dy * dy + dz * dz);
                                P_w[b] = 1.0;
                            }
                            for (int32_t i = 0; i < na; ++i) {
                                for (int32_t j = i + 1; j < na; ++j) {
                                    const double mu = (dist[i] - dist[j]) / rab[i * na + j];
                                    const double nu = mu + aab[i * na + j] * (1.0 - mu * mu);
                                    double f1 = 1.5 * nu - 0.5 * nu * nu * nu;
                                    double f2 = 1.5 * f1 - 0.5 * f1 * f1 * f1;
                                    double f3 = 1.5 * f2 - 0.5 * f2 * f2 * f2;
                                    const double s = 0.5 * (1.0 - f3);
                                    P_w[i] *= s;
                                    P_w[j] *= 1.0 - s;
                                }
                            }
                            double sum_pw = 0.0;
                            for (int32_t b = 0; b < na; ++b) sum_pw += P_w[b];
                            wb = (sum_pw > 0.0) ? (P_w[a] / sum_pw) : 0.0;
                        }
                        if (wb > 1e-18) {
                            xyz[3u * pos + 0u] = pt[0];
                            xyz[3u * pos + 1u] = pt[1];
                            xyz[3u * pos + 2u] = pt[2];
                            wts[pos] = wr_shell * wt_a * wb;
                            ++pos;
                        }
                    }
                }
            }
        }

        memset(thread_acc, 0, (size_t)n_threads * sizeof(qtaim_4c_atom_iqa));
        qtaim_4c_iqa_worker_ctx wctx;
        memset(&wctx, 0, sizeof(wctx));
        wctx.eng = &eng_ref;
        wctx.target_basin = -1;
        wctx.target_atom = -1;
        wctx.n_pts = (qtaim_int)pos;
        wctx.xyz = xyz;
        wctx.wts = wts;
        wctx.pop_tol = pop_tol;
        wctx.n_threads = n_threads;
        wctx.thread_acc = thread_acc;
        if (pos > 0u) qtaim_parallel_for(ctx, (qtaim_int)pos, qtaim_4c_iqa_worker, &wctx);

        double gh = 0.0, gc = 0.0, gg = 0.0, gb = 0.0;
        for (int32_t t = 0; t < n_threads; ++t) {
            gh += thread_acc[t].V_ee_coulomb_hartree;
            gc += thread_acc[t].V_ee_coulomb_xc;
            gg += thread_acc[t].V_ee_gaunt_xc;
            gb += thread_acc[t].V_ee_breit_retard_xc;
        }
        free(x_rad); free(w_rad); free(x_th); free(w_th); free(xyz); free(wts);
        best_c = gc; best_g = gg; best_b = gb;

        if (level > 0) {
            const double dh = fabs(gh - h_coul_exact);
            const double dc = fabs(gc - prev_c);
            const double dg = fabs(gg - prev_g);
            const double db = fabs(gb - prev_b);
            const double target_h = fmax(1e-4, 2.0 * pop_tol * fmax(1.0, fabs(h_coul_exact)));
            const double target_c = fmax(1e-4, 2.0 * pop_tol * fmax(1.0, fabs(gc)));
            const double target_g = fmax(1e-5, 2.0 * pop_tol * fmax(1.0, fabs(gg)));
            const double target_b = fmax(1e-6, 2.0 * pop_tol * fmax(1.0, fabs(gb)));
            if (dh <= target_h && dc <= target_c &&
                (!eng->need_gaunt || dg <= target_g) &&
                (!eng->need_breit || db <= target_b)) {
                break;
            }
        }
        prev_c = gc; prev_g = gg; prev_b = gb;
    }

    *xc_coul_out = best_c;
    *xc_gaunt_out = best_g;
    *xc_breit_out = best_b;
    free(thread_acc); free(rab); free(aab); free(dist); free(P_w);
    return QTAIM_OK;
}

static int32_t qtaim_4c_mol_ref_2e(
    const qtaim_ctx *ctx, const qtaim_wfx_4c_density *d,
    const qtaim_4c_iqa_engine *eng, double pop_tol,
    int32_t *exact_analytical_out,
    double *ref_coul_out, double *ref_gaunt_out, double *ref_breit_retard_out)
{
    *exact_analytical_out = 1;
    *ref_coul_out = 0.0;
    *ref_gaunt_out = 0.0;
    *ref_breit_retard_out = 0.0;
    if (!d || !eng || d->n_active_spinors <= 0 || eng->n_act_prims <= 0 || eng->n_sp_pairs == 0u) {
        return QTAIM_OK;
    }

    int32_t max_L_top = 0;
    for (size_t i = 0; i < eng->n_sp_pairs; ++i) {
        if (eng->sp_pairs[i].L_pair > max_L_top) max_L_top = eng->sp_pairs[i].L_pair;
    }
    const int32_t L_herm_max = 2 * max_L_top + (eng->need_breit ? 2 : 0);
    qtaim_4c_ref_herm_tab htab;
    int32_t status = qtaim_4c_ref_herm_tab_init(L_herm_max, &htab);
    if (status != QTAIM_OK) return status;

    double h_c = 0.0, h_g = 0.0, h_b = 0.0;
    status = qtaim_4c_mol_ref_2e_hartree(ctx, eng, &htab, &h_c, &h_g, &h_b);
    if (status != QTAIM_OK) {
        qtaim_4c_ref_herm_tab_free(&htab);
        return status;
    }

    const size_t n_sp = eng->n_sp_pairs;
    double *q_sp_c = (double *)calloc(n_sp, sizeof(double));
    double *q_sp_ls = (double *)calloc(n_sp, sizeof(double));
    double *sh_cmax = (double *)calloc((size_t)eng->n_shells, sizeof(double));
    double *F_buf = (double *)malloc((size_t)(2 * max_L_top + 3) * sizeof(double));
    double *seed_buf = (double *)malloc((size_t)(2 * max_L_top + 3) * sizeof(double));
    double *RC_buf = (double *)malloc((size_t)htab.nh * sizeof(double));
    if (!q_sp_c || !q_sp_ls || !sh_cmax || !F_buf || !seed_buf || !RC_buf) {
        free(q_sp_c); free(q_sp_ls); free(sh_cmax); free(F_buf); free(seed_buf); free(RC_buf);
        qtaim_4c_ref_herm_tab_free(&htab);
        return QTAIM_ERR_NOMEM;
    }

    for (int32_t sh = 0; sh < eng->n_shells; ++sh) {
        double m = 0.0;
        for (int32_t ia = eng->sh_act_off[sh]; ia < eng->sh_act_off[sh + 1]; ++ia) {
            int32_t mu = eng->sh_act_prims[ia];
            int32_t ap = eng->prim_act_id[mu];
            for (int32_t s = 0; s < 2; ++s) {
                const double *cr = eng->c_act_re + ((size_t)ap * 2u + (size_t)s) * (size_t)d->n_active_spinors;
                const double *ci = eng->c_act_im + ((size_t)ap * 2u + (size_t)s) * (size_t)d->n_active_spinors;
                for (int32_t q = 0; q < d->n_active_spinors; ++q) {
                    double v = hypot(cr[q], ci[q]);
                    if (v > m) m = v;
                }
            }
        }
        sh_cmax[sh] = m;
    }
    double d_l1 = 0.0;
    for (size_t k = 0; k < d->n_nz; ++k) d_l1 += hypot(d->nz_re[k], d->nz_im[k]);
    double max_sh_c = 0.0;
    for (int32_t sh = 0; sh < eng->n_shells; ++sh) if (sh_cmax[sh] > max_sh_c) max_sh_c = sh_cmax[sh];
    const double p_bound = fmax(1e-12, 16.0 * max_sh_c * max_sh_c * d_l1 * max_sh_c * max_sh_c * d_l1);

    const double zero3[3] = {0.0, 0.0, 0.0};
    for (size_t i = 0; i < n_sp; ++i) {
        const qtaim_4c_sp_pair *sp = &eng->sp_pairs[i];
        const int32_t L2 = 2 * sp->L_pair;
        const double p = sp->p;
        const double sum_p = 2.0 * p;
        const double theta = 0.5 * p;
        const double gfac = pow(QTAIM_PI / sum_p, 1.5);
        const double prefC2 = gfac * (QTAIM_TWO_PI / theta);
        double m2t = 1.0;
        for (int32_t n = 0; n <= L2; ++n) {
            seed_buf[n] = prefC2 * m2t / (double)(2 * n + 1);
            m2t *= (-2.0 * theta);
        }
        qtaim_4c_hermite_R_arb(L2, zero3, seed_buf, &htab, RC_buf);

        const size_t sx = qtaim_4c_iqa_e1d_stride(sp->max_la[0], sp->max_lb[0]);
        const size_t sy = qtaim_4c_iqa_e1d_stride(sp->max_la[1], sp->max_lb[1]);
        const double *ex_t = eng->e_tab + sp->e_off;
        const double *ey_t = ex_t + sx;
        const double *ez_t = ey_t + sy;
        const int32_t ntx = sp->max_la[0] + sp->max_lb[0] + 1;
        const int32_t nty = sp->max_la[1] + sp->max_lb[1] + 1;
        const int32_t ntz = sp->max_la[2] + sp->max_lb[2] + 1;
        double mc = 0.0, mls = 0.0;
        for (uint32_t a = 0; a < sp->n_prim_pairs; ++a) {
            const qtaim_4c_prim_pair *pp = &eng->prim_pairs[sp->prim_pair_off + (size_t)a];
            const int32_t tx = (int32_t)pp->lxa + (int32_t)pp->lxb;
            const int32_t ux = (int32_t)pp->lya + (int32_t)pp->lyb;
            const int32_t vx = (int32_t)pp->lza + (int32_t)pp->lzb;
            double self_eri = 0.0;
            for (int32_t t1 = 0; t1 <= tx; ++t1) {
                double ex1 = qtaim_4c_iqa_e1d(ex_t, sp->max_lb[0], ntx, pp->lxa, pp->lxb, t1);
                if (ex1 == 0.0) continue;
                for (int32_t u1 = 0; u1 <= ux; ++u1) {
                    double exy1 = ex1 * qtaim_4c_iqa_e1d(ey_t, sp->max_lb[1], nty, pp->lya, pp->lyb, u1);
                    if (exy1 == 0.0) continue;
                    for (int32_t v1 = 0; v1 <= vx; ++v1) {
                        double w1 = exy1 * qtaim_4c_iqa_e1d(ez_t, sp->max_lb[2], ntz, pp->lza, pp->lzb, v1);
                        if (w1 == 0.0) continue;
                        for (int32_t t2 = 0; t2 <= tx; ++t2) {
                            double ex2 = qtaim_4c_iqa_e1d(ex_t, sp->max_lb[0], ntx, pp->lxa, pp->lxb, t2);
                            if (ex2 == 0.0) continue;
                            for (int32_t u2 = 0; u2 <= ux; ++u2) {
                                double exy2 = ex2 * qtaim_4c_iqa_e1d(ey_t, sp->max_lb[1], nty, pp->lya, pp->lyb, u2);
                                if (exy2 == 0.0) continue;
                                for (int32_t v2 = 0; v2 <= vx; ++v2) {
                                    double w2 = exy2 * qtaim_4c_iqa_e1d(ez_t, sp->max_lb[2], ntz, pp->lza, pp->lzb, v2);
                                    if (w2 != 0.0) {
                                        const double sgn = ((t2 + u2 + v2) & 1) ? -1.0 : 1.0;
                                        self_eri += w1 * sgn * w2 * RC_buf[qtaim_tuv_idx(t1 + t2, u1 + u2, v1 + v2)];
                                    }
                                }
                            }
                        }
                    }
                }
            }
            const double q = sqrt(fabs(self_eri));
            if (pp->is_ls) { if (q > mls) mls = q; }
            else { if (q > mc) mc = q; }
        }
        q_sp_c[i] = mc;
        q_sp_ls[i] = mls;
    }
    free(sh_cmax); free(F_buf); free(seed_buf); free(RC_buf);

    const double screen_tol = 1e-13;
    size_t est_quartets = 0;
    const size_t q_budget = 25000000u;
    for (size_t i = 0; i < n_sp && est_quartets <= q_budget; ++i) {
        const qtaim_4c_sp_pair *sp1 = &eng->sp_pairs[i];
        const size_t nc1 = (size_t)sp1->n_pp_ll + (size_t)sp1->n_pp_ss;
        const size_t nl1 = (size_t)sp1->n_pp_ls;
        for (size_t j = i; j < n_sp; ++j) {
            const qtaim_4c_sp_pair *sp2 = &eng->sp_pairs[j];
            if (eng->need_coul && nc1 > 0u && (sp2->n_pp_ll + sp2->n_pp_ss) > 0u &&
                (q_sp_c[i] * q_sp_c[j] * p_bound >= screen_tol)) {
                est_quartets += nc1 * ((size_t)sp2->n_pp_ll + (size_t)sp2->n_pp_ss);
            }
            if (eng->need_gaunt && nl1 > 0u && sp2->n_pp_ls > 0u &&
                (q_sp_ls[i] * q_sp_ls[j] * p_bound >= screen_tol)) {
                est_quartets += nl1 * (size_t)sp2->n_pp_ls;
            }
            if (est_quartets > q_budget) break;
        }
    }

    double xc_c = 0.0, xc_g = 0.0, xc_b = 0.0;
    if (est_quartets <= q_budget && eng->n_act_prims <= 512) {
        *exact_analytical_out = 1;
        const int32_t n_ap = eng->n_act_prims;
        const int32_t n_act = d->n_active_spinors;
        const int32_t p_dim = 2 * n_ap;
        const size_t p_span = (size_t)p_dim * (size_t)p_dim;
        double *P_re = (double *)calloc(p_span, sizeof(double));
        double *P_im = (double *)calloc(p_span, sizeof(double));
        double *F_re = (double *)calloc((size_t)p_dim * (size_t)n_act, sizeof(double));
        double *F_im = (double *)calloc((size_t)p_dim * (size_t)n_act, sizeof(double));

        size_t total_pp = eng->n_prim_pairs;
        size_t *pp_term_off = (size_t *)calloc(total_pp + 1u, sizeof(size_t));
        if (!P_re || !P_im || !F_re || !F_im || !pp_term_off) {
            free(P_re); free(P_im); free(F_re); free(F_im); free(pp_term_off);
            free(q_sp_c); free(q_sp_ls); qtaim_4c_ref_herm_tab_free(&htab);
            return QTAIM_ERR_NOMEM;
        }
        for (int32_t r = 0; r < p_dim; ++r) {
            const double *cr = eng->c_act_re + (size_t)r * (size_t)n_act;
            const double *ci = eng->c_act_im + (size_t)r * (size_t)n_act;
            double *fr = F_re + (size_t)r * (size_t)n_act;
            double *fi = F_im + (size_t)r * (size_t)n_act;
            for (size_t k = 0; k < d->n_nz; ++k) {
                int32_t p = d->nz_ai_p[k], q = d->nz_ai_q[k];
                double cp_r = cr[p], cp_i = ci[p];
                if (cp_r == 0.0 && cp_i == 0.0) continue;
                double dr = d->nz_re[k], di = d->nz_im[k];
                fr[q] += cp_r * dr + cp_i * di;
                fi[q] += cp_r * di - cp_i * dr;
            }
        }
        for (int32_t r = 0; r < p_dim; ++r) {
            const double *fr = F_re + (size_t)r * (size_t)n_act;
            const double *fi = F_im + (size_t)r * (size_t)n_act;
            double *pr_row = P_re + (size_t)r * (size_t)p_dim;
            double *pi_row = P_im + (size_t)r * (size_t)p_dim;
            for (int32_t c = 0; c < p_dim; ++c) {
                const double *cr = eng->c_act_re + (size_t)c * (size_t)n_act;
                const double *ci = eng->c_act_im + (size_t)c * (size_t)n_act;
                double sr = 0.0, si = 0.0;
                for (int32_t q = 0; q < n_act; ++q) {
                    sr += fr[q] * cr[q] - fi[q] * ci[q];
                    si += fr[q] * ci[q] + fi[q] * cr[q];
                }
                pr_row[c] = sr;
                pi_row[c] = si;
            }
        }
        free(F_re); free(F_im);

        for (size_t sp_i = 0; sp_i < n_sp; ++sp_i) {
            const qtaim_4c_sp_pair *sp = &eng->sp_pairs[sp_i];
            const size_t sx = qtaim_4c_iqa_e1d_stride(sp->max_la[0], sp->max_lb[0]);
            const size_t sy = qtaim_4c_iqa_e1d_stride(sp->max_la[1], sp->max_lb[1]);
            const double *ex_t = eng->e_tab + sp->e_off, *ey_t = ex_t + sx, *ez_t = ey_t + sy;
            const int32_t ntx = sp->max_la[0] + sp->max_lb[0] + 1;
            const int32_t nty = sp->max_la[1] + sp->max_lb[1] + 1;
            const int32_t ntz = sp->max_la[2] + sp->max_lb[2] + 1;
            for (uint32_t a = 0; a < sp->n_prim_pairs; ++a) {
                const size_t idx = sp->prim_pair_off + (size_t)a;
                const qtaim_4c_prim_pair *pp = &eng->prim_pairs[idx];
                size_t cnt = 0;
                for (int32_t t = 0; t <= (int32_t)pp->lxa + (int32_t)pp->lxb; ++t) {
                    double ex = qtaim_4c_iqa_e1d(ex_t, sp->max_lb[0], ntx, pp->lxa, pp->lxb, t);
                    if (ex == 0.0) continue;
                    for (int32_t u = 0; u <= (int32_t)pp->lya + (int32_t)pp->lyb; ++u) {
                        double exy = ex * qtaim_4c_iqa_e1d(ey_t, sp->max_lb[1], nty, pp->lya, pp->lyb, u);
                        if (exy == 0.0) continue;
                        for (int32_t v = 0; v <= (int32_t)pp->lza + (int32_t)pp->lzb; ++v) {
                            if (exy * qtaim_4c_iqa_e1d(ez_t, sp->max_lb[2], ntz, pp->lza, pp->lzb, v) != 0.0) ++cnt;
                        }
                    }
                }
                pp_term_off[idx + 1u] = cnt;
            }
        }
        for (size_t idx = 0; idx < total_pp; ++idx) pp_term_off[idx + 1u] += pp_term_off[idx];
        const size_t total_terms = pp_term_off[total_pp];
        qtaim_4c_pp_nz_term *pp_terms = (qtaim_4c_pp_nz_term *)malloc((total_terms > 0u ? total_terms : 1u) * sizeof(*pp_terms));
        int32_t n_threads = qtaim_ctx_num_threads(ctx);
        if (n_threads < 1) n_threads = 1;
        double *thr_xc_c = (double *)calloc((size_t)n_threads, sizeof(double));
        double *thr_xc_g = (double *)calloc((size_t)n_threads, sizeof(double));
        double *thr_xc_b = (double *)calloc((size_t)n_threads, sizeof(double));
        if (!pp_terms || !thr_xc_c || !thr_xc_g || !thr_xc_b) {
            free(pp_terms); free(thr_xc_c); free(thr_xc_g); free(thr_xc_b);
            free(pp_term_off); free(P_re); free(P_im);
            free(q_sp_c); free(q_sp_ls); qtaim_4c_ref_herm_tab_free(&htab);
            return QTAIM_ERR_NOMEM;
        }
        for (size_t sp_i = 0; sp_i < n_sp; ++sp_i) {
            const qtaim_4c_sp_pair *sp = &eng->sp_pairs[sp_i];
            const size_t sx = qtaim_4c_iqa_e1d_stride(sp->max_la[0], sp->max_lb[0]);
            const size_t sy = qtaim_4c_iqa_e1d_stride(sp->max_la[1], sp->max_lb[1]);
            const double *ex_t = eng->e_tab + sp->e_off, *ey_t = ex_t + sx, *ez_t = ey_t + sy;
            const int32_t ntx = sp->max_la[0] + sp->max_lb[0] + 1;
            const int32_t nty = sp->max_la[1] + sp->max_lb[1] + 1;
            const int32_t ntz = sp->max_la[2] + sp->max_lb[2] + 1;
            for (uint32_t a = 0; a < sp->n_prim_pairs; ++a) {
                const size_t idx = sp->prim_pair_off + (size_t)a;
                const qtaim_4c_prim_pair *pp = &eng->prim_pairs[idx];
                size_t p_out = pp_term_off[idx];
                for (int32_t t = 0; t <= (int32_t)pp->lxa + (int32_t)pp->lxb; ++t) {
                    double ex = qtaim_4c_iqa_e1d(ex_t, sp->max_lb[0], ntx, pp->lxa, pp->lxb, t);
                    if (ex == 0.0) continue;
                    for (int32_t u = 0; u <= (int32_t)pp->lya + (int32_t)pp->lyb; ++u) {
                        double exy = ex * qtaim_4c_iqa_e1d(ey_t, sp->max_lb[1], nty, pp->lya, pp->lyb, u);
                        if (exy == 0.0) continue;
                        for (int32_t v = 0; v <= (int32_t)pp->lza + (int32_t)pp->lzb; ++v) {
                            double w = exy * qtaim_4c_iqa_e1d(ez_t, sp->max_lb[2], ntz, pp->lza, pp->lzb, v);
                            if (w != 0.0) {
                                const double sgn = ((t + u + v) & 1) ? -1.0 : 1.0;
                                pp_terms[p_out++] = (qtaim_4c_pp_nz_term){(uint8_t)t, (uint8_t)u, (uint8_t)v, w, sgn * w};
                            }
                        }
                    }
                }
            }
        }
        qtaim_4c_ref_eri_ctx ectx = {
            eng, &htab, P_re, P_im, p_dim, q_sp_c, q_sp_ls,
            p_bound, screen_tol, pp_term_off, pp_terms,
            n_threads, thr_xc_c, thr_xc_g, thr_xc_b
        };
        const size_t n_pairs = (n_sp + 1u) / 2u;
        qtaim_parallel_for(ctx, (qtaim_int)n_pairs, qtaim_4c_ref_eri_worker, &ectx);
        for (int32_t t = 0; t < n_threads; ++t) {
            xc_c += thr_xc_c[t]; xc_g += thr_xc_g[t]; xc_b += thr_xc_b[t];
        }
        free(pp_terms); free(pp_term_off); free(thr_xc_c); free(thr_xc_g); free(thr_xc_b);
        free(P_re); free(P_im);
    } else {
        *exact_analytical_out = 0;
        status = qtaim_4c_mol_ref_2e_becke_xc(ctx, d, eng, h_c, pop_tol, &xc_c, &xc_g, &xc_b);
    }

    free(q_sp_c); free(q_sp_ls);
    qtaim_4c_ref_herm_tab_free(&htab);
    if (status != QTAIM_OK) return status;

    *ref_coul_out = eng->need_coul ? (h_c + xc_c) : 0.0;
    *ref_gaunt_out = eng->need_gaunt ? (h_g + xc_g) : 0.0;
    *ref_breit_retard_out = eng->need_breit ? (h_b + xc_b) : 0.0;
    return QTAIM_OK;
}

typedef struct qtaim_4c_kd_cell {
    int32_t basin;
    int32_t ax;
    size_t  beg;
    size_t  end;
    double  Q;
    double  cx, cy, cz;
    double  score;
    double  cut;
} qtaim_4c_kd_cell;

static void qtaim_4c_kd_eval_cell(
    const double * restrict xyz, const double * restrict wts, const double * restrict rho,
    const size_t * restrict perm, int32_t basin, size_t beg, size_t end,
    qtaim_4c_kd_cell *out)
{
    out->basin = basin;
    out->ax = 0;
    out->beg = beg;
    out->end = end;
    out->Q = 0.0;
    out->cx = 0.0; out->cy = 0.0; out->cz = 0.0;
    out->score = 0.0;
    out->cut = 0.0;
    if (end <= beg) return;

    double Q = 0.0, sx = 0.0, sy = 0.0, sz = 0.0;
    for (size_t k = beg; k < end; ++k) {
        size_t idx = perm[k];
        double q = wts[idx] * rho[idx];
        const double *p = xyz + 3u * idx;
        Q += q;
        sx += q * p[0];
        sy += q * p[1];
        sz += q * p[2];
    }
    if (!(Q > 0.0)) return;

    const double cx = sx / Q, cy = sy / Q, cz = sz / Q;
    out->Q = Q;
    out->cx = cx; out->cy = cy; out->cz = cz;
    if (end - beg <= 1u) return;

    double vx = 0.0, vy = 0.0, vz = 0.0;
    for (size_t k = beg; k < end; ++k) {
        size_t idx = perm[k];
        double scale = (wts[idx] * rho[idx]) * (rho[idx] + 0.05);
        const double *p = xyz + 3u * idx;
        double dx = p[0] - cx, dy = p[1] - cy, dz = p[2] - cz;
        vx += scale * dx * dx;
        vy += scale * dy * dy;
        vz += scale * dz * dz;
    }
    out->score = vx + vy + vz;
    int32_t ax = 0;
    double vmax = vx;
    if (vy > vmax) { vmax = vy; ax = 1; }
    if (vz > vmax) { ax = 2; }
    out->ax = ax;
    out->cut = (ax == 0) ? cx : ((ax == 1) ? cy : cz);
}

static void qtaim_4c_kd_heap_push(qtaim_4c_kd_cell *heap, size_t *heap_n, const qtaim_4c_kd_cell *c)
{
    size_t i = (*heap_n)++;
    while (i > 0u) {
        size_t p = (i - 1u) >> 1;
        if (heap[p].score >= c->score) break;
        heap[i] = heap[p];
        i = p;
    }
    heap[i] = *c;
}

static qtaim_4c_kd_cell qtaim_4c_kd_heap_pop(qtaim_4c_kd_cell *heap, size_t *heap_n)
{
    qtaim_4c_kd_cell top = heap[0];
    size_t n = --(*heap_n);
    if (n > 0u) {
        qtaim_4c_kd_cell last = heap[n];
        size_t i = 0u;
        for (;;) {
            size_t l = 2u * i + 1u;
            if (l >= n) break;
            size_t r = l + 1u;
            size_t best = (r < n && heap[r].score > heap[l].score) ? r : l;
            if (last.score >= heap[best].score) break;
            heap[i] = heap[best];
            i = best;
        }
        heap[i] = last;
    }
    return top;
}

/* Compress positive-weight 1e basin grids into adaptive variance-bounded 3D centroid cells for 2e */
static int32_t qtaim_4c_iqa_compress_mol(
    int32_t n_basins,
    const size_t *b_counts,
    const double * const *b_xyz,
    const double * const *b_wts,
    const double * const *b_rho,
    double outer_pop_tol,
    size_t **c_counts_out,
    double ***c_xyz_out,
    double ***c_q_out)
{
    size_t total_pts = 0u;
    for (int32_t b = 0; b < n_basins; ++b) total_pts += b_counts[b];

    double rel = 1e-3 / ((outer_pop_tol > 0.0) ? outer_pop_tol : 5e-5);
    if (rel < 0.5) rel = 0.5;
    if (rel > 4.0) rel = 4.0;
    size_t max_cells = (size_t)(49152.0 * rel);
    if (max_cells > total_pts / 4u) max_cells = total_pts / 4u;
    if (max_cells < (size_t)n_basins * 64u) max_cells = (size_t)n_basins * 64u;

    size_t **perms = (size_t **)calloc((size_t)n_basins, sizeof(size_t *));
    size_t *m_pos = (size_t *)calloc((size_t)n_basins, sizeof(size_t));
    size_t *neg_counts = (size_t *)calloc((size_t)n_basins, sizeof(size_t));
    size_t *c_counts = (size_t *)calloc((size_t)n_basins, sizeof(size_t));
    double **c_xyz = (double **)calloc((size_t)n_basins, sizeof(double *));
    double **c_q = (double **)calloc((size_t)n_basins, sizeof(double *));
    size_t cell_cap = max_cells + (size_t)n_basins + 16u;
    qtaim_4c_kd_cell *heap = (qtaim_4c_kd_cell *)malloc(cell_cap * sizeof(qtaim_4c_kd_cell));
    qtaim_4c_kd_cell *leaves = (qtaim_4c_kd_cell *)malloc(cell_cap * sizeof(qtaim_4c_kd_cell));
    if (!perms || !m_pos || !neg_counts || !c_counts || !c_xyz || !c_q || !heap || !leaves) {
        free(perms); free(m_pos); free(neg_counts);
        free(c_counts); free(c_xyz); free(c_q);
        free(heap); free(leaves);
        return QTAIM_ERR_NOMEM;
    }

    int mem_ok = 1;
    double total_G = 0.0;
    for (int32_t b = 0; b < n_basins; ++b) {
        size_t pos_cnt = 0u, neg_cnt = 0u;
        for (size_t i = 0; i < b_counts[b]; ++i) {
            double w = b_wts[b][i], r = b_rho[b][i];
            if (w > 0.0 && r > 0.0) {
                ++pos_cnt;
                total_G += (w * r) * (r + 0.05);
            } else if (w < 0.0 && r > 0.0) {
                ++neg_cnt;
            }
        }
        m_pos[b] = pos_cnt;
        neg_counts[b] = neg_cnt;
        if (pos_cnt > 0u) {
            perms[b] = (size_t *)malloc(pos_cnt * sizeof(size_t));
            if (!perms[b]) { mem_ok = 0; break; }
            size_t k = 0u;
            for (size_t i = 0; i < b_counts[b]; ++i) {
                if (b_wts[b][i] > 0.0 && b_rho[b][i] > 0.0) perms[b][k++] = i;
            }
        }
    }
    if (!mem_ok) {
        for (int32_t b = 0; b < n_basins; ++b) free(perms[b]);
        free(perms); free(m_pos); free(neg_counts);
        free(c_counts); free(c_xyz); free(c_q);
        free(heap); free(leaves);
        return QTAIM_ERR_NOMEM;
    }

    size_t heap_n = 0u, leaf_n = 0u;
    double total_score = 0.0;
    for (int32_t b = 0; b < n_basins; ++b) {
        if (m_pos[b] == 0u) continue;
        qtaim_4c_kd_cell c;
        qtaim_4c_kd_eval_cell(b_xyz[b], b_wts[b], b_rho[b], perms[b], b, 0u, m_pos[b], &c);
        total_score += c.score;
        if (c.end - c.beg > 1u && c.score > 0.0) qtaim_4c_kd_heap_push(heap, &heap_n, &c);
        else if (c.Q > 0.0) leaves[leaf_n++] = c;
    }

    const double score_stop = 1e-6 * ((outer_pop_tol > 0.0) ? outer_pop_tol : 5e-5) * total_G;
    while (heap_n > 0u && (heap_n + leaf_n) < max_cells && total_score > score_stop) {
        qtaim_4c_kd_cell c = qtaim_4c_kd_heap_pop(heap, &heap_n);
        total_score -= c.score;
        size_t *perm = perms[c.basin];
        const double *xyz = b_xyz[c.basin];
        const int32_t ax = c.ax;
        const double cut = c.cut;
        size_t lo = c.beg, hi = c.end;
        while (lo < hi) {
            size_t pi = perm[lo];
            if (xyz[3u * pi + (size_t)ax] <= cut) {
                ++lo;
            } else {
                --hi;
                perm[lo] = perm[hi];
                perm[hi] = pi;
            }
        }
        if (lo == c.beg || lo == c.end) lo = c.beg + (c.end - c.beg) / 2u;

        qtaim_4c_kd_cell lc, rc;
        qtaim_4c_kd_eval_cell(xyz, b_wts[c.basin], b_rho[c.basin], perm, c.basin, c.beg, lo, &lc);
        qtaim_4c_kd_eval_cell(xyz, b_wts[c.basin], b_rho[c.basin], perm, c.basin, lo, c.end, &rc);
        total_score += lc.score + rc.score;
        if (lc.end - lc.beg > 1u && lc.score > 0.0) qtaim_4c_kd_heap_push(heap, &heap_n, &lc);
        else if (lc.Q > 0.0) leaves[leaf_n++] = lc;
        if (rc.end - rc.beg > 1u && rc.score > 0.0) qtaim_4c_kd_heap_push(heap, &heap_n, &rc);
        else if (rc.Q > 0.0) leaves[leaf_n++] = rc;
    }

    for (size_t i = 0; i < heap_n; ++i) {
        if (heap[i].Q > 0.0) leaves[leaf_n++] = heap[i];
    }
    for (int32_t b = 0; b < n_basins; ++b) {
        c_counts[b] = neg_counts[b];
        free(perms[b]);
    }
    free(perms); free(m_pos); free(heap);
    for (size_t i = 0; i < leaf_n; ++i) ++c_counts[leaves[i].basin];

    for (int32_t b = 0; b < n_basins; ++b) {
        if (c_counts[b] == 0u) continue;
        c_xyz[b] = (double *)malloc(3u * c_counts[b] * sizeof(double));
        c_q[b] = (double *)malloc(c_counts[b] * sizeof(double));
        if (!c_xyz[b] || !c_q[b]) { mem_ok = 0; break; }
    }
    if (!mem_ok) {
        for (int32_t b = 0; b < n_basins; ++b) { free(c_xyz[b]); free(c_q[b]); }
        free(c_counts); free(c_xyz); free(c_q);
        free(neg_counts); free(leaves);
        return QTAIM_ERR_NOMEM;
    }

    size_t *write_pos = (size_t *)calloc((size_t)n_basins, sizeof(size_t));
    if (!write_pos) {
        for (int32_t b = 0; b < n_basins; ++b) { free(c_xyz[b]); free(c_q[b]); }
        free(c_counts); free(c_xyz); free(c_q);
        free(neg_counts); free(leaves);
        return QTAIM_ERR_NOMEM;
    }
    for (size_t i = 0; i < leaf_n; ++i) {
        int32_t b = leaves[i].basin;
        size_t pos = write_pos[b]++;
        c_xyz[b][3u * pos + 0u] = leaves[i].cx;
        c_xyz[b][3u * pos + 1u] = leaves[i].cy;
        c_xyz[b][3u * pos + 2u] = leaves[i].cz;
        c_q[b][pos] = leaves[i].Q;
    }
    for (int32_t b = 0; b < n_basins; ++b) {
        if (neg_counts[b] == 0u) continue;
        for (size_t i = 0; i < b_counts[b]; ++i) {
            double w = b_wts[b][i], r = b_rho[b][i];
            if (w < 0.0 && r > 0.0) {
                size_t pos = write_pos[b]++;
                c_xyz[b][3u * pos + 0u] = b_xyz[b][3u * i + 0u];
                c_xyz[b][3u * pos + 1u] = b_xyz[b][3u * i + 1u];
                c_xyz[b][3u * pos + 2u] = b_xyz[b][3u * i + 2u];
                c_q[b][pos] = w * r;
            }
        }
    }
    free(write_pos); free(neg_counts); free(leaves);
    *c_counts_out = c_counts;
    *c_xyz_out = c_xyz;
    *c_q_out = c_q;
    return QTAIM_OK;
}

int32_t qtaim_wfx_4c_iqa(
    qtaim_ctx *ctx,
    const qtaim_wfx_4c_density *density,
    const qtaim_4c_iqa_options *options,
    int32_t max_atoms,
    qtaim_4c_atom_iqa *atoms_out,
    double *delta_ab_out,
    qtaim_4c_iqa_report *report_out)
{
    if (!density || max_atoms < 1 || !atoms_out) return QTAIM_ERR_ARG;
    if (density->pair_unavailable || density->xc_tier == QTAIM_XC_UNAVAILABLE) return QTAIM_ERR_UNSUPPORTED;
    if (max_atoms < density->n_atoms) return QTAIM_ERR_RANGE;

    uint32_t flags = (options && options->flags != 0u)
                         ? options->flags
                         : (QTAIM_4C_IQA_COULOMB | QTAIM_4C_IQA_GAUNT | QTAIM_4C_IQA_BREIT | QTAIM_4C_IQA_AOM);
    int32_t horizon_mode = options ? options->horizon_mode : 0;
    if (horizon_mode != 0 && horizon_mode != QTAIM_HORIZON_SHARP) return QTAIM_ERR_UNSUPPORTED;
    int32_t sym_mode = options ? options->sym_mode : QTAIM_SYM_C1;
    if (sym_mode != QTAIM_SYM_C1 && sym_mode != QTAIM_SYM_MAXIMAL) return QTAIM_ERR_ARG;

    qtaim_ctx *own_ctx = NULL;
    qtaim_ctx *use_ctx = ctx;
    if (!use_ctx) {
        own_ctx = qtaim_ctx_create(QTAIM_EXEC_OPENMP, 0);
        if (!own_ctx) return QTAIM_ERR_NOMEM;
        use_ctx = own_ctx;
    }

    int32_t saved_has_guide = use_ctx->has_guide;
    qtaim_density_source saved_guide = use_ctx->guide;
    qtaim_kinetic_eval_fn saved_kin = use_ctx->kinetic_eval;
    void *saved_kin_user = use_ctx->kinetic_user;
    qtaim_int saved_kin_scratch = use_ctx->kinetic_n_scratch;

    qtaim_cp_search_options local_cp_opt;
    const qtaim_cp_search_options *cp_opt_use = (options && options->cp_options) ? options->cp_options : NULL;
    double z_tot = 0.0, max_z = 0.0;
    int32_t has_finite_nuc = 0;
    if (density->atomic_Z) {
        for (int32_t a = 0; a < density->n_atoms; ++a) {
            z_tot += density->atomic_Z[a];
            if (density->atomic_Z[a] > max_z) max_z = density->atomic_Z[a];
        }
    }
    if (density->nuclear_zeta) {
        for (int32_t a = 0; a < density->n_atoms; ++a) {
            if (density->nuclear_zeta[a] > 0.0) { has_finite_nuc = 1; break; }
        }
    }
    if (!cp_opt_use) {
        memset(&local_cp_opt, 0, sizeof(local_cp_opt));
        const double z_avg = z_tot / (double)(density->n_atoms > 0 ? density->n_atoms : 1);
        local_cp_opt.rho_floor = fmax(1e-9, fmin(1e-6, 1e-8 * fmax(1.0, z_avg)));
        cp_opt_use = &local_cp_opt;
    }

    qtaim_basin_flow_options local_flow_opt;
    const qtaim_basin_flow_options *flow_opt_use = (options && options->flow_options) ? options->flow_options : NULL;
    if ((has_finite_nuc || max_z > 54.0) && (!flow_opt_use || flow_opt_use->max_radial_panels <= 0)) {
        if (flow_opt_use) local_flow_opt = *flow_opt_use;
        else memset(&local_flow_opt, 0, sizeof(local_flow_opt));
        local_flow_opt.max_radial_panels = 2048;
        flow_opt_use = &local_flow_opt;
    }

    qtaim_density_source src, gsrc;
    qtaim_multipole_approx_density *auto_mad = NULL;
    qtaim_kinetic_eval_fn keval = NULL;
    qtaim_int kscratch = 0;
    int32_t status = qtaim_wfx_4c_density_as_source(density, &src);
    if (status == QTAIM_OK) status = qtaim_wfx_4c_density_as_kinetic_source(density, &keval, &kscratch);
    if (status != QTAIM_OK) goto cleanup_ctx;
    use_ctx->kinetic_eval = keval;
    use_ctx->kinetic_user = (void *)density;
    use_ctx->kinetic_n_scratch = kscratch;
    if (options && options->guide) {
        status = qtaim_wfx_4c_density_as_source(options->guide, &gsrc);
        if (status != QTAIM_OK) goto cleanup_ctx;
        use_ctx->guide = gsrc;
        use_ctx->has_guide = 1;
    } else if (!saved_has_guide && density->n_atoms > 1 && density->n_prims >= 64) {
        int32_t max_ao_l = 0;
        for (int32_t p_i = 0; p_i < density->n_prims; ++p_i) {
            const int32_t *e = density->terms[p_i].exp_xyz;
            int32_t l = e[0] + e[1] + e[2];
            if (l > max_ao_l) max_ao_l = l;
        }
        int32_t mad_lmax = (max_ao_l <= 2) ? 2 : 3;
        qtaim_multipole_approx_density_options mad_opt = {
            mad_lmax, 0,
            cp_opt_use->rho_floor,
            cp_opt_use->box_margin,
            0.0
        };
        int32_t mad_rc = QTAIM_OK;
        auto_mad = qtaim_multipole_approx_density_build_source(use_ctx, &src, &mad_opt, &mad_rc);
        if (auto_mad && mad_rc == QTAIM_OK && qtaim_multipole_approx_density_as_source(auto_mad, &gsrc) == QTAIM_OK) {
            use_ctx->guide = gsrc;
            use_ctx->has_guide = 1;
        }
    }

    const int32_t n_atoms = density->n_atoms;
    const int32_t max_basins = n_atoms + 64;
    qtaim_basin_flow_result *basins = (qtaim_basin_flow_result *)calloc((size_t)max_basins, sizeof(*basins));
    qtaim_density_basins_report bk_rep;
    memset(&bk_rep, 0, sizeof(bk_rep));
    if (!basins) { status = QTAIM_ERR_NOMEM; goto cleanup_ctx; }

    int32_t n_threads = qtaim_ctx_num_threads(use_ctx);
    if (n_threads < 1) n_threads = 1;
    qtaim_4c_iqa_collector col;
    memset(&col, 0, sizeof(col));
    col.n_threads = n_threads;
    col.n_basins = max_basins;
    col.buckets = (qtaim_4c_iqa_bucket *)calloc((size_t)n_threads, sizeof(qtaim_4c_iqa_bucket));
    if (!col.buckets) { free(basins); status = QTAIM_ERR_NOMEM; goto cleanup_ctx; }

    int32_t bk_status = qtaim_integrate_density_basins_flow_sampled(
        use_ctx, &src, cp_opt_use, flow_opt_use,
        max_basins, basins, &bk_rep, qtaim_4c_iqa_sample_sink, &col);
    if (bk_status != QTAIM_OK && bk_status != QTAIM_ERR_CONVERGE) {
        for (int32_t t = 0; t < n_threads; ++t) {
            free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin);
        }
        free(col.buckets);
        free(basins);
        status = bk_status;
        goto cleanup_ctx;
    }

    int32_t n_basins = bk_rep.n_basins;
    if (n_basins < 1 || n_basins > max_basins) {
        for (int32_t t = 0; t < n_threads; ++t) {
            free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin);
        }
        free(col.buckets);
        free(basins);
        status = QTAIM_ERR_CONVERGE;
        goto cleanup_ctx;
    }

    /* Group all sampled BK leaf points per basin deterministically */
    size_t *b_counts = (size_t *)calloc((size_t)n_basins, sizeof(size_t));
    double **b_xyz = (double **)calloc((size_t)n_basins, sizeof(double *));
    double **b_wts = (double **)calloc((size_t)n_basins, sizeof(double *));
    if (!b_counts || !b_xyz || !b_wts) {
        free(b_counts); free(b_xyz); free(b_wts);
        for (int32_t t = 0; t < n_threads; ++t) {
            free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin);
        }
        free(col.buckets); free(basins);
        status = QTAIM_ERR_NOMEM; goto cleanup_ctx;
    }
    qtaim_int total_pts = 0;
    for (int32_t t = 0; t < n_threads; ++t) {
        for (size_t i = 0; i < col.buckets[t].len; ++i) {
            int32_t b = col.buckets[t].basin[i];
            if (b >= 0 && b < n_basins) { ++b_counts[b]; ++total_pts; }
        }
    }
    for (int32_t b = 0; b < n_basins; ++b) {
        if (b_counts[b] > 0) {
            b_xyz[b] = (double *)malloc(b_counts[b] * 3u * sizeof(double));
            b_wts[b] = (double *)malloc(b_counts[b] * sizeof(double));
            if (!b_xyz[b] || !b_wts[b]) {
                for (int32_t j = 0; j < n_basins; ++j) { free(b_xyz[j]); free(b_wts[j]); }
                free(b_counts); free(b_xyz); free(b_wts);
                for (int32_t t = 0; t < n_threads; ++t) {
                    free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin);
                }
                free(col.buckets); free(basins);
                status = QTAIM_ERR_NOMEM; goto cleanup_ctx;
            }
        }
    }
    size_t *b_pos = (size_t *)calloc((size_t)n_basins, sizeof(size_t));
    if (!b_pos) {
        for (int32_t j = 0; j < n_basins; ++j) { free(b_xyz[j]); free(b_wts[j]); }
        free(b_counts); free(b_xyz); free(b_wts);
        for (int32_t t = 0; t < n_threads; ++t) {
            free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin);
        }
        free(col.buckets); free(basins);
        status = QTAIM_ERR_NOMEM; goto cleanup_ctx;
    }
    for (int32_t t = 0; t < n_threads; ++t) {
        for (size_t i = 0; i < col.buckets[t].len; ++i) {
            int32_t b = col.buckets[t].basin[i];
            if (b >= 0 && b < n_basins) {
                size_t p = b_pos[b]++;
                memcpy(&b_xyz[b][3u * p], &col.buckets[t].xyz[3u * i], 3u * sizeof(double));
                b_wts[b][p] = col.buckets[t].wts[i];
            }
        }
        free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin);
        col.buckets[t].xyz = NULL; col.buckets[t].wts = NULL; col.buckets[t].basin = NULL;
    }
    free(col.buckets); col.buckets = NULL;
    free(b_pos);

    qtaim_4c_iqa_engine eng;
    status = qtaim_4c_iqa_engine_build(density, flags, &eng);
    if (status != QTAIM_OK) {
        for (int32_t j = 0; j < n_basins; ++j) { free(b_xyz[j]); free(b_wts[j]); }
        free(b_counts); free(b_xyz); free(b_wts); free(basins);
        goto cleanup_ctx;
    }

    const int32_t n_act = density->n_active_spinors;
    const size_t aom_mat_len = (n_act > 0) ? ((size_t)n_act * (size_t)n_act) : 1u;
    qtaim_4c_atom_iqa *thread_acc = (qtaim_4c_atom_iqa *)calloc((size_t)n_threads, sizeof(qtaim_4c_atom_iqa));
    double *thread_aom_re = (eng.need_aom && n_act > 0)
                                ? (double *)calloc((size_t)n_threads * aom_mat_len, sizeof(double)) : NULL;
    double *thread_aom_im = (eng.need_aom && n_act > 0)
                                ? (double *)calloc((size_t)n_threads * aom_mat_len, sizeof(double)) : NULL;
    double *basin_aom_re = (eng.need_aom && n_act > 0)
                               ? (double *)calloc((size_t)n_basins * aom_mat_len, sizeof(double)) : NULL;
    double *basin_aom_im = (eng.need_aom && n_act > 0)
                               ? (double *)calloc((size_t)n_basins * aom_mat_len, sizeof(double)) : NULL;
    qtaim_4c_atom_iqa *basin_iqa = (qtaim_4c_atom_iqa *)calloc((size_t)n_basins, sizeof(qtaim_4c_atom_iqa));

    if (!thread_acc || !basin_iqa ||
        (eng.need_aom && n_act > 0 && (!thread_aom_re || !thread_aom_im || !basin_aom_re || !basin_aom_im))) {
        free(thread_acc); free(thread_aom_re); free(thread_aom_im);
        free(basin_aom_re); free(basin_aom_im); free(basin_iqa);
        qtaim_4c_iqa_engine_free(&eng);
        for (int32_t j = 0; j < n_basins; ++j) { free(b_xyz[j]); free(b_wts[j]); }
        free(b_counts); free(b_xyz); free(b_wts); free(basins);
        status = QTAIM_ERR_NOMEM; goto cleanup_ctx;
    }

    const double outer_pop_tol = (flow_opt_use && flow_opt_use->population_tolerance > 0.0)
                                     ? flow_opt_use->population_tolerance : 5e-5;
    const int32_t need_2e = (eng.need_coul || eng.need_gaunt || eng.need_breit);
    double **b_rho = NULL;
    if (need_2e && total_pts > 40000u && outer_pop_tol >= 2e-4) {
        b_rho = (double **)calloc((size_t)n_basins, sizeof(double *));
        if (b_rho) {
            int rho_mem_ok = 1;
            for (int32_t b = 0; b < n_basins; ++b) {
                if (b_counts[b] > 0u) {
                    b_rho[b] = (double *)calloc(b_counts[b], sizeof(double));
                    if (!b_rho[b]) { rho_mem_ok = 0; break; }
                }
            }
            if (!rho_mem_ok) {
                for (int32_t b = 0; b < n_basins; ++b) free(b_rho[b]);
                free(b_rho);
                b_rho = NULL;
            }
        }
    }

    for (int32_t b = 0; b < n_basins; ++b) {
        memset(thread_acc, 0, (size_t)n_threads * sizeof(qtaim_4c_atom_iqa));
        if (thread_aom_re) {
            memset(thread_aom_re, 0, (size_t)n_threads * aom_mat_len * sizeof(double));
            memset(thread_aom_im, 0, (size_t)n_threads * aom_mat_len * sizeof(double));
        }
        qtaim_4c_iqa_worker_ctx wctx;
        wctx.eng = &eng;
        wctx.target_basin = b;
        wctx.target_atom = basins[b].atom_index;
        wctx.n_pts = (qtaim_int)b_counts[b];
        wctx.xyz = b_xyz[b];
        wctx.wts = b_wts[b];
        wctx.q_override = NULL;
        wctx.rho1_out = b_rho ? b_rho[b] : NULL;
        wctx.pass_mode = b_rho ? 1 : 0;
        wctx.pop_tol = outer_pop_tol;
        wctx.n_threads = n_threads;
        wctx.thread_acc = thread_acc;
        wctx.thread_aom_re = thread_aom_re;
        wctx.thread_aom_im = thread_aom_im;

        if (b_counts[b] > 0) qtaim_parallel_for(use_ctx, (qtaim_int)b_counts[b], qtaim_4c_iqa_worker, &wctx);

        qtaim_4c_atom_iqa *bi = &basin_iqa[b];
        bi->atom_index = basins[b].atom_index;
        bi->converged = basins[b].converged;
        if (bi->atom_index >= 0 && bi->atom_index < n_atoms) {
            bi->nuclear_charge = density->atomic_Z[bi->atom_index];
            memcpy(bi->center, &density->atom_xyz[3 * bi->atom_index], 3 * sizeof(double));
        } else {
            memcpy(bi->center, basins[b].attractor_xyz, 3 * sizeof(double));
        }
        bi->N = basins[b].N;
        bi->q = bi->nuclear_charge - bi->N;
        memcpy(bi->dipole, basins[b].dipole, 3 * sizeof(double));
        bi->volume = NAN;
        bi->T_dirac = basins[b].G;
        for (int32_t t = 0; t < n_threads; ++t) {
            bi->V_ne_self  += thread_acc[t].V_ne_self;
            bi->V_ne_other += thread_acc[t].V_ne_other;
            if (!b_rho) {
                bi->V_ee_coulomb_hartree      += thread_acc[t].V_ee_coulomb_hartree;
                bi->V_ee_coulomb_xc           += thread_acc[t].V_ee_coulomb_xc;
                bi->V_ee_gaunt_hartree        += thread_acc[t].V_ee_gaunt_hartree;
                bi->V_ee_gaunt_xc             += thread_acc[t].V_ee_gaunt_xc;
                bi->V_ee_breit_retard_hartree += thread_acc[t].V_ee_breit_retard_hartree;
                bi->V_ee_breit_retard_xc      += thread_acc[t].V_ee_breit_retard_xc;
            }
        }
        if (basin_aom_re) {
            double *dst_r = basin_aom_re + (size_t)b * aom_mat_len;
            double *dst_i = basin_aom_im + (size_t)b * aom_mat_len;
            for (int32_t t = 0; t < n_threads; ++t) {
                const double *sr = thread_aom_re + (size_t)t * aom_mat_len;
                const double *si = thread_aom_im + (size_t)t * aom_mat_len;
                for (size_t k = 0; k < aom_mat_len; ++k) {
                    dst_r[k] += sr[k];
                    dst_i[k] += si[k];
                }
            }
            for (int32_t p = 0; p < n_act; ++p) {
                for (int32_t q = p + 1; q < n_act; ++q) {
                    size_t pq = (size_t)p * (size_t)n_act + (size_t)q;
                    size_t qp = (size_t)q * (size_t)n_act + (size_t)p;
                    dst_r[qp] = dst_r[pq];
                    dst_i[qp] = -dst_i[pq];
                }
            }
        }
        if (!b_rho) {
            free(b_xyz[b]); free(b_wts[b]);
            b_xyz[b] = NULL; b_wts[b] = NULL;
        }
    }
    if (b_rho) {
        size_t *c_counts = NULL;
        double **c_xyz = NULL, **c_q = NULL;
        int32_t cstat = qtaim_4c_iqa_compress_mol(
            n_basins, b_counts, (const double * const *)b_xyz, (const double * const *)b_wts,
            (const double * const *)b_rho, outer_pop_tol, &c_counts, &c_xyz, &c_q);
        for (int32_t b = 0; b < n_basins; ++b) {
            free(b_rho[b]); free(b_xyz[b]); free(b_wts[b]);
            b_rho[b] = NULL; b_xyz[b] = NULL; b_wts[b] = NULL;
        }
        free(b_rho);
        if (cstat != QTAIM_OK) {
            free(b_counts); free(b_xyz); free(b_wts);
            free(thread_acc); free(thread_aom_re); free(thread_aom_im);
            free(basin_aom_re); free(basin_aom_im); free(basin_iqa);
            qtaim_4c_iqa_engine_free(&eng); free(basins);
            status = cstat; goto cleanup_ctx;
        }
        for (int32_t b = 0; b < n_basins; ++b) {
            if (c_counts[b] > 0u) {
                memset(thread_acc, 0, (size_t)n_threads * sizeof(qtaim_4c_atom_iqa));
                qtaim_4c_iqa_worker_ctx wctx2;
                wctx2.eng = &eng;
                wctx2.target_basin = b;
                wctx2.target_atom = basins[b].atom_index;
                wctx2.n_pts = (qtaim_int)c_counts[b];
                wctx2.xyz = c_xyz[b];
                wctx2.wts = NULL;
                wctx2.q_override = c_q[b];
                wctx2.rho1_out = NULL;
                wctx2.pass_mode = 2;
                wctx2.pop_tol = outer_pop_tol;
                wctx2.n_threads = n_threads;
                wctx2.thread_acc = thread_acc;
                wctx2.thread_aom_re = NULL;
                wctx2.thread_aom_im = NULL;
                qtaim_parallel_for(use_ctx, (qtaim_int)c_counts[b], qtaim_4c_iqa_worker, &wctx2);
                qtaim_4c_atom_iqa *bi = &basin_iqa[b];
                for (int32_t t = 0; t < n_threads; ++t) {
                    bi->V_ee_coulomb_hartree      += thread_acc[t].V_ee_coulomb_hartree;
                    bi->V_ee_coulomb_xc           += thread_acc[t].V_ee_coulomb_xc;
                    bi->V_ee_gaunt_hartree        += thread_acc[t].V_ee_gaunt_hartree;
                    bi->V_ee_gaunt_xc             += thread_acc[t].V_ee_gaunt_xc;
                    bi->V_ee_breit_retard_hartree += thread_acc[t].V_ee_breit_retard_hartree;
                    bi->V_ee_breit_retard_xc      += thread_acc[t].V_ee_breit_retard_xc;
                }
            }
            free(c_xyz[b]); free(c_q[b]);
        }
        free(c_counts); free(c_xyz); free(c_q);
    }
    free(b_counts); free(b_xyz); free(b_wts);
    free(thread_acc); free(thread_aom_re); free(thread_aom_im);

    /* Compute AOM localization & delocalization indices lambda(A), delta(A,B) */
    double sum_lam_half_del = 0.0;
    double *F_ab = NULL;
    if (eng.need_aom) {
        F_ab = (double *)calloc((size_t)n_basins * (size_t)n_basins, sizeof(double));
        double *MA_re = n_act > 0 ? (double *)calloc((size_t)n_basins * aom_mat_len, sizeof(double)) : NULL;
        double *MA_im = n_act > 0 ? (double *)calloc((size_t)n_basins * aom_mat_len, sizeof(double)) : NULL;
        const int32_t nk = eng.n_k2_act;
        const size_t nk2 = nk > 0 ? ((size_t)nk * (size_t)nk) : 1u;
        double *CA_re = (nk > 0 && eng.n_k2_nz > 0) ? (double *)calloc((size_t)n_basins * nk2, sizeof(double)) : NULL;
        double *CA_im = (nk > 0 && eng.n_k2_nz > 0) ? (double *)calloc((size_t)n_basins * nk2, sizeof(double)) : NULL;
        if (!F_ab || (n_act > 0 && (!MA_re || !MA_im)) || (CA_re == NULL && nk > 0 && eng.n_k2_nz > 0)) {
            free(F_ab); free(MA_re); free(MA_im); free(CA_re); free(CA_im);
            free(basin_aom_re); free(basin_aom_im); free(basin_iqa);
            qtaim_4c_iqa_engine_free(&eng); free(basins);
            status = QTAIM_ERR_NOMEM; goto cleanup_ctx;
        }
        if (n_act > 0) {
            for (int32_t b = 0; b < n_basins; ++b) {
                const double *sr = basin_aom_re + (size_t)b * aom_mat_len;
                const double *si = basin_aom_im + (size_t)b * aom_mat_len;
                double *mr = MA_re + (size_t)b * aom_mat_len;
                double *mi = MA_im + (size_t)b * aom_mat_len;
                for (int32_t p = 0; p < n_act; ++p) {
                    for (int32_t r = 0; r < n_act; ++r) {
                        double dr = eng.d_dense_re[(size_t)p * (size_t)n_act + (size_t)r];
                        double di = eng.d_dense_im[(size_t)p * (size_t)n_act + (size_t)r];
                        if (dr == 0.0 && di == 0.0) continue;
                        for (int32_t q = 0; q < n_act; ++q) {
                            double sqr = sr[(size_t)r * (size_t)n_act + (size_t)q];
                            double sqi = si[(size_t)r * (size_t)n_act + (size_t)q];
                            mr[(size_t)p * (size_t)n_act + (size_t)q] += dr * sqr - di * sqi;
                            mi[(size_t)p * (size_t)n_act + (size_t)q] += dr * sqi + di * sqr;
                        }
                    }
                }
                if (CA_re) {
                    double *cr = CA_re + (size_t)b * nk2;
                    double *ci = CA_im + (size_t)b * nk2;
                    for (size_t nz = 0; nz < eng.n_k2_nz; ++nz) {
                        const qtaim_4c_k2_nz *knz = &eng.k2_nz[nz];
                        int32_t pu = density->k2_act_spinors[knz->u];
                        int32_t pv = density->k2_act_spinors[knz->v];
                        double svr = sr[(size_t)pu * (size_t)n_act + (size_t)pv];
                        double svi = si[(size_t)pu * (size_t)n_act + (size_t)pv];
                        size_t xy = (size_t)knz->x * (size_t)nk + (size_t)knz->y;
                        cr[xy] += knz->lr * svr - knz->li * svi;
                        ci[xy] += knz->lr * svi + knz->li * svr;
                    }
                }
            }
            for (int32_t a = 0; a < n_basins; ++a) {
                for (int32_t b = a; b < n_basins; ++b) {
                    const double *mar = MA_re + (size_t)a * aom_mat_len, *mai = MA_im + (size_t)a * aom_mat_len;
                    const double *mbr = MA_re + (size_t)b * aom_mat_len, *mbi = MA_im + (size_t)b * aom_mat_len;
                    double tr = 0.0;
                    for (int32_t p = 0; p < n_act; ++p) {
                        for (int32_t q = 0; q < n_act; ++q) {
                            size_t pq = (size_t)p * (size_t)n_act + (size_t)q;
                            size_t qp = (size_t)q * (size_t)n_act + (size_t)p;
                            tr += mar[pq] * mbr[qp] - mai[pq] * mbi[qp];
                        }
                    }
                    if (CA_re) {
                        const double *cr = CA_re + (size_t)a * nk2, *ci = CA_im + (size_t)a * nk2;
                        const double *sbr = basin_aom_re + (size_t)b * aom_mat_len;
                        const double *sbi = basin_aom_im + (size_t)b * aom_mat_len;
                        for (int32_t x = 0; x < nk; ++x) {
                            int32_t px = density->k2_act_spinors[x];
                            for (int32_t y = 0; y < nk; ++y) {
                                int32_t py = density->k2_act_spinors[y];
                                size_t xy = (size_t)x * (size_t)nk + (size_t)y;
                                size_t pxy = (size_t)px * (size_t)n_act + (size_t)py;
                                tr -= cr[xy] * sbr[pxy] - ci[xy] * sbi[pxy];
                            }
                        }
                    }
                    F_ab[(size_t)a * (size_t)n_basins + (size_t)b] = tr;
                    F_ab[(size_t)b * (size_t)n_basins + (size_t)a] = tr;
                }
            }
        }
        for (int32_t a = 0; a < n_basins; ++a) {
            basin_iqa[a].lambda_loc = F_ab[(size_t)a * (size_t)n_basins + (size_t)a];
            for (int32_t b = 0; b < n_basins; ++b) {
                sum_lam_half_del += F_ab[(size_t)a * (size_t)n_basins + (size_t)b];
            }
        }
        free(MA_re); free(MA_im); free(CA_re); free(CA_im);
    } else {
        for (int32_t b = 0; b < n_basins; ++b) basin_iqa[b].lambda_loc = NAN;
        sum_lam_half_del = NAN;
    }

    free(basin_aom_re); free(basin_aom_im);
    const int32_t eng_need_coul = eng.need_coul;
    const int32_t eng_need_gaunt = eng.need_gaunt;
    const int32_t eng_need_breit = eng.need_breit;
    int32_t ref_vee_exact = 1;
    double ref_vee_c = 0.0, ref_vee_g = 0.0, ref_vee_b = 0.0;
    if (eng_need_coul || eng_need_gaunt || eng_need_breit) {
        status = qtaim_4c_mol_ref_2e(use_ctx, density, &eng, outer_pop_tol,
                                     &ref_vee_exact, &ref_vee_c, &ref_vee_g, &ref_vee_b);
        if (status != QTAIM_OK) {
            qtaim_4c_iqa_engine_free(&eng);
            free(F_ab);
            free(basin_iqa); free(basins);
            goto cleanup_ctx;
        }
    }
    qtaim_4c_iqa_engine_free(&eng);

    for (int32_t b = 0; b < n_basins; ++b) {
        qtaim_4c_atom_iqa *bi = &basin_iqa[b];
        if (bi->atom_index >= 0 && bi->atom_index < n_atoms) {
            double vnn = 0.0;
            double za = density->atomic_Z[bi->atom_index];
            for (int32_t other = 0; other < n_atoms; ++other) {
                if (other == bi->atom_index) continue;
                double zb = density->atomic_Z[other];
                if (zb == 0.0) continue;
                double dx = bi->center[0] - density->atom_xyz[3 * other + 0];
                double dy = bi->center[1] - density->atom_xyz[3 * other + 1];
                double dz = bi->center[2] - density->atom_xyz[3 * other + 2];
                double rab = sqrt(dx * dx + dy * dy + dz * dz);
                if (rab > 0.0) vnn += 0.5 * za * zb / rab;
            }
            bi->V_nn_half = vnn;
        }
        bi->V_ne_total = bi->V_ne_self + bi->V_ne_other;
        bi->V_ee_coulomb_total = bi->V_ee_coulomb_hartree + bi->V_ee_coulomb_xc;
        bi->V_ee_gaunt_total   = bi->V_ee_gaunt_hartree   + bi->V_ee_gaunt_xc;
        bi->V_ee_breit_retard_total = bi->V_ee_breit_retard_hartree + bi->V_ee_breit_retard_xc;
        bi->V_ee_breit_total = bi->V_ee_gaunt_total + bi->V_ee_breit_retard_total;
        bi->E_coulomb = bi->T_dirac + bi->V_ne_total + bi->V_nn_half + bi->V_ee_coulomb_total;
        bi->E_dcg     = bi->E_coulomb + bi->V_ee_gaunt_total;
        bi->E_dcb     = bi->E_coulomb + bi->V_ee_breit_total;
    }

    memset(atoms_out, 0, (size_t)n_atoms * sizeof(qtaim_4c_atom_iqa));
    for (int32_t a = 0; a < n_atoms; ++a) {
        atoms_out[a].atom_index = a;
        atoms_out[a].nuclear_charge = density->atomic_Z[a];
        memcpy(atoms_out[a].center, &density->atom_xyz[3 * a], 3 * sizeof(double));
        atoms_out[a].volume = NAN;
        atoms_out[a].lambda_loc = NAN;
    }
    if (delta_ab_out) memset(delta_ab_out, 0, (size_t)n_atoms * (size_t)n_atoms * sizeof(double));

    for (int32_t b = 0; b < n_basins; ++b) {
        int32_t a = basin_iqa[b].atom_index;
        if (a >= 0 && a < n_atoms) {
            atoms_out[a] = basin_iqa[b];
        }
    }
    if (delta_ab_out && F_ab) {
        for (int32_t b1 = 0; b1 < n_basins; ++b1) {
            int32_t a1 = basin_iqa[b1].atom_index;
            if (a1 < 0 || a1 >= n_atoms) continue;
            for (int32_t b2 = 0; b2 < n_basins; ++b2) {
                int32_t a2 = basin_iqa[b2].atom_index;
                if (a2 < 0 || a2 >= n_atoms || a1 == a2) continue;
                delta_ab_out[(size_t)a1 * (size_t)n_atoms + (size_t)a2] +=
                    2.0 * F_ab[(size_t)b1 * (size_t)n_basins + (size_t)b2];
            }
        }
    }
    free(F_ab);

    double ref_N = 0.0, ref_T = 0.0, ref_Vne = 0.0, ref_dip[3] = {0.0, 0.0, 0.0};
    status = qtaim_4c_mol_ref_1e(use_ctx, density, &ref_N, &ref_T, &ref_Vne, ref_dip);
    if (status != QTAIM_OK) {
        free(basin_iqa); free(basins);
        goto cleanup_ctx;
    }

    double sum_N = 0.0, sum_T = 0.0, sum_Vne = 0.0, sum_Vnn = 0.0;
    double sum_Coul = 0.0, sum_Gaunt = 0.0, sum_Bret = 0.0, sum_Btot = 0.0;
    double sum_Ec = 0.0, sum_Edcg = 0.0, sum_Edcb = 0.0;
    double sum_dip[3] = {0.0, 0.0, 0.0};
    for (int32_t b = 0; b < n_basins; ++b) {
        const qtaim_4c_atom_iqa *bi = &basin_iqa[b];
        sum_N    += bi->N;
        sum_T    += bi->T_dirac;
        sum_Vne  += bi->V_ne_total;
        sum_Vnn  += bi->V_nn_half;
        sum_Coul += bi->V_ee_coulomb_total;
        sum_Gaunt+= bi->V_ee_gaunt_total;
        sum_Bret += bi->V_ee_breit_retard_total;
        sum_Btot += bi->V_ee_breit_total;
        sum_Ec   += bi->E_coulomb;
        sum_Edcg += bi->E_dcg;
        sum_Edcb += bi->E_dcb;
        for (int32_t k = 0; k < 3; ++k) {
            sum_dip[k] += bi->dipole[k] - bi->N * bi->center[k];
        }
    }
    const double pop_tol = outer_pop_tol;
    const double res_N = sum_N - ref_N;
    const double res_T = sum_T - ref_T;
    const double res_Vne = sum_Vne - ref_Vne;
    const double res_Vee_c = eng_need_coul ? (sum_Coul - ref_vee_c) : 0.0;
    const double res_Vee_g = eng_need_gaunt ? (sum_Gaunt - ref_vee_g) : 0.0;
    const double res_Vee_b = eng_need_breit ? (sum_Bret - ref_vee_b) : 0.0;
    const double tol_N = fmax(1e-5, 4.0 * (double)n_basins * pop_tol);
    const double tol_T = fmax(1e-4, 8.0 * pop_tol * fmax(1.0, fabs(ref_T)));
    const double tol_V = fmax(1e-4, 8.0 * pop_tol * fmax(1.0, fabs(ref_Vne)));
    const double tol_Vee_c = fmax(1e-4, 8.0 * pop_tol * fmax(1.0, fabs(ref_vee_c)));
    const double tol_Vee_g = fmax(1e-5, 8.0 * pop_tol * fmax(1.0, fabs(ref_vee_g)));
    const double tol_Vee_b = fmax(1e-6, 8.0 * pop_tol * fmax(1.0, fabs(ref_vee_b)));
    const int32_t closure_ok = (fabs(res_N) <= tol_N) && (fabs(res_T) <= tol_T) && (fabs(res_Vne) <= tol_V) &&
                               (!eng_need_coul || fabs(res_Vee_c) <= tol_Vee_c) &&
                               (!eng_need_gaunt || fabs(res_Vee_g) <= tol_Vee_g) &&
                               (!eng_need_breit || fabs(res_Vee_b) <= tol_Vee_b) &&
                               (bk_rep.n_unconverged_basins == 0) &&
                               (bk_status == QTAIM_OK);

    if (report_out) {
        memset(report_out, 0, sizeof(*report_out));
        report_out->xc_tier = density->xc_tier;
        report_out->n_atoms = n_atoms;
        report_out->n_basins = n_basins;
        report_out->n_unconverged_basins = bk_rep.n_unconverged_basins;
        report_out->n_sample_points = (int32_t)(total_pts > INT32_MAX ? INT32_MAX : total_pts);
        report_out->finite_nucleus = has_finite_nuc;
        report_out->closure_verified = closure_ok;
        report_out->sum_N = sum_N;
        report_out->sum_T_dirac = sum_T;
        report_out->sum_V_ne = sum_Vne;
        report_out->sum_V_nn = sum_Vnn;
        report_out->sum_V_ee_coulomb = sum_Coul;
        report_out->sum_V_ee_gaunt = sum_Gaunt;
        report_out->sum_V_ee_breit_retard = sum_Bret;
        report_out->sum_V_ee_breit_total = sum_Btot;
        report_out->sum_E_coulomb = sum_Ec;
        report_out->sum_E_dcg = sum_Edcg;
        report_out->sum_E_dcb = sum_Edcb;
        report_out->sum_lambda_plus_half_delta = sum_lam_half_del;
        memcpy(report_out->sum_dipole, sum_dip, 3u * sizeof(double));
        report_out->ref_N = ref_N;
        report_out->ref_T_dirac = ref_T;
        report_out->ref_V_ne = ref_Vne;
        memcpy(report_out->ref_dipole, ref_dip, 3u * sizeof(double));
        report_out->ref_energy_total = isfinite(density->state_energy) ? density->state_energy : density->total_energy;
        report_out->closure_residual_N = res_N;
        report_out->closure_residual_T_dirac = res_T;
        report_out->closure_residual_V_ne = res_Vne;
        report_out->ref_V_ee_exact_analytical = ref_vee_exact;
        report_out->ref_V_ee_coulomb = ref_vee_c;
        report_out->ref_V_ee_gaunt = ref_vee_g;
        report_out->ref_V_ee_breit_retard = ref_vee_b;
        report_out->ref_V_ee_breit_total = ref_vee_g + ref_vee_b;
        report_out->closure_residual_V_ee_coulomb = res_Vee_c;
        report_out->closure_residual_V_ee_gaunt = res_Vee_g;
        report_out->closure_residual_V_ee_breit_retard = res_Vee_b;
    }

    free(basin_iqa);
    free(basins);
    status = closure_ok ? QTAIM_OK : QTAIM_ERR_CONVERGE;

cleanup_ctx:
    use_ctx->kinetic_eval = saved_kin;
    use_ctx->kinetic_user = saved_kin_user;
    use_ctx->kinetic_n_scratch = saved_kin_scratch;
    use_ctx->has_guide = saved_has_guide;
    use_ctx->guide = saved_guide;
    if (auto_mad) qtaim_multipole_approx_density_destroy(auto_mad);
    if (own_ctx) qtaim_ctx_destroy(own_ctx);
    return status;
}
