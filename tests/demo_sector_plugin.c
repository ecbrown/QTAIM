/*
 * demo_sector_plugin.c — Reference Shared-Library Sector Plugin (qtaim_plugin_init_v1)
 *
 * Demonstrates a dynamically loaded (dlopen / LoadLibraryA) osp(2M_F | 2M_B) -> G_{4,4,0}
 * sector plugin reporting tagged QTAIM_XC_LOWRANK_MODES with honest truncation residual
 * and automatic Compton horizon (lambda_C = 1/c) on a relativistic/non-BO L_chem model.
 *
 * SPDX-License-Identifier: MIT
 */

#include "QTAIM.h"
#include <math.h>
#include <stdlib.h>

typedef struct demo_pctx {
    double bond_r;
} demo_pctx;

static int32_t demo_build_wfn(void *pctx, qtaim_ctx *ctx, qtaim_wfn **wfn_out)
{
    (void)ctx;
    demo_pctx * st = (demo_pctx *)pctx;
    double r = st ? st->bond_r : 2.0;
    const double Z[2] = {1.0, 1.0};
    const double xyz[6] = {0.0, 0.0, 0.0,  0.0, 0.0, r};
    const int32_t sh_a[2] = {0, 1}, sh_l[2] = {0, 0}, sh_n[2] = {1, 1};
    const double exps[2] = {0.65, 0.65}, cfs[2] = {1.0, 1.0};
    const double occ[1] = {1.0};
    /* Normalized 1s bonding orbital */
    const double s12 = exp(-0.5 * 0.65 * r * r);
    const double c = 1.0 / sqrt(2.0 * (1.0 + s12));
    const double no_C[2] = {c, c};
    qtaim_wfn *w = qtaim_wfn_create_gto(2, Z, xyz, 2, sh_a, sh_l, sh_n, exps, cfs, 0, 1, 1, occ, no_C);
    if (!w) return QTAIM_ERR_NOMEM;
    *wfn_out = w;
    return QTAIM_OK;
}

static int32_t demo_fetch_weyl(void *pctx, int32_t *n_modes_out, double *moments_out3)
{
    (void)pctx;
    if (n_modes_out) *n_modes_out = 2;
    if (moments_out3) {
        /* 2 bosonic Weyl modes {occ, <q>, <p>}: e.g. deuteron ZPV + 1 cavity mode */
        moments_out3[0] = 1.0;  moments_out3[1] = 0.0; moments_out3[2] = 0.0;
        moments_out3[3] = 0.05; moments_out3[4] = 0.12; moments_out3[5] = 0.0;
    }
    return QTAIM_OK;
}

static void demo_destroy(void *pctx)
{
    free(pctx);
}

QTAIM_API int32_t qtaim_plugin_init_v1(qtaim_sector_plugin *out_plugin)
{
    if (!out_plugin) return QTAIM_ERR_ARG;
    demo_pctx *st = (demo_pctx *)calloc(1, sizeof(demo_pctx));
    if (!st) return QTAIM_ERR_NOMEM;
    st->bond_r = 2.0;

    out_plugin->abi_version       = QTAIM_PLUGIN_ABI_V1;
    out_plugin->name              = "demo_lchem_osp_plugin";
    out_plugin->m_fermi           = 4;
    out_plugin->m_bose            = 2;
    out_plugin->xc_tier           = QTAIM_XC_LOWRANK_MODES;
    out_plugin->horizon_mode      = QTAIM_HORIZON_AUTO;
    out_plugin->capabilities      = QTAIM_PCAP_WITT_1RDM | QTAIM_PCAP_LOWRANK_MODES |
                                    QTAIM_PCAP_RELATIVISTIC | QTAIM_PCAP_NONBO_WEYL;
    out_plugin->xc_trunc_residual = 1.25e-8;
    out_plugin->provider_ctx      = st;
    out_plugin->build_wfn         = demo_build_wfn;
    out_plugin->eval_osmotic_ga44 = NULL;
    out_plugin->fetch_weyl_moments = demo_fetch_weyl;
    out_plugin->destroy           = demo_destroy;
    return QTAIM_OK;
}
