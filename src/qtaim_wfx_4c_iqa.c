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
    int32_t n_tuv;
    int32_t has_coul;
    int32_t has_gaunt;
    double  p;
    double  P[3];
    double  sym_mult;
    int32_t max_la[3];
    int32_t max_lb[3];
    size_t  e_off;     /* offset into flat E table: x, y, z spans packed back-to-back */
    size_t  h_off;     /* offset into flat H_coul / H_j tables (in n_tuv units) */
    uint32_t n_prim_pairs;
    size_t   prim_pair_off;
} qtaim_4c_sp_pair;

typedef struct qtaim_4c_prim_pair {
    int32_t mu;
    int32_t nu;
    uint8_t lxa, lya, lza;
    uint8_t lxb, lyb, lzb;
    uint8_t is_ls;
    uint8_t is_k2;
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

    /* Optional k2 active spinor dense slice [prim_k2 * 2 + sp, k2_u] */
    int32_t  n_k2_act;
    int32_t *prim_k2_id;   /* [d->n_prims], -1 or [0, n_k2_prims) */
    int32_t  n_k2_prims;
    double  *c_k2_re;
    double  *c_k2_im;
    qtaim_4c_k2_nz *k2_nz;
    size_t   n_k2_nz;

    /* Surviving shell-pair engine */
    qtaim_4c_sp_pair *sp_pairs;
    size_t n_sp_pairs;
    qtaim_4c_prim_pair *prim_pairs;
    double *e_tab;
    double *h_coul_tab;
    double *h_jx_tab;
    double *h_jy_tab;
    double *h_jz_tab;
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
    free(eng->c_k2_re);
    free(eng->c_k2_im);
    free(eng->k2_nz);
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

static int32_t qtaim_4c_iqa_engine_build(
    const qtaim_wfx_4c_density *d, uint32_t flags, qtaim_4c_iqa_engine *eng)
{
    memset(eng, 0, sizeof(*eng));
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
        if (nk_prims > 0) {
            size_t k2_span = (size_t)nk_prims * 2u * (size_t)nk;
            eng->c_k2_re = (double *)calloc(k2_span, sizeof(double));
            eng->c_k2_im = (double *)calloc(k2_span, sizeof(double));
            if (!eng->c_k2_re || !eng->c_k2_im) {
                free(ai_to_k2); free(f_re); free(f_im);
                qtaim_4c_iqa_engine_free(eng);
                return QTAIM_ERR_NOMEM;
            }
            for (int32_t mu = 0; mu < n_prims; ++mu) {
                int32_t kp = eng->prim_k2_id[mu];
                if (kp < 0) continue;
                for (int32_t sp = 0; sp < 2; ++sp) {
                    size_t ch = (size_t)mu * 2u + (size_t)sp;
                    size_t dst = ((size_t)kp * 2u + (size_t)sp) * (size_t)nk;
                    for (size_t m = d->nz_c_off[ch]; m < d->nz_c_off[ch + 1u]; ++m) {
                        int32_t ku = ai_to_k2[d->nz_c_ai[m]];
                        if (ku >= 0) {
                            eng->c_k2_re[dst + (size_t)ku] = d->nz_c_re[m];
                            eng->c_k2_im[dst + (size_t)ku] = d->nz_c_im[m];
                        }
                    }
                }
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
                for (int32_t ax = 0; ax < 3; ++ax) if (ma->exp_xyz[ax] > max_la[ax]) max_la[ax] = ma->exp_xyz[ax];
                for (int32_t ib = eng->sh_act_off[sb]; ib < eng->sh_act_off[sb + 1]; ++ib) {
                    int32_t nu = eng->sh_act_prims[ib];
                    const qtaim_prim_term *mb = &d->terms[nu];
                    int32_t cb = (int32_t)d->prim_comp_base[nu];
                    int is_ls = (ca != cb);
                    if ((is_ls && !eng->need_gaunt) || (!is_ls && !eng->need_coul)) continue;
                    int32_t lb = mb->exp_xyz[0] + mb->exp_xyz[1] + mb->exp_xyz[2];
                    if (la + lb > l_pair) l_pair = la + lb;
                    if (ia == eng->sh_act_off[sa]) {
                        for (int32_t ax = 0; ax < 3; ++ax) {
                            if (mb->exp_xyz[ax] > max_lb[ax]) max_lb[ax] = mb->exp_xyz[ax];
                        }
                    }
                    ++pp_here;
                }
            }
            if (pp_here == 0) continue;
            size_t n_tuv = (size_t)qtaim_tuv_idx(0, 0, l_pair + 1);
            ++n_sp;
            n_pp += (size_t)pp_here;
            total_h += n_tuv;
            total_e += qtaim_4c_iqa_e1d_stride(max_la[0], max_lb[0]) +
                       qtaim_4c_iqa_e1d_stride(max_la[1], max_lb[1]) +
                       qtaim_4c_iqa_e1d_stride(max_la[2], max_lb[2]);
        }
    }

    eng->n_sp_pairs = n_sp;
    if (n_sp == 0) { free(f_re); free(f_im); return QTAIM_OK; }

    eng->sp_pairs = (qtaim_4c_sp_pair *)calloc(n_sp, sizeof(qtaim_4c_sp_pair));
    eng->prim_pairs = (qtaim_4c_prim_pair *)malloc(n_pp * sizeof(qtaim_4c_prim_pair));
    eng->e_tab = (double *)malloc(total_e * sizeof(double));
    eng->h_coul_tab = eng->need_coul ? (double *)calloc(total_h, sizeof(double)) : NULL;
    eng->h_jx_tab = eng->need_gaunt ? (double *)calloc(total_h, sizeof(double)) : NULL;
    eng->h_jy_tab = eng->need_gaunt ? (double *)calloc(total_h, sizeof(double)) : NULL;
    eng->h_jz_tab = eng->need_gaunt ? (double *)calloc(total_h, sizeof(double)) : NULL;
    if (!eng->sp_pairs || !eng->prim_pairs || !eng->e_tab ||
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
            int32_t has_coul = 0, has_gaunt = 0, l_pair = 0;
            size_t pp_start = pp_pos;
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
                    if (is_ls) has_gaunt = 1; else has_coul = 1;
                    int32_t lb = mb->exp_xyz[0] + mb->exp_xyz[1] + mb->exp_xyz[2];
                    if (la + lb > l_pair) l_pair = la + lb;
                    for (int32_t ax = 0; ax < 3; ++ax) {
                        if (ma->exp_xyz[ax] > max_la[ax]) max_la[ax] = ma->exp_xyz[ax];
                        if (mb->exp_xyz[ax] > max_lb[ax]) max_lb[ax] = mb->exp_xyz[ax];
                    }
                    qtaim_4c_prim_pair *pp = &eng->prim_pairs[pp_pos++];
                    pp->mu = mu; pp->nu = nu;
                    pp->lxa = (uint8_t)ma->exp_xyz[0]; pp->lya = (uint8_t)ma->exp_xyz[1]; pp->lza = (uint8_t)ma->exp_xyz[2];
                    pp->lxb = (uint8_t)mb->exp_xyz[0]; pp->lyb = (uint8_t)mb->exp_xyz[1]; pp->lzb = (uint8_t)mb->exp_xyz[2];
                    pp->is_ls = (uint8_t)is_ls;
                    pp->is_k2 = (eng->prim_k2_id && eng->prim_k2_id[mu] >= 0 && eng->prim_k2_id[nu] >= 0) ? 1u : 0u;
                }
            }
            if (pp_pos == pp_start) continue;

            double kab = exp(-mu_ab * r2);
            double Px = (ta->alpha * ta->center[0] + tb->alpha * tb->center[0]) / p;
            double Py = (ta->alpha * ta->center[1] + tb->alpha * tb->center[1]) / p;
            double Pz = (ta->alpha * ta->center[2] + tb->alpha * tb->center[2]) / p;
            qtaim_md_1d_gen(max_la[0], max_lb[0], p, Px - ta->center[0], Px - tb->center[0], kab, Ex);
            qtaim_md_1d_gen(max_la[1], max_lb[1], p, Py - ta->center[1], Py - tb->center[1], 1.0, Ey);
            qtaim_md_1d_gen(max_la[2], max_lb[2], p, Pz - ta->center[2], Pz - tb->center[2], 1.0, Ez);

            int32_t n_tuv = qtaim_tuv_idx(0, 0, l_pair + 1);
            double sym_mult = (sa == sb) ? 1.0 : 2.0;

            qtaim_4c_sp_pair *sp = &eng->sp_pairs[sp_idx++];
            sp->sa = sa; sp->sb = sb;
            sp->L_pair = l_pair; sp->n_tuv = n_tuv;
            sp->has_coul = has_coul; sp->has_gaunt = has_gaunt;
            sp->p = p; sp->P[0] = Px; sp->P[1] = Py; sp->P[2] = Pz;
            sp->sym_mult = sym_mult;
            memcpy(sp->max_la, max_la, sizeof(max_la));
            memcpy(sp->max_lb, max_lb, sizeof(max_lb));
            sp->e_off = e_pos;
            sp->h_off = h_pos;
            sp->prim_pair_off = pp_start;
            sp->n_prim_pairs = (uint32_t)(pp_pos - pp_start);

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
            h_pos += (size_t)n_tuv;
        }
    }

    free(f_re);
    free(f_im);
    return QTAIM_OK;
}

typedef struct qtaim_4c_iqa_worker_ctx {
    const qtaim_4c_iqa_engine *eng;
    int32_t target_basin;
    int32_t target_atom;
    qtaim_int n_pts;
    const double *xyz;
    const double *wts;
    int32_t n_threads;
    qtaim_4c_atom_iqa *thread_acc; /* [n_threads] */
    double *thread_aom_re;         /* [n_threads * n_act * n_act] */
    double *thread_aom_im;         /* [n_threads * n_act * n_act] */
} qtaim_4c_iqa_worker_ctx;

static void qtaim_4c_iqa_alpha_dot(
    const double a_re[4], const double a_im[4],
    const double b_re[4], const double b_im[4],
    int32_t axis, double *out_re, double *out_im)
{
    /* alpha_x: (0<->3, 1<->2); alpha_y: -i(0,3)+i(1,2)-i(2,1)+i(3,0); alpha_z: +(0,2)-(1,3)+(2,0)-(3,1) */
    double r03 = a_re[3] * b_re[0] + a_im[3] * b_im[0];
    double i03 = a_re[3] * b_im[0] - a_im[3] * b_re[0];
    double r12 = a_re[2] * b_re[1] + a_im[2] * b_im[1];
    double i12 = a_re[2] * b_im[1] - a_im[2] * b_re[1];
    double r21 = a_re[1] * b_re[2] + a_im[1] * b_im[2];
    double i21 = a_re[1] * b_im[2] - a_im[1] * b_re[2];
    double r30 = a_re[0] * b_re[3] + a_im[0] * b_im[3];
    double i30 = a_re[0] * b_im[3] - a_im[0] * b_re[3];

    double r02 = a_re[2] * b_re[0] + a_im[2] * b_im[0];
    double i02 = a_re[2] * b_im[0] - a_im[2] * b_re[0];
    double r13 = a_re[3] * b_re[1] + a_im[3] * b_im[1];
    double i13 = a_re[3] * b_im[1] - a_im[3] * b_re[1];
    double r20 = a_re[0] * b_re[2] + a_im[0] * b_im[2];
    double i20 = a_re[0] * b_im[2] - a_im[0] * b_re[2];
    double r31 = a_re[1] * b_re[3] + a_im[1] * b_im[3];
    double i31 = a_re[1] * b_im[3] - a_im[1] * b_re[3];

    if (axis == 0) {
        *out_re = r03 + r12 + r21 + r30;
        *out_im = i03 + i12 + i21 + i30;
    } else if (axis == 1) {
        /* -i*(r+i*j) = +j - i*r ; +i*(r+i*j) = -j + i*r */
        *out_re = i03 - i12 + i21 - i30;
        *out_im = -r03 + r12 - r21 + r30;
    } else {
        *out_re = r02 - r13 + r20 - r31;
        *out_im = i02 - i13 + i20 - i31;
    }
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

    double *aom_re = (eng->need_aom && w->thread_aom_re)
                         ? w->thread_aom_re + (size_t)tid * (size_t)n_act * (size_t)n_act : NULL;
    double *aom_im = (eng->need_aom && w->thread_aom_im)
                         ? w->thread_aom_im + (size_t)tid * (size_t)n_act * (size_t)n_act : NULL;

    double *psi_re = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    double *psi_im = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    double *tilde_re = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    double *tilde_im = (double *)malloc((size_t)n_act * 4u * sizeof(double));
    /* Y[ap, sp2, c1]: 8 complex values per active primitive */
    double *Y_re = (double *)malloc((n_act_prims > 0 ? (size_t)n_act_prims : 1u) * 8u * sizeof(double));
    double *Y_im = (double *)malloc((n_act_prims > 0 ? (size_t)n_act_prims : 1u) * 8u * sizeof(double));

    double *T_re = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;
    double *T_im = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;
    double *Z_re = (nk > 0 && nk_prims > 0)
                       ? (double *)malloc(4u * (size_t)nk_prims * 2u * (size_t)nk * sizeof(double)) : NULL;
    double *Z_im = (nk > 0 && nk_prims > 0)
                       ? (double *)malloc(4u * (size_t)nk_prims * 2u * (size_t)nk * sizeof(double)) : NULL;
    double *A_re = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;
    double *A_im = nk > 0 ? (double *)malloc(4u * (size_t)nk * (size_t)nk * sizeof(double)) : NULL;

    if (!psi_re || !psi_im || !tilde_re || !tilde_im || !Y_re || !Y_im ||
        (nk > 0 && (!T_re || !T_im || !A_re || !A_im || (nk_prims > 0 && (!Z_re || !Z_im))))) {
        free(psi_re); free(psi_im); free(tilde_re); free(tilde_im);
        free(Y_re); free(Y_im); free(T_re); free(T_im); free(Z_re); free(Z_im); free(A_re); free(A_im);
        return;
    }

    double RC[QTAIM_NTUV_MAX], RK[QTAIM_NTUV_MAX], F[QTAIM_MAX_LPAIR + 3], seed[QTAIM_MAX_LPAIR + 3];
    for (qtaim_int idx = begin; idx < end; ++idx) {
        const double *pt = &w->xyz[3u * (size_t)idx];
        const double w1 = w->wts[idx];
        if (w1 == 0.0) continue;

        if (qtaim_wfx_4c_eval_amplitudes(d, pt, psi_re, psi_im, NULL) != QTAIM_OK) continue;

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
                /* tilde_{s,c} += D_{ps} * conj(psi_{p,c}) */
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

        /* V_ne */
        for (int32_t b = 0; b < d->n_atoms; ++b) {
            double zb = d->atomic_Z[b];
            if (zb == 0.0) continue;
            double rx = pt[0] - d->atom_xyz[3 * b + 0];
            double ry = pt[1] - d->atom_xyz[3 * b + 1];
            double rz = pt[2] - d->atom_xyz[3 * b + 2];
            double rb = sqrt(rx * rx + ry * ry + rz * rz);
            if (rb > 1e-14) {
                double dv = -w1 * zb * rho1 / rb;
                if (b == w->target_atom) acc->V_ne_self += dv;
                else acc->V_ne_other += dv;
            }
        }

        /* AOM upper triangle S_{pq}(A) += w1 * psi_p^\dagger * psi_q */
        if (aom_re) {
            for (int32_t p = 0; p < n_act; ++p) {
                const double *pr = psi_re + (size_t)p * 4u, *pi = psi_im + (size_t)p * 4u;
                for (int32_t q = p; q < n_act; ++q) {
                    const double *qr = psi_re + (size_t)q * 4u, *qi = psi_im + (size_t)q * 4u;
                    double sr = 0.0, si = 0.0;
                    for (int32_t c = 0; c < 4; ++c) {
                        sr += pr[c] * qr[c] + pi[c] * qi[c];
                        si += pr[c] * qi[c] - pi[c] * qr[c];
                    }
                    size_t idx_pq = (size_t)p * (size_t)n_act + (size_t)q;
                    aom_re[idx_pq] += w1 * sr;
                    aom_im[idx_pq] += w1 * si;
                }
            }
        }

        /* Transform tilde -> Y[ap, sp2, c1] across active primitives */
        for (int32_t ap = 0; ap < n_act_prims; ++ap) {
            for (int32_t sp = 0; sp < 2; ++sp) {
                const double *cr = eng->c_act_re + ((size_t)ap * 2u + (size_t)sp) * (size_t)n_act;
                const double *ci = eng->c_act_im + ((size_t)ap * 2u + (size_t)sp) * (size_t)n_act;
                double yr[4] = {0.0}, yi[4] = {0.0};
                for (int32_t s = 0; s < n_act; ++s) {
                    double crs = cr[s], cis = ci[s];
                    if (crs == 0.0 && cis == 0.0) continue;
                    const double *tr = tilde_re + (size_t)s * 4u, *ti = tilde_im + (size_t)s * 4u;
                    for (int32_t c1 = 0; c1 < 4; ++c1) {
                        yr[c1] += tr[c1] * crs - ti[c1] * cis;
                        yi[c1] += tr[c1] * cis + ti[c1] * crs;
                    }
                }
                size_t ybase = ((size_t)ap * 2u + (size_t)sp) * 4u;
                for (int32_t c1 = 0; c1 < 4; ++c1) {
                    Y_re[ybase + (size_t)c1] = yr[c1];
                    Y_im[ybase + (size_t)c1] = yi[c1];
                }
            }
        }

        /* Active 2-RDM cumulant tensors A^(op)_{uv} -> T^(op)_{xy} -> Z^(op)_{kp,sp,x} */
        const int32_t n_op = eng->need_gaunt ? 4 : 1;
        if (nk > 0 && eng->n_k2_nz > 0) {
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
            if (nk_prims > 0) {
                size_t z_op_span = (size_t)nk_prims * 2u * (size_t)nk;
                for (int32_t op = 0; op < n_op; ++op) {
                    const double *top_r = T_re + (size_t)op * nk2;
                    const double *top_i = T_im + (size_t)op * nk2;
                    double *zop_r = Z_re + (size_t)op * z_op_span;
                    double *zop_i = Z_im + (size_t)op * z_op_span;
                    for (int32_t kp = 0; kp < nk_prims; ++kp) {
                        for (int32_t sp = 0; sp < 2; ++sp) {
                            const double *ckr = eng->c_k2_re + ((size_t)kp * 2u + (size_t)sp) * (size_t)nk;
                            const double *cki = eng->c_k2_im + ((size_t)kp * 2u + (size_t)sp) * (size_t)nk;
                            double *zrow_r = zop_r + ((size_t)kp * 2u + (size_t)sp) * (size_t)nk;
                            double *zrow_i = zop_i + ((size_t)kp * 2u + (size_t)sp) * (size_t)nk;
                            for (int32_t x = 0; x < nk; ++x) {
                                const double *tr = top_r + (size_t)x * (size_t)nk;
                                const double *ti = top_i + (size_t)x * (size_t)nk;
                                double sr = 0.0, si = 0.0;
                                for (int32_t y = 0; y < nk; ++y) {
                                    sr += tr[y] * ckr[y] - ti[y] * cki[y];
                                    si += tr[y] * cki[y] + ti[y] * ckr[y];
                                }
                                zrow_r[x] = sr;
                                zrow_i[x] = si;
                            }
                        }
                    }
                }
            }
        }

        double phi_H_c = 0.0;
        double pot_H_g[3] = {0.0, 0.0, 0.0};
        double bk_H[3] = {0.0, 0.0, 0.0};
        double u_c_xc = 0.0, u_g_xc = 0.0, u_b_ret_xc = 0.0;

        for (size_t sp_i = 0; sp_i < eng->n_sp_pairs; ++sp_i) {
            const qtaim_4c_sp_pair *sp = &eng->sp_pairs[sp_i];
            double X_PC = sp->P[0] - pt[0], Y_PC = sp->P[1] - pt[1], Z_PC = sp->P[2] - pt[2];
            double p = sp->p;
            double R2 = X_PC * X_PC + Y_PC * Y_PC + Z_PC * Z_PC;
            double T = p * R2;
            int32_t do_breit = eng->need_breit && sp->has_gaunt;
            int32_t L_top_b = do_breit ? (sp->L_pair + 2) : sp->L_pair;
            qtaim_boys_vec(L_top_b, T, F);

            double prefC = QTAIM_TWO_PI / p;
            double m2p = 1.0;
            for (int32_t n = 0; n <= sp->L_pair; ++n) {
                seed[n] = prefC * m2p * F[n];
                m2p *= (-2.0 * p);
            }
            qtaim_hermite_seeded_R(sp->L_pair, X_PC, Y_PC, Z_PC, seed, RC);

            if (do_breit) {
                double prefK = -QTAIM_PI / (p * p);
                double Km0 = -((2.0 * T + 1.0) * F[0] + exp(-T));
                seed[0] = prefK * Km0;
                double m2pk = -2.0 * p;
                for (int32_t n = 1; n <= L_top_b; ++n) {
                    seed[n] = prefK * m2pk * (F[n - 1] - F[n]);
                    m2pk *= (-2.0 * p);
                }
                qtaim_hermite_seeded_R(L_top_b, X_PC, Y_PC, Z_PC, seed, RK);
            }

            /* Hartree contraction with precomputed sp->H_* */
            for (int32_t tuv = 0; tuv < sp->n_tuv; ++tuv) {
                size_t hid = sp->h_off + (size_t)tuv;
                double rc_v = RC[tuv];
                if (eng->need_coul && sp->has_coul) phi_H_c += eng->h_coul_tab[hid] * rc_v;
                if (eng->need_gaunt && sp->has_gaunt) {
                    pot_H_g[0] += eng->h_jx_tab[hid] * rc_v;
                    pot_H_g[1] += eng->h_jy_tab[hid] * rc_v;
                    pot_H_g[2] += eng->h_jz_tab[hid] * rc_v;
                }
            }
            if (do_breit) {
                for (int32_t t = 0; t <= sp->L_pair; ++t) {
                    for (int32_t u = 0; u <= sp->L_pair - t; ++u) {
                        for (int32_t v = 0; v <= sp->L_pair - t - u; ++v) {
                            size_t hid = sp->h_off + (size_t)qtaim_tuv_idx(t, u, v);
                            double h0 = eng->h_jx_tab[hid], h1 = eng->h_jy_tab[hid], h2 = eng->h_jz_tab[hid];
                            if (h0 == 0.0 && h1 == 0.0 && h2 == 0.0) continue;
                            double rxx = RK[qtaim_tuv_idx(t + 2, u, v)];
                            double rxy = RK[qtaim_tuv_idx(t + 1, u + 1, v)];
                            double rxz = RK[qtaim_tuv_idx(t + 1, u, v + 1)];
                            double ryy = RK[qtaim_tuv_idx(t, u + 2, v)];
                            double ryz = RK[qtaim_tuv_idx(t, u + 1, v + 1)];
                            double rzz = RK[qtaim_tuv_idx(t, u, v + 2)];
                            bk_H[0] += h0 * rxx + h1 * rxy + h2 * rxz;
                            bk_H[1] += h0 * rxy + h1 * ryy + h2 * ryz;
                            bk_H[2] += h0 * rxz + h1 * ryz + h2 * rzz;
                        }
                    }
                }
            }

            /* Exchange + Active 2-RDM Cumulant primitive pairs */
            size_t sx = qtaim_4c_iqa_e1d_stride(sp->max_la[0], sp->max_lb[0]);
            size_t sy = qtaim_4c_iqa_e1d_stride(sp->max_la[1], sp->max_lb[1]);
            const double *ex_tab = eng->e_tab + sp->e_off;
            const double *ey_tab = ex_tab + sx;
            const double *ez_tab = ey_tab + sy;
            int32_t ntx = sp->max_la[0] + sp->max_lb[0] + 1;
            int32_t nty = sp->max_la[1] + sp->max_lb[1] + 1;
            int32_t ntz = sp->max_la[2] + sp->max_lb[2] + 1;

            for (uint32_t k = 0; k < sp->n_prim_pairs; ++k) {
                const qtaim_4c_prim_pair *pp = &eng->prim_pairs[sp->prim_pair_off + (size_t)k];
                double ic = 0.0, ik_xx = 0.0, ik_xy = 0.0, ik_xz = 0.0, ik_yy = 0.0, ik_yz = 0.0, ik_zz = 0.0;
                int32_t tmax = (int32_t)pp->lxa + (int32_t)pp->lxb;
                int32_t umax = (int32_t)pp->lya + (int32_t)pp->lyb;
                int32_t vmax = (int32_t)pp->lza + (int32_t)pp->lzb;

                for (int32_t t = 0; t <= tmax; ++t) {
                    double ex = qtaim_4c_iqa_e1d(ex_tab, sp->max_lb[0], ntx, pp->lxa, pp->lxb, t);
                    if (ex == 0.0) continue;
                    for (int32_t u = 0; u <= umax; ++u) {
                        double exy = ex * qtaim_4c_iqa_e1d(ey_tab, sp->max_lb[1], nty, pp->lya, pp->lyb, u);
                        if (exy == 0.0) continue;
                        for (int32_t v = 0; v <= vmax; ++v) {
                            double e = exy * qtaim_4c_iqa_e1d(ez_tab, sp->max_lb[2], ntz, pp->lza, pp->lzb, v);
                            if (e == 0.0) continue;
                            ic += e * RC[qtaim_tuv_idx(t, u, v)];
                            if (pp->is_ls && eng->need_breit) {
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

                int32_t ap = eng->prim_act_id[pp->mu], bp = eng->prim_act_id[pp->nu];
                const double *ya0r = Y_re + ((size_t)ap * 2u + 0u) * 4u, *ya0i = Y_im + ((size_t)ap * 2u + 0u) * 4u;
                const double *ya1r = Y_re + ((size_t)ap * 2u + 1u) * 4u, *ya1i = Y_im + ((size_t)ap * 2u + 1u) * 4u;
                const double *yb0r = Y_re + ((size_t)bp * 2u + 0u) * 4u, *yb0i = Y_im + ((size_t)bp * 2u + 0u) * 4u;
                const double *yb1r = Y_re + ((size_t)bp * 2u + 1u) * 4u, *yb1i = Y_im + ((size_t)bp * 2u + 1u) * 4u;

                if (!pp->is_ls) {
                    double wc = 0.0;
                    for (int32_t c1 = 0; c1 < 4; ++c1) {
                        wc += (ya0r[c1] * yb0r[c1] + ya0i[c1] * yb0i[c1]) +
                              (ya1r[c1] * yb1r[c1] + ya1i[c1] * yb1i[c1]);
                    }
                    u_c_xc -= sp->sym_mult * ic * wc;
                } else {
                    const double *ar[2] = {ya0r, ya1r}, *ai[2] = {ya0i, ya1i};
                    const double *br[2] = {yb0r, yb1r}, *bi[2] = {yb0i, yb1i};
                    double S_re[3][2][2], S_im[3][2][2];
                    for (int32_t i1 = 0; i1 < 3; ++i1) {
                        for (int32_t s1 = 0; s1 < 2; ++s1) {
                            for (int32_t s2 = 0; s2 < 2; ++s2) {
                                qtaim_4c_iqa_alpha_dot(ar[s1], ai[s1], br[s2], bi[s2], i1,
                                                       &S_re[i1][s1][s2], &S_im[i1][s1][s2]);
                            }
                        }
                    }
                    double W_diag_sum = 0.0;
                    double ik_mat[3][3] = {
                        {ik_xx, ik_xy, ik_xz},
                        {ik_xy, ik_yy, ik_yz},
                        {ik_xz, ik_yz, ik_zz}
                    };
                    for (int32_t i1 = 0; i1 < 3; ++i1) {
                        double W_i[3] = {
                            S_re[i1][0][1] + S_re[i1][1][0],
                            S_im[i1][0][1] - S_im[i1][1][0],
                            S_re[i1][0][0] - S_re[i1][1][1]
                        };
                        W_diag_sum += W_i[i1];
                        if (eng->need_breit) {
                            for (int32_t j2 = 0; j2 < 3; ++j2) {
                                u_b_ret_xc -= 0.5 * sp->sym_mult * ik_mat[i1][j2] * W_i[j2];
                            }
                        }
                    }
                    u_g_xc += sp->sym_mult * ic * W_diag_sum;
                }

                /* Active cumulant lambda^{act} contribution */
                if (pp->is_k2 && eng->n_k2_nz > 0) {
                    int32_t kap = eng->prim_k2_id[pp->mu], kbp = eng->prim_k2_id[pp->nu];
                    const double *car0 = eng->c_k2_re + ((size_t)kap * 2u + 0u) * (size_t)nk;
                    const double *cai0 = eng->c_k2_im + ((size_t)kap * 2u + 0u) * (size_t)nk;
                    const double *car1 = eng->c_k2_re + ((size_t)kap * 2u + 1u) * (size_t)nk;
                    const double *cai1 = eng->c_k2_im + ((size_t)kap * 2u + 1u) * (size_t)nk;
                    size_t z_op_span = (size_t)nk_prims * 2u * (size_t)nk;
                    if (!pp->is_ls) {
                        const double *zr0 = Z_re + ((size_t)kbp * 2u + 0u) * (size_t)nk;
                        const double *zi0 = Z_im + ((size_t)kbp * 2u + 0u) * (size_t)nk;
                        const double *zr1 = Z_re + ((size_t)kbp * 2u + 1u) * (size_t)nk;
                        const double *zi1 = Z_im + ((size_t)kbp * 2u + 1u) * (size_t)nk;
                        double w_k2 = 0.0;
                        for (int32_t x = 0; x < nk; ++x) {
                            w_k2 += (car0[x] * zr0[x] + cai0[x] * zi0[x]) +
                                    (car1[x] * zr1[x] + cai1[x] * zi1[x]);
                        }
                        u_c_xc += sp->sym_mult * ic * w_k2;
                    } else {
                        double ik_mat[3][3] = {
                            {ik_xx, ik_xy, ik_xz},
                            {ik_xy, ik_yy, ik_yz},
                            {ik_xz, ik_yz, ik_zz}
                        };
                        for (int32_t op1 = 1; op1 < n_op; ++op1) {
                            int32_t ax1 = op1 - 1;
                            const double *zop_r = Z_re + (size_t)op1 * z_op_span;
                            const double *zop_i = Z_im + (size_t)op1 * z_op_span;
                            const double *zr0 = zop_r + ((size_t)kbp * 2u + 0u) * (size_t)nk;
                            const double *zi0 = zop_i + ((size_t)kbp * 2u + 0u) * (size_t)nk;
                            const double *zr1 = zop_r + ((size_t)kbp * 2u + 1u) * (size_t)nk;
                            const double *zi1 = zop_i + ((size_t)kbp * 2u + 1u) * (size_t)nk;
                            double g00_r = 0.0, g11_r = 0.0, g01_r = 0.0, g01_i = 0.0, g10_r = 0.0, g10_i = 0.0;
                            for (int32_t x = 0; x < nk; ++x) {
                                g00_r += car0[x] * zr0[x] + cai0[x] * zi0[x];
                                g11_r += car1[x] * zr1[x] + cai1[x] * zi1[x];
                                g01_r += car0[x] * zr1[x] + cai0[x] * zi1[x];
                                g01_i += car0[x] * zi1[x] - cai0[x] * zr1[x];
                                g10_r += car1[x] * zr0[x] + cai1[x] * zi0[x];
                                g10_i += car1[x] * zi0[x] - cai1[x] * zr0[x];
                            }
                            double b_k2[3] = {g01_r + g10_r, g01_i - g10_i, g00_r - g11_r};
                            u_g_xc -= sp->sym_mult * ic * b_k2[ax1];
                            if (eng->need_breit) {
                                for (int32_t ax2 = 0; ax2 < 3; ++ax2) {
                                    u_b_ret_xc += 0.5 * sp->sym_mult * ik_mat[ax1][ax2] * b_k2[ax2];
                                }
                            }
                        }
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
    free(Y_re); free(Y_im); free(T_re); free(T_im); free(Z_re); free(Z_im); free(A_re); free(A_im);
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

    qtaim_density_source src, gsrc;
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
        use_ctx, &src, options ? options->cp_options : NULL, options ? options->flow_options : NULL,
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
            bi->V_ee_coulomb_hartree      += thread_acc[t].V_ee_coulomb_hartree;
            bi->V_ee_coulomb_xc           += thread_acc[t].V_ee_coulomb_xc;
            bi->V_ee_gaunt_hartree        += thread_acc[t].V_ee_gaunt_hartree;
            bi->V_ee_gaunt_xc             += thread_acc[t].V_ee_gaunt_xc;
            bi->V_ee_breit_retard_hartree += thread_acc[t].V_ee_breit_retard_hartree;
            bi->V_ee_breit_retard_xc      += thread_acc[t].V_ee_breit_retard_xc;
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
        free(b_xyz[b]); free(b_wts[b]);
        b_xyz[b] = NULL; b_wts[b] = NULL;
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

    if (report_out) {
        memset(report_out, 0, sizeof(*report_out));
        report_out->xc_tier = density->xc_tier;
        report_out->n_atoms = n_atoms;
        report_out->n_basins = n_basins;
        report_out->n_unconverged_basins = bk_rep.n_unconverged_basins;
        report_out->n_sample_points = (int32_t)(total_pts > INT32_MAX ? INT32_MAX : total_pts);
        for (int32_t b = 0; b < n_basins; ++b) {
            const qtaim_4c_atom_iqa *bi = &basin_iqa[b];
            report_out->sum_N                 += bi->N;
            report_out->sum_T_dirac           += bi->T_dirac;
            report_out->sum_V_ne              += bi->V_ne_total;
            report_out->sum_V_nn              += bi->V_nn_half;
            report_out->sum_V_ee_coulomb      += bi->V_ee_coulomb_total;
            report_out->sum_V_ee_gaunt        += bi->V_ee_gaunt_total;
            report_out->sum_V_ee_breit_retard += bi->V_ee_breit_retard_total;
            report_out->sum_V_ee_breit_total  += bi->V_ee_breit_total;
            report_out->sum_E_coulomb         += bi->E_coulomb;
            report_out->sum_E_dcg             += bi->E_dcg;
            report_out->sum_E_dcb             += bi->E_dcb;
        }
        report_out->sum_lambda_plus_half_delta = sum_lam_half_del;
    }

    free(basin_iqa);
    free(basins);
    status = bk_status;

cleanup_ctx:
    use_ctx->kinetic_eval = saved_kin;
    use_ctx->kinetic_user = saved_kin_user;
    use_ctx->kinetic_n_scratch = saved_kin_scratch;
    use_ctx->has_guide = saved_has_guide;
    use_ctx->guide = saved_guide;
    if (own_ctx) qtaim_ctx_destroy(own_ctx);
    return status;
}
