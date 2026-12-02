/*
 * qtaim_ints_md.c — Native Analytical McMurchie-Davidson 1e & 2e GTO Integrals
 *
 * Evaluates overlap S, kinetic T, nuclear attraction V_ne, and 4-center
 * two-electron repulsion integrals (mu nu | kappa lambda) analytically in
 * Spherical Harmonic (cart = 0) and Cartesian (cart = 1) GTO bases up to i-shells.
 *
 * Implements CONVENTIONS.md Principle 2 in pure ISO C17 (zero VLAs, zero globals).
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

static void qtaim_prim_1e_triple(
    const qtaim_wfn *wfn,
    const qtaim_prim_term *ta,
    const qtaim_prim_term *tb,
    double *s_val,
    double *t_val,
    double *vn_val)
{
    double alpha = ta->alpha, beta = tb->alpha;
    double p = alpha + beta;
    double mu_red = (alpha * beta) / p;
    double dx = ta->center[0] - tb->center[0];
    double dy = ta->center[1] - tb->center[1];
    double dz = ta->center[2] - tb->center[2];
    double kab = exp(-mu_red * (dx * dx + dy * dy + dz * dz));
    if (kab < 1e-24) {
        if (s_val) *s_val = 0.0;
        if (t_val) *t_val = 0.0;
        if (vn_val) *vn_val = 0.0;
        return;
    }

    double Px = (alpha * ta->center[0] + beta * tb->center[0]) / p;
    double Py = (alpha * ta->center[1] + beta * tb->center[1]) / p;
    double Pz = (alpha * ta->center[2] + beta * tb->center[2]) / p;
    int lxa = ta->exp_xyz[0], lya = ta->exp_xyz[1], lza = ta->exp_xyz[2];
    int lxb = tb->exp_xyz[0], lyb = tb->exp_xyz[1], lzb = tb->exp_xyz[2];

    /* Extend lb by +2 only when kinetic T is requested (need lxb+2 <= 6 -> allocate [7][9][16] locally) */
    double Ex[7][9][16] = {{{0.0}}};
    double Ey[7][9][16] = {{{0.0}}};
    double Ez[7][9][16] = {{{0.0}}};

    const int max_b[3] = {lxb + (t_val ? 2 : 0), lyb + (t_val ? 2 : 0), lzb + (t_val ? 2 : 0)};
    const int la_arr[3] = {lxa, lya, lza};
    const double PA[3] = {Px - ta->center[0], Py - ta->center[1], Pz - ta->center[2]};
    const double PB[3] = {Px - tb->center[0], Py - tb->center[1], Pz - tb->center[2]};
    double (*E_arr[3])[9][16] = {Ex, Ey, Ez};

    double inv_2p = 0.5 / p;
    for (int ax = 0; ax < 3; ++ax) {
        double (*E)[9][16] = E_arr[ax];
        E[0][0][0] = (ax == 2) ? kab : 1.0;
        for (int i = 0; i < la_arr[ax]; ++i) {
            for (int t = 0; t <= i + 1; ++t) {
                double v = PA[ax] * E[i][0][t] + (double)(t + 1) * E[i][0][t + 1];
                if (t > 0) v += inv_2p * E[i][0][t - 1];
                E[i + 1][0][t] = v;
            }
        }
        for (int i = 0; i <= la_arr[ax]; ++i) {
            for (int j = 0; j < max_b[ax]; ++j) {
                for (int t = 0; t <= i + j + 1; ++t) {
                    double v = PB[ax] * E[i][j][t] + (double)(t + 1) * E[i][j][t + 1];
                    if (t > 0) v += inv_2p * E[i][j][t - 1];
                    E[i][j + 1][t] = v;
                }
            }
        }
    }

    double sp = sqrt(QTAIM_PI / p);
    double sp3 = sp * sp * sp;
    double w_ab = ta->weight * tb->weight;
    double sx = Ex[lxa][lxb][0];
    double sy = Ey[lya][lyb][0];
    double sz = Ez[lza][lzb][0];
    if (s_val) *s_val = w_ab * sp3 * sx * sy * sz;

    if (t_val) {
        double tx = beta * (double)(2 * lxb + 1) * sx - 2.0 * beta * beta * Ex[lxa][lxb + 2][0]
                  - ((lxb >= 2) ? (0.5 * (double)(lxb * (lxb - 1)) * Ex[lxa][lxb - 2][0]) : 0.0);
        double ty = beta * (double)(2 * lyb + 1) * sy - 2.0 * beta * beta * Ey[lya][lyb + 2][0]
                  - ((lyb >= 2) ? (0.5 * (double)(lyb * (lyb - 1)) * Ey[lya][lyb - 2][0]) : 0.0);
        double tz = beta * (double)(2 * lzb + 1) * sz - 2.0 * beta * beta * Ez[lza][lzb + 2][0]
                  - ((lzb >= 2) ? (0.5 * (double)(lzb * (lzb - 1)) * Ez[lza][lzb - 2][0]) : 0.0);
        *t_val = w_ab * sp3 * (tx * sy * sz + sx * ty * sz + sx * sy * tz);
    }

    if (vn_val) {
        int L_tot = (lxa + lxb) + (lya + lyb) + (lza + lzb);
        double R0[QTAIM_NTUV_MAX];
        double vsum = 0.0;
        for (int32_t c = 0; c < wfn->n_atoms; ++c) {
            qtaim_hermite_coulomb_R0(
                L_tot, p,
                Px - wfn->atom_xyz[3 * c + 0],
                Py - wfn->atom_xyz[3 * c + 1],
                Pz - wfn->atom_xyz[3 * c + 2],
                R0);
            double c_acc = 0.0;
            for (int t = 0; t <= lxa + lxb; ++t) {
                double vx = Ex[lxa][lxb][t];
                if (vx == 0.0) continue;
                for (int u = 0; u <= lya + lyb; ++u) {
                    double vxy = vx * Ey[lya][lyb][u];
                    if (vxy == 0.0) continue;
                    for (int v = 0; v <= lza + lzb; ++v) {
                        double vxyz = vxy * Ez[lza][lzb][v];
                        if (vxyz == 0.0) continue;
                        c_acc += vxyz * R0[qtaim_tuv_idx(t, u, v)];
                    }
                }
            }
            vsum -= wfn->atomic_Z[c] * c_acc;
        }
        *vn_val = w_ab * vsum;
    }
}

int32_t qtaim_md_int1e(
    const qtaim_wfn *wfn,
    double *S_out,
    double *T_out,
    double *Vnuc_out)
{
    if (!wfn) return QTAIM_ERR_ARG;
    int32_t nao = wfn->nao;
    size_t nn = (size_t)nao * (size_t)nao;
    if (S_out) memset(S_out, 0, nn * sizeof(double));
    if (T_out) memset(T_out, 0, nn * sizeof(double));
    if (Vnuc_out) memset(Vnuc_out, 0, nn * sizeof(double));

    for (int32_t mu = 0; mu < nao; ++mu) {
        for (int32_t nu = mu; nu < nao; ++nu) {
            double s_acc = 0.0, t_acc = 0.0, v_acc = 0.0;
            for (int32_t ia = wfn->ao_term_off[mu]; ia < wfn->ao_term_off[mu + 1]; ++ia) {
                for (int32_t ib = wfn->ao_term_off[nu]; ib < wfn->ao_term_off[nu + 1]; ++ib) {
                    double sv = 0.0, tv = 0.0, vv = 0.0;
                    qtaim_prim_1e_triple(
                        wfn, &wfn->terms[ia], &wfn->terms[ib],
                        &sv, T_out ? &tv : NULL, Vnuc_out ? &vv : NULL);
                    s_acc += sv;
                    t_acc += tv;
                    v_acc += vv;
                }
            }
            if (S_out) {
                S_out[(size_t)mu * nao + nu] = s_acc;
                S_out[(size_t)nu * nao + mu] = s_acc;
            }
            if (T_out) {
                T_out[(size_t)mu * nao + nu] = t_acc;
                T_out[(size_t)nu * nao + mu] = t_acc;
            }
            if (Vnuc_out) {
                Vnuc_out[(size_t)mu * nao + nu] = v_acc;
                Vnuc_out[(size_t)nu * nao + mu] = v_acc;
            }
        }
    }
    return QTAIM_OK;
}

static double qtaim_prim_eri_4c(
    const qtaim_prim_term *ta,
    const qtaim_prim_term *tb,
    const qtaim_prim_term *tc,
    const qtaim_prim_term *td)
{
    double p = ta->alpha + tb->alpha;
    double mu_ab = (ta->alpha * tb->alpha) / p;
    double abx = ta->center[0] - tb->center[0];
    double aby = ta->center[1] - tb->center[1];
    double abz = ta->center[2] - tb->center[2];
    double kab = exp(-mu_ab * (abx * abx + aby * aby + abz * abz));
    if (kab < 1e-20) return 0.0;

    double q = tc->alpha + td->alpha;
    double mu_cd = (tc->alpha * td->alpha) / q;
    double cdx = tc->center[0] - td->center[0];
    double cdy = tc->center[1] - td->center[1];
    double cdz = tc->center[2] - td->center[2];
    double kcd = exp(-mu_cd * (cdx * cdx + cdy * cdy + cdz * cdz));
    if (kab * kcd < 1e-22) return 0.0;

    double Px = (ta->alpha * ta->center[0] + tb->alpha * tb->center[0]) / p;
    double Py = (ta->alpha * ta->center[1] + tb->alpha * tb->center[1]) / p;
    double Pz = (ta->alpha * ta->center[2] + tb->alpha * tb->center[2]) / p;
    double Qx = (tc->alpha * tc->center[0] + td->alpha * td->center[0]) / q;
    double Qy = (tc->alpha * tc->center[1] + td->alpha * td->center[1]) / q;
    double Qz = (tc->alpha * tc->center[2] + td->alpha * td->center[2]) / q;

    int lxa = ta->exp_xyz[0], lya = ta->exp_xyz[1], lza = ta->exp_xyz[2];
    int lxb = tb->exp_xyz[0], lyb = tb->exp_xyz[1], lzb = tb->exp_xyz[2];
    int lxc = tc->exp_xyz[0], lyc = tc->exp_xyz[1], lzc = tc->exp_xyz[2];
    int lxd = td->exp_xyz[0], lyd = td->exp_xyz[1], lzd = td->exp_xyz[2];

    double Ex1[7][7][14], Ey1[7][7][14], Ez1[7][7][14];
    double Ex2[7][7][14], Ey2[7][7][14], Ez2[7][7][14];
    qtaim_md_1d_gen(lxa, lxb, p, Px - ta->center[0], Px - tb->center[0], 1.0, Ex1);
    qtaim_md_1d_gen(lya, lyb, p, Py - ta->center[1], Py - tb->center[1], 1.0, Ey1);
    qtaim_md_1d_gen(lza, lzb, p, Pz - ta->center[2], Pz - tb->center[2], kab, Ez1);

    qtaim_md_1d_gen(lxc, lxd, q, Qx - tc->center[0], Qx - td->center[0], 1.0, Ex2);
    qtaim_md_1d_gen(lyc, lyd, q, Qy - tc->center[1], Qy - td->center[1], 1.0, Ey2);
    qtaim_md_1d_gen(lzc, lzd, q, Qz - tc->center[2], Qz - td->center[2], kcd, Ez2);

    int L1 = (lxa + lxb) + (lya + lyb) + (lza + lzb);
    int L2 = (lxc + lxd) + (lyc + lyd) + (lzd + lzc);
    double theta = (p * q) / (p + q);
    double R0[QTAIM_NTUV_MAX];
    qtaim_hermite_coulomb_R0(L1 + L2, theta, Px - Qx, Py - Qy, Pz - Qz, R0);

    double spq = sqrt(QTAIM_PI / (p + q));
    double pref = spq * spq * spq * ta->weight * tb->weight * tc->weight * td->weight;

    double sum = 0.0;
    for (int t1 = 0; t1 <= lxa + lxb; ++t1) {
        double e1x = Ex1[lxa][lxb][t1];
        if (e1x == 0.0) continue;
        for (int u1 = 0; u1 <= lya + lyb; ++u1) {
            double e1xy = e1x * Ey1[lya][lyb][u1];
            if (e1xy == 0.0) continue;
            for (int v1 = 0; v1 <= lza + lzb; ++v1) {
                double e1xyz = e1xy * Ez1[lza][lzb][v1];
                if (e1xyz == 0.0) continue;
                for (int t2 = 0; t2 <= lxc + lxd; ++t2) {
                    double e2x = Ex2[lxc][lxd][t2];
                    if (e2x == 0.0) continue;
                    for (int u2 = 0; u2 <= lyc + lyd; ++u2) {
                        double e2xy = e2x * Ey2[lyc][lyd][u2];
                        if (e2xy == 0.0) continue;
                        for (int v2 = 0; v2 <= lzc + lzd; ++v2) {
                            double e2xyz = e2xy * Ez2[lzc][lzd][v2];
                            if (e2xyz == 0.0) continue;
                            double sgn = (((t2 + u2 + v2) & 1) != 0) ? -1.0 : 1.0;
                            sum += sgn * e1xyz * e2xyz * R0[qtaim_tuv_idx(t1 + t2, u1 + u2, v1 + v2)];
                        }
                    }
                }
            }
        }
    }
    return pref * sum;
}

typedef struct qtaim_eri_job {
    const qtaim_wfn *wfn;
    int32_t          n_pairs;
    const int32_t   *pair_mu;
    const int32_t   *pair_nu;
    double          *eri_out;
} qtaim_eri_job;

static void qtaim_eri_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_eri_job *jb = (qtaim_eri_job *)arg;
    const qtaim_wfn *wfn = jb->wfn;
    size_t nao = (size_t)wfn->nao;

    for (qtaim_int pq = begin; pq < end; ++pq) {
        int32_t mu = jb->pair_mu[pq];
        int32_t nu = jb->pair_nu[pq];
        /* Exploit 8-fold real AO permutation symmetry (mu<->nu, ka<->la, pq<->rs) */
        for (qtaim_int rs = pq; rs < jb->n_pairs; ++rs) {
            int32_t ka = jb->pair_mu[rs];
            int32_t la = jb->pair_nu[rs];
            double val = 0.0;
            for (int32_t ia = wfn->ao_term_off[mu]; ia < wfn->ao_term_off[mu + 1]; ++ia) {
                for (int32_t ib = wfn->ao_term_off[nu]; ib < wfn->ao_term_off[nu + 1]; ++ib) {
                    for (int32_t ic = wfn->ao_term_off[ka]; ic < wfn->ao_term_off[ka + 1]; ++ic) {
                        for (int32_t id = wfn->ao_term_off[la]; id < wfn->ao_term_off[la + 1]; ++id) {
                            val += qtaim_prim_eri_4c(&wfn->terms[ia], &wfn->terms[ib], &wfn->terms[ic], &wfn->terms[id]);
                        }
                    }
                }
            }
            /* Project onto full 8-fold symmetry orbit */
            jb->eri_out[((mu * nao + nu) * nao + ka) * nao + la] = val;
            jb->eri_out[((nu * nao + mu) * nao + ka) * nao + la] = val;
            jb->eri_out[((mu * nao + nu) * nao + la) * nao + ka] = val;
            jb->eri_out[((nu * nao + mu) * nao + la) * nao + ka] = val;
            jb->eri_out[((ka * nao + la) * nao + mu) * nao + nu] = val;
            jb->eri_out[((la * nao + ka) * nao + mu) * nao + nu] = val;
            jb->eri_out[((ka * nao + la) * nao + nu) * nao + mu] = val;
            jb->eri_out[((la * nao + ka) * nao + nu) * nao + mu] = val;
        }
    }
}

int32_t qtaim_md_int2e_full(qtaim_ctx *ctx, const qtaim_wfn *wfn, double *eri_out)
{
    if (!wfn || !eri_out) return QTAIM_ERR_ARG;
    int32_t nao = wfn->nao;
    int32_t n_pairs = (nao * (nao + 1)) / 2;
    int32_t *pmu = (int32_t *)malloc((size_t)n_pairs * sizeof(int32_t));
    int32_t *pnu = (int32_t *)malloc((size_t)n_pairs * sizeof(int32_t));
    if (!pmu || !pnu) {
        free(pmu); free(pnu);
        return QTAIM_ERR_NOMEM;
    }
    int32_t idx = 0;
    for (int32_t mu = 0; mu < nao; ++mu) {
        for (int32_t nu = mu; nu < nao; ++nu) {
            pmu[idx] = mu;
            pnu[idx] = nu;
            ++idx;
        }
    }
    qtaim_eri_job jb = {wfn, n_pairs, pmu, pnu, eri_out};
    qtaim_parallel_for(ctx, (qtaim_int)n_pairs, qtaim_eri_worker, &jb);
    free(pmu);
    free(pnu);
    return QTAIM_OK;
}
