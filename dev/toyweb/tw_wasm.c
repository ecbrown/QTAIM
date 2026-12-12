/*
 * tw_wasm.c -- the exported functions of the page's WebAssembly module: plain numbers in, results in the exchange
 * buffer, strings as addresses. The module imports nothing. Also a deliberate stack overflow, which must trap.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>

#include "tw.h"

#define EXPORT(name) __attribute__((export_name(#name))) name

static tw_slot *slot(int k)
{
    tw_slot *w = tw_slot_at(k);
    return w ? w : tw_slot_at(0);
}

double *EXPORT(tw_buffer_ptr)(void) { return tw_buffer(); }
int EXPORT(tw_buffer_size)(void) { return TW_BUFFER; }
int EXPORT(tw_slot_count)(void) { return TW_SLOTS; }
const char *EXPORT(tw_info_string)(void) { return tw_build_info(); }

int EXPORT(w_key_count)(void) { return tw_key_count(); }
const char *EXPORT(w_key_name)(int i) { return tw_key_name(i); }
double EXPORT(w_get)(int k, int key) { return tw_get(slot(k), key); }
void EXPORT(w_set)(int k, int key, double v) { tw_set(slot(k), key, v); }
int EXPORT(w_preset_count)(void) { return tw_preset_count(); }
const char *EXPORT(w_preset_id)(int i) { return tw_preset_id(i); }
const char *EXPORT(w_preset_title)(int i) { return tw_preset_title(i); }
const char *EXPORT(w_delta_name)(int g) { return tw_delta_name(g); }
int EXPORT(w_load)(int k, int preset) { return tw_load(slot(k), preset); }
void EXPORT(w_set_delta)(int k, int group) { slot(k)->delta_group = group; }
void EXPORT(w_set_norm_order)(int k, int order) { slot(k)->norm_order = order; }
int EXPORT(w_build)(int k) { return tw_build(slot(k)); }
const char *EXPORT(w_message)(int k) { return slot(k)->message; }
void EXPORT(w_time)(int k, double t) { tw_time(slot(k), t); }
int EXPORT(w_info)(int k) { return tw_info(slot(k), tw_buffer()); }
void EXPORT(w_plane)(int k, int mode, double angle) { tw_plane(slot(k), mode, angle); }
int EXPORT(w_plane_info)(int k)
{
    const tw_slot *w = slot(k);
    double *o = tw_buffer();
    for (int i = 0; i < 3; ++i) {
        o[i] = w->origin[i];
        o[3 + i] = w->eu[i];
        o[6 + i] = w->ev[i];
        o[9 + i] = w->en[i];
    }
    double a[3], b[3];
    tw_to_plane(w, w->p.X[0], a);
    tw_to_plane(w, w->p.X[1], b);
    for (int i = 0; i < 3; ++i) {
        o[12 + i] = a[i];
        o[15 + i] = b[i];
    }
    return 18;
}
int EXPORT(w_grid)(int k, int what, double umin, double umax, double vmin, double vmax, int nu, int nv)
{
    return tw_grid(slot(k), what, umin, umax, vmin, vmax, nu, nv, tw_buffer());
}
int EXPORT(w_probe)(int k, double u, double v, double w) { return tw_probe(slot(k), u, v, w, tw_buffer()); }
int EXPORT(w_streams)(int k, int field, double umin, double umax, double vmin, double vmax, double sep)
{
    return tw_streams(slot(k), field, umin, umax, vmin, vmax, sep, tw_buffer(), TW_BUFFER);
}
int EXPORT(w_find_cps)(int k, int previous) { return tw_find_cps(slot(k), previous, tw_buffer()); }
int EXPORT(w_track_cps)(int k) { return tw_track_cps(slot(k), tw_buffer()); }
int EXPORT(w_surfaces)(int k, int rays, int flags) { return tw_surfaces(slot(k), rays, flags, tw_buffer(), TW_BUFFER); }
int EXPORT(w_basin_row)(int k, int j, int nu, int nv, double umin, double umax, double vmin, double vmax, double margin)
{
    return tw_basin_row(slot(k), j, nu, nv, umin, umax, vmin, vmax, margin, tw_buffer());
}
int EXPORT(w_isosurface)(int k, double level, double step, double umin, double umax, double vmax, int cut)
{
    return tw_isosurface(slot(k), level, step, umin, umax, vmax, cut, tw_buffer(), TW_BUFFER);
}
const char *EXPORT(w_family_why)(int k)
{
    refga_case c;
    const char *why = "";
    return tw_family(&slot(k)->p, &c, &why) ? why : "";
}
int EXPORT(w_exact_curve)(int k, double vmax, int n) { return tw_exact_curve(slot(k), vmax, n, tw_buffer()); }
int EXPORT(w_surface_checks)(int k) { return tw_surface_checks(slot(k), tw_buffer()); }
int EXPORT(w_tiny_numbers)(void) { return tw_tiny_numbers(tw_buffer()); }
int EXPORT(w_cusp_jump)(void) { return tw_cusp_jump(tw_buffer()); }
int EXPORT(w_gatea)(int k) { return tw_gatea(slot(k), tw_buffer()); }
int EXPORT(w_populations)(int k) { return tw_populations(slot(k), tw_buffer()); }
int EXPORT(w_methods)(int k) { return tw_methods(slot(k), tw_buffer()); }
int EXPORT(w_coupling)(int k) { return tw_coupling(slot(k), tw_buffer()); }
int EXPORT(w_coupling_quadrature)(int k, int power) { return tw_coupling_quadrature(slot(k), power, tw_buffer()); }
int EXPORT(w_field_point)(int k, double strength) { return tw_field_point(slot(k), strength, tw_buffer()); }
int EXPORT(w_field_equivalence)(int k) { return tw_field_equivalence(slot(k), tw_buffer()); }
int EXPORT(w_current_stats)(int k) { return tw_current_stats(slot(k), tw_buffer()); }
int EXPORT(w_moving_stats)(int k, double t) { return tw_moving_stats(slot(k), t, tw_buffer()); }
int EXPORT(w_symmetry)(int k) { return tw_symmetry(slot(k), tw_buffer()); }
int EXPORT(w_jet_errors)(int k, int point) { return tw_jet_errors(slot(k), point, tw_buffer()); }
double EXPORT(w_jet_repeat)(int k, int order, int count) { return tw_jet_repeat(slot(k), order, count); }
int EXPORT(w_quantum_build)(int k, double ma, double mb, double kpar, double kperp)
{
    return tw_quantum_build(slot(k), ma, mb, kpar, kperp, tw_buffer());
}
int EXPORT(w_quantum_grid)(int k, int field, double umin, double umax, double vmin, double vmax, int nu, int nv)
{
    return tw_quantum_grid(slot(k), field, umin, umax, vmin, vmax, nu, nv, tw_buffer());
}
int EXPORT(w_quantum_profile)(int k, double umin, double umax, int n)
{
    return tw_quantum_profile(slot(k), umin, umax, n, tw_buffer());
}
int EXPORT(w_check_count)(void) { return tw_check_count(); }
const char *EXPORT(w_check_name)(int i) { return tw_check_name(i); }
double EXPORT(w_check_tolerance)(int i, int kind) { return tw_check_tolerance(i, kind); }
int EXPORT(w_check_run)(int i) { return tw_check_run(i, tw_buffer(), TW_BUFFER); }

/* each frame holds 8 KB of the stack: any depth beyond the stack's size must trap, since the stack is placed first
 * in memory and grows down towards address zero */
static double deeper(int n)
{
    volatile double frame[1024];
    for (int i = 0; i < 1024; ++i) frame[i] = n + i;
    double below = n > 0 ? deeper(n - 1) : 0.0;
    return below + frame[(n * 7) % 1024];
}
double EXPORT(w_overflow)(int depth) { return deeper(depth); }
