/*
 * tw_check.c -- the agreement check: the same cases computed by this code in a native build (glibc's math library,
 * -ffp-contract=off) and in the page (WebAssembly with wasi-libc's math library, no fused multiply-add). The native
 * values are recorded by tw_native.c into the page; the page recomputes them and compares.
 * Each value is a triple (kind, value, scale): kind 0 must be identical (counts, labels, status codes), kind 1 is
 * compared relative to its scale (the largest entry of its tensor, or itself), kind 2 absolutely.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "tw.h"

#define CHECK_SLOT (TW_SLOTS - 1)

typedef struct { double *out; int n, cap; } cw;

static void val(cw *c, int kind, double v, double scale)
{
    if (c->n + 3 > c->cap) return;
    c->out[c->n++] = kind;
    c->out[c->n++] = v;
    c->out[c->n++] = scale;
}
static void same(cw *c, double v) { val(c, 0, v, 0.0); }
static void rel(cw *c, double v) { val(c, 1, v, isfinite(v) ? fabs(v) : 0.0); }
static void relto(cw *c, double v, double scale) { val(c, 1, v, fabs(scale)); }
static void at(cw *c, double v) { val(c, 2, v, 1.0); }
static void group(cw *c, const double *v, int n)
{
    double s = 0.0;
    for (int i = 0; i < n; ++i)
        if (isfinite(v[i]) && fabs(v[i]) > s) s = fabs(v[i]);
    for (int i = 0; i < n; ++i) val(c, 1, v[i], s);
}

/* ---- the math library: the elementary functions the toy and the reference call ---- */
static void case_libm(cw *c, int arg)
{
    (void)arg;
    uint64_t s = 0x9E3779B97F4A7C15u;
    for (int i = 0; i < 160; ++i) {
        s = s * 6364136223846793005u + 1442695040888963407u;
        double x = (double)(s >> 11) * 0x1p-53;
        rel(c, exp(-50.0 * x));
        rel(c, exp(3.0 * x));
        rel(c, log(x + 1e-3));
        rel(c, sin(20.0 * x));
        rel(c, cos(20.0 * x));
        rel(c, expm1(1e-3 * x - 5e-4));
        rel(c, log1p(x - 0.5));
        rel(c, atanh(1.99 * x - 0.995));
        rel(c, erfc(6.0 * x - 3.0));
        rel(c, pow(10.0, 6.0 * x));
        rel(c, sqrt(x));
        rel(c, cbrt(x));
        rel(c, acos(2.0 * x - 1.0));
        rel(c, atan2(x - 0.5, 0.3));
        rel(c, log10(x + 1e-9));
    }
}

/* ---- the toy's states ---- */
static tw_slot *prepare(const char *id, double t)
{
    tw_slot *w = tw_slot_at(CHECK_SLOT);
    if (tw_load(w, tw_preset_find(id)) != TOYLC_OK) return NULL;
    w->norm_order = 16;
    w->t = t;
    tw_build(w);
    return w;
}

static const double pts[3][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.18}};

static void put_point(cw *c, const toylc_point *p)
{
    double all[9];
    rel(c, p->J0);
    rel(c, p->dJ0);
    group(c, p->g, 3);
    group(c, p->H, 6);
    group(c, p->T, 10);
    group(c, p->dg, 3);
    group(c, p->dH, 6);
    group(c, p->j, 3);
    group(c, p->Dj, 9);
    group(c, p->dj, 3);
    rel(c, p->rhoL);
    relto(c, p->lapL, fabs(p->lapL) + fabs(p->rhoL));
    rel(c, p->GL);
    relto(c, p->KL, fabs(p->KL) + fabs(p->GL));
    for (int i = 0; i < 9; ++i) all[i] = p->Dj[i];
    double s = 0.0;
    for (int i = 0; i < 9; ++i)
        if (isfinite(all[i]) && fabs(all[i]) > s) s = fabs(all[i]);
    relto(c, p->J0t, fabs(p->J0t) + fabs(p->J0));
    relto(c, p->source, s + fabs(p->J0));
}

static void put_jets(cw *c, const toylc_state *s)
{
    static toylc_jet_out o;
    toylc_eval_jet(s, pts[0], 6, &o);
    for (int n = 0; n <= 6; ++n) {
        int a = n * (n + 1) * (n + 2) / 6, b = (n + 1) * (n + 2) * (n + 3) / 6;
        group(c, o.J0 + a, b - a);
        for (int k = 0; k < 3; ++k) group(c, o.j[k] + a, b - a);
    }
}

static int jets_wanted(const char *id)
{
    static const char *const with[] = {"pair-gauss", "pair-slater", "pair-field", "every-setting", "drive-axial", "e-slater"};
    for (int i = 0; i < 6; ++i)
        if (strcmp(id, with[i]) == 0) return 1;
    return 0;
}

static void case_state(cw *c, int preset)
{
    const char *id = tw_preset_id(preset);
    double t = (strncmp(id, "drive", 5) == 0 || strcmp(id, "pair-moving") == 0) ? 0.7 : 0.0;
    tw_slot *w = prepare(id, t);
    if (!w) return;
    same(c, w->status);
    if (!w->built) return;
    same(c, w->s.norm_flags);
    rel(c, w->s.N0);
    relto(c, w->s.dN, w->s.N0);
    for (int i = 0; i < 3; ++i) {
        toylc_point p;
        same(c, toylc_eval(&w->s, pts[i], 3, &p));
        put_point(c, &p);
    }
    if (jets_wanted(id)) put_jets(c, &w->s);
}

static void case_delta(cw *c, int arg)
{
    (void)arg;
    tw_slot *w = tw_slot_at(CHECK_SLOT);
    tw_load(w, tw_preset_find("pair-field"));
    w->delta_group = 1;
    same(c, tw_build(w));
    if (!w->built) return;
    rel(c, w->s.N0);
    rel(c, w->s.dN);
    for (int i = 0; i < 3; ++i) {
        toylc_point p;
        toylc_eval(&w->s, pts[i], 3, &p);
        put_point(c, &p);
    }
}

/* ---- critical points ---- */
static const char *const cp_states[] = {"pair-gauss", "pair-slater", "pair-field", "pair-moving", "drive-axial", "every-setting"};

static void case_cps(cw *c, int arg)
{
    static double buf[TW_CP_VALUES];
    tw_slot *w = prepare(cp_states[arg], arg == 3 || arg == 4 ? 0.7 : 0.0);
    if (!w || !w->built) return;
    tw_find_cps(w, 0, buf);
    for (int k = 0; k < TW_CP_HEADER; ++k) same(c, buf[k]);
    for (int i = 0; i < w->ncp; ++i) {
        const toylc_cp *p = &w->cp[i];
        same(c, p->signature);
        same(c, p->flags);
        for (int k = 0; k < 3; ++k) at(c, p->x[k]);
        rel(c, p->J0);
        group(c, p->eig, 3);
    }
}

/* ---- dividing surfaces ---- */
static const char *const surf_states[] = {"pair-gauss-change", "pair-slater-change", "pair-cross-b", "pair-moving"};

static void case_surfaces(cw *c, int arg)
{
    static double buf[1 << 16], cps[TW_CP_VALUES];
    tw_slot *w = prepare(surf_states[arg], arg == 3 ? 0.7 : 0.0);
    if (!w || !w->built) return;
    tw_find_cps(w, 0, cps);
    tw_surfaces(w, 24, 1 | 2, buf, (int)(sizeof buf / sizeof buf[0]));
    const double *p = buf;
    while (*p != 0.0) {
        int type = (int)p[0];
        same(c, type);
        if (type == 1) {
            int n = (int)p[2];
            same(c, p[1]);
            for (int i = 0; i < 3; ++i) at(c, p[3 + 3 * (n - 1) + i]);
            p += 3 + 3 * n;
        } else if (type == 2) {
            int rays = (int)p[2], m = (int)p[3];
            same(c, p[1]);
            same(c, rays);
            for (int i = 0; i < rays; i += 3)
                for (int j = 7; j < m; j += 8)
                    for (int k = 0; k < 3; ++k) at(c, p[4 + 3 * (i * m + j) + k]);
            p += 4 + 3 * rays * m;
        } else if (type == 3) {
            int n = (int)p[3];
            same(c, p[1]);
            same(c, p[2]);
            for (int i = 0; i < n; i += 8)
                for (int k = 0; k < 4; ++k) at(c, p[4 + 4 * i + k]);
            p += 4 + 4 * n;
        } else if (type == 4) {
            at(c, p[1]);
            same(c, p[2]);
            p += 3;
        } else if (type == 5) {
            int n = (int)p[1];
            for (int k = 2; k < 5; ++k) at(c, p[k]);
            for (int i = 0; i < n; i += 16)
                for (int k = 0; k < 2; ++k) at(c, p[5 + 2 * i + k]);
            p += 5 + 2 * n;
        } else {
            break;
        }
    }
}

static void case_basins(cw *c, int arg)
{
    (void)arg;
    static double cps[TW_CP_VALUES], row[64];
    tw_slot *w = prepare("pair-gauss", 0.0);
    if (!w || !w->built) return;
    tw_find_cps(w, 0, cps);
    for (int j = 0; j < 17; ++j) {
        int n = tw_basin_row(w, j, 21, 17, -2.5, 2.5, -2.0, 2.0, 0.05, row);
        for (int i = 0; i < n; ++i) same(c, row[i]);
    }
}

static void case_isosurface(cw *c, int arg)
{
    (void)arg;
    static double cps[TW_CP_VALUES], tri[1 << 16];
    tw_slot *w = prepare("pair-slater", 0.0);
    if (!w || !w->built) return;
    tw_find_cps(w, 0, cps);
    tw_isosurface(w, 0.065, 0.2, -2.6, 2.6, 1.8, 1, tri, (int)(sizeof tri / sizeof tri[0]));
    int n = (int)tri[0], one = 0;
    double sum[3] = {0.0, 0.0, 0.0};
    for (int i = 0; i < n; ++i) {
        for (int v = 0; v < 3; ++v)
            for (int k = 0; k < 3; ++k) sum[k] += tri[1 + 10 * i + 3 * v + k];
        one += tri[1 + 10 * i + 9] == 1.0;
    }
    same(c, n);
    same(c, one);
    for (int k = 0; k < 3; ++k) at(c, n ? sum[k] / (3 * n) : 0.0);
}

/* ---- the exact reference and the toy's side of gate A ---- */
static const char *const gate_states[] = {"gatea-gauss", "gatea-gauss-tilted", "gatea-slater", "gatea-gauss-offset",
                                          "gatea-slater-curved"};

static void case_reference(cw *c, int arg)
{
    (void)arg;
    for (int i = 0; i < 5; ++i) {
        toylc_params p;
        refga_case rc;
        const char *why;
        refga_values v;
        refga_change d;
        toylc_preset(gate_states[i], &p);
        if (tw_family(&p, &rc, &why) || refga_at(&rc, &v) || refga_change_of(&rc, &d)) {
            same(c, -1);
            continue;
        }
        at(c, v.u_s);
        at(c, v.u_max[0]);
        at(c, v.u_max[1]);
        rel(c, v.norm);
        rel(c, d.du_s);
        rel(c, d.lin_du_s);
        for (int k = 0; k < 3; ++k)
            for (int a = 0; a < 2; ++a) {
                rel(c, v.obs[k][a]);
                rel(c, d.d[k][a]);
                relto(c, d.fixed[k][a], d.d[k][a]);
                relto(c, d.shift[k][a], d.d[k][a]);
                rel(c, d.lin[k][a]);
            }
    }
}

static const char *const tiny_states[] = {"pair-gauss-change", "pair-slater-change"};

static void case_pointwise(cw *c, int arg)
{
    (void)arg;
    static double b[80];
    for (int i = 0; i < 2; ++i) {
        tw_slot *w = prepare(tiny_states[i], 0.0);
        if (!w || !w->built) continue;
        tw_gatea(w, b);
        same(c, b[0]);
        at(c, b[56]);
        at(c, b[57]);
        relto(c, b[58], b[2]);
        relto(c, b[59], b[3]);
    }
}

/* arg 0: method 1 (difference of two integrations); arg 1: methods 2 and 3 (change density and shift) */
static void case_methods(cw *c, int arg)
{
    static double b[64];
    for (int i = 0; i < 2; ++i) {
        tw_slot *w = prepare(tiny_states[i], 0.0);
        if (!w || !w->built) continue;
        tw_methods(w, b);
        same(c, b[0]);
        if (b[0] != 0.0) continue;
        int nm = (int)b[1];
        const double *exact = b + 2 + 10 * nm + 3;
        for (int m = 0; m < nm; ++m) {
            const double *q = b + 2 + 10 * m;
            if ((q[0] == 1.0) != (arg == 0)) continue;
            for (int k = 0; k < 3; ++k) relto(c, q[1 + k], exact[k]);
        }
    }
}

static void case_populations(cw *c, int arg)
{
    (void)arg;
    static const char *const ids[2] = {"pair-gauss", "pair-slater"};
    static double b[32];
    for (int i = 0; i < 2; ++i) {
        tw_slot *w = prepare(ids[i], 0.0);
        if (!w || !w->built) continue;
        tw_populations(w, b);
        same(c, b[0]);
        for (int k = 0; k < 6; ++k) rel(c, b[1 + k]);
        for (int k = 0; k < 8; ++k) at(c, b[7 + k]);
        at(c, b[15]);
    }
}

static void case_cusp(cw *c, int arg)
{
    (void)arg;
    static double b[4];
    same(c, tw_cusp_jump(b));
    at(c, b[0]);
    at(c, b[1]);
}

static void case_field(cw *c, int arg)
{
    (void)arg;
    static double b[16];
    for (int i = 0; i < 2; ++i) {
        tw_slot *w = tw_slot_at(CHECK_SLOT);
        tw_load(w, tw_preset_find("pair-gauss"));
        tw_field_point(w, i ? 0.04 : -0.08, b);
        same(c, b[0]);
        rel(c, b[1]);
        rel(c, b[2]);
        at(c, b[3]);
        at(c, b[4]);
        tw_field_equivalence(w, b);
        same(c, b[0]);
        at(c, b[1]);
        at(c, b[2]);
    }
}

static void case_currents(cw *c, int arg)
{
    (void)arg;
    static const char *const ids[2] = {"pair-axial-b", "pair-cross-b"};
    static double b[8];
    for (int i = 0; i < 2; ++i) {
        tw_slot *w = prepare(ids[i], 0.0);
        if (!w || !w->built) continue;
        tw_current_stats(w, b);
        for (int k = 0; k < 5; ++k) at(c, b[k]);
    }
}

static void case_moving(cw *c, int arg)
{
    (void)arg;
    static double b[8];
    tw_slot *w = prepare("pair-moving", 0.0);
    if (!w || !w->built) return;
    for (int i = 0; i < 2; ++i) {
        tw_moving_stats(w, i ? 1.3 : 0.4, b);
        for (int k = 0; k < 3; ++k) at(c, b[k]);
    }
    static const double r0[3] = {0.4, 0.3, -0.5};
    double r1[3], F[9];
    tw_slot *a = prepare("drive-axial", 0.0);
    if (!a || !a->built) return;
    same(c, toylc_flow_map(&a->s, r0, 0.0, 1.7, r1, F));
    for (int k = 0; k < 3; ++k) at(c, r1[k]);
    group(c, F, 9);
}

static void case_quantum(cw *c, int arg)
{
    (void)arg;
    static double b[16], grid[64 * 64 + 2];
    tw_slot *w = prepare("pair-gauss", 0.0);
    if (!w || !w->built) return;
    tw_quantum_build(w, TOYLC_M_PROTON, TOYLC_M_DEUTERON, 0.1, 0.1, b);
    for (int f = 0; f < 5; ++f) same(c, b[f]);
    rel(c, b[5]);
    rel(c, b[6]);
    rel(c, b[7]);
    for (int f = -1; f < 5; ++f) {
        int n = tw_quantum_grid(w, f, -1.5, 1.5, -1.0, 1.0, 4, 3, grid);
        for (int i = 0; i < n - 2; ++i) at(c, grid[i]);
    }
}

/* ---- the list ---- */
typedef struct {
    const char *name;
    void (*run)(cw *, int);
    int arg;
    double tol1, tol2;
} check_case;

#define FIXED_CASES 23
/* the tolerances are the measured differences between the two builds (see PROVENANCE.txt of the page's assets), with a
 * small margin: relative values differ by at most a few units in the last place where the two math libraries do, and
 * traced surfaces by about 1e-11 bohr, since the tracer's step sizes use cbrt, where the libraries differ most */
static const check_case fixed_cases[FIXED_CASES] = {
    {"math library: elementary functions", case_libm, 0, 9e-16, 0.0},
    {"designated perturbation: the electric field", case_delta, 0, 1e-15, 1e-15},
    {"critical points: Gaussian pair", case_cps, 0, 1e-15, 1e-15},
    {"critical points: Slater pair", case_cps, 1, 1e-15, 1e-15},
    {"critical points: tilted electric field", case_cps, 2, 1e-15, 1e-15},
    {"critical points: moving pair", case_cps, 3, 1e-15, 1e-15},
    {"critical points: driven axial state", case_cps, 4, 1e-15, 1e-15},
    {"critical points: every setting on", case_cps, 5, 1e-15, 1e-15},
    {"dividing surface: Gaussian pair with the tiny change", case_surfaces, 0, 1e-15, 1e-10},
    {"dividing surface: Slater pair with the tiny change", case_surfaces, 1, 1e-15, 1e-10},
    {"dividing surface: field across the axis", case_surfaces, 2, 1e-15, 1e-10},
    {"dividing surface: moving pair, with the carried surface", case_surfaces, 3, 1e-15, 1e-10},
    {"basins by ascent: Gaussian pair", case_basins, 0, 0.0, 0.0},
    {"isosurface: Slater pair", case_isosurface, 0, 0.0, 1e-15},
    {"gate A reference: the five presets", case_reference, 0, 1e-15, 1e-15},
    {"gate A toy side: shift of the bond point", case_pointwise, 0, 1e-12, 1e-15},
    {"tiny change: difference of two integrations", case_methods, 0, 1e-12, 0.0},
    {"tiny change: change of the density and surface shift", case_methods, 1, 1e-14, 0.0},
    {"populations and moments by quadrature", case_populations, 0, 1e-15, 1e-15},
    {"electric field: exact and quadrature population", case_field, 0, 1e-15, 1e-15},
    {"magnetic field: current balances", case_currents, 0, 0.0, 1e-15},
    {"moving density: continuity, charge, flow map", case_moving, 0, 1e-15, 1e-15},
    {"Slater pair at finite c: J0 next to a point nucleus", case_cusp, 0, 0.0, 1e-15},
};

/* the fixed cases first, then one per state, then quantum nuclei */
static int n_states(void) { return tw_preset_count(); }

int tw_check_count(void) { return FIXED_CASES + n_states() + 1; }

const char *tw_check_name(int i)
{
    static char name[96];
    if (i < 0 || i >= tw_check_count()) return "";
    if (i < FIXED_CASES) return fixed_cases[i].name;
    if (i < FIXED_CASES + n_states()) {
        const char *id = tw_preset_id(i - FIXED_CASES);
        size_t n = strlen(id);
        if (n > sizeof name - 8) n = sizeof name - 8;
        memcpy(name, "state: ", 7);
        memcpy(name + 7, id, n);
        name[7 + n] = 0;
        return name;
    }
    return "quantum nuclei";
}

double tw_check_tolerance(int i, int kind)
{
    if (i < 0 || i >= tw_check_count()) return 0.0;
    if (i < FIXED_CASES) return kind == 1 ? fixed_cases[i].tol1 : fixed_cases[i].tol2;
    return 1e-15; /* states and quantum nuclei */
}

#ifndef TW_TOY_COMMIT
#define TW_TOY_COMMIT "unknown"
#endif
#ifndef TW_FLAGS
#define TW_FLAGS "unknown"
#endif
#if defined(__clang__)
#define TW_COMPILER ""
#elif defined(__GNUC__)
#define TW_COMPILER "GCC "
#else
#define TW_COMPILER ""
#endif
const char *tw_build_info(void) { return "toy " TW_TOY_COMMIT "; " TW_COMPILER __VERSION__ "; " TW_FLAGS; }

int tw_check_run(int i, double *out, int cap)
{
    cw c = {out, 0, cap};
    if (i < 0 || i >= tw_check_count()) return 0;
    if (i < FIXED_CASES) fixed_cases[i].run(&c, fixed_cases[i].arg);
    else if (i < FIXED_CASES + n_states()) case_state(&c, i - FIXED_CASES);
    else case_quantum(&c, 0);
    return c.n;
}
