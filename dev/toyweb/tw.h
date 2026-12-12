/*
 * tw.h -- what the toy's web page calls: settings by name, maps, critical points, dividing surfaces, basins, the exact
 * comparisons and the checks shown on the page. The toy itself is dev/toylc, unchanged; nothing here is part of
 * libqtaim. The same C files are compiled to WebAssembly for the page and natively for its agreement check
 * (build.sh). All numbers the page shows are computed here; its script only moves settings in and draws results.
 *
 * A "slot" holds one set of settings, the state built from it, its critical points and the plane the page draws.
 * Results are written as doubles into one exchange buffer (tw_buffer).
 * SPDX-License-Identifier: MIT
 */
#ifndef TW_H
#define TW_H

#include <stddef.h>
#include <stdint.h>

#include "toylc.h"
#include "toylc_ref_gatea.h"

#define TW_SLOTS 16          /* the page's sections hold one each; the last is the agreement check's */
#define TW_BUFFER (1 << 19) /* doubles */
#define TW_MAX_CP 64
/* critical points as written for the page: TW_CP_HEADER values (points listed; n, b, r, c and n - b + r - c over those
 * with J0 at or above the toy's floor; the number listed below it; the floor; whether the list is full), then 14 per
 * point */
#define TW_CP_HEADER 9
#define TW_CP_VALUES (TW_CP_HEADER + 14 * TW_MAX_CP)
#define TW_PI 3.14159265358979323846

typedef struct tw_slot {
    toylc_params p; /* the settings */
    /* composite settings: parts of p are formed from them when one of them is set */
    double R, axis_theta, axis_phi, mid[3]; /* angles in degrees */
    double spin_theta, spin_phi;
    double moment[2], coupling_log10; /* contact response: nuclear moments along z in nuclear magnetons, times 10^k */
    double quad_theta[2], quad_phi[2], dip_theta[2], dip_phi[2];
    double vp_moment[2], vp_theta[2], vp_phi[2];
    double c_value;
    int32_t c_infinite;
    double drive_width[TOYLC_MAX_DRIVE];
    int32_t drive_uniform[TOYLC_MAX_DRIVE];
    int32_t norm_order;  /* points per panel of the quadrature where there is no closed-form normalisation */
    int32_t delta_group; /* 0: none; else the group of settings designated as the perturbation (tw_delta_names) */
    double t;
    toylc_state s;
    int32_t built, status;
    int32_t ncp;
    toylc_cp cp[TW_MAX_CP];
    int32_t plane_mode;
    double plane_angle;
    double origin[3], eu[3], ev[3], en[3];
    char message[192];
} tw_slot;

tw_slot *tw_slot_at(int k);
double *tw_buffer(void);

/* ---- settings (tw_core.c) ---- */
int tw_key_count(void);
const char *tw_key_name(int i);
int tw_key_index(const char *name);
double tw_get(const tw_slot *w, int key);
void tw_set(tw_slot *w, int key, double v);
int tw_preset_count(void);
const char *tw_preset_id(int i);
const char *tw_preset_title(int i);
int tw_preset_find(const char *id);
int tw_preset_params(int i, toylc_params *p);
int tw_load(tw_slot *w, int preset);
const char *tw_delta_name(int group);
int32_t tw_build(tw_slot *w);
void tw_time(tw_slot *w, double t);
int tw_info(const tw_slot *w, double *out);
void tw_plane(tw_slot *w, int mode, double angle_deg);
void tw_to_plane(const tw_slot *w, const double r[3], double uvw[3]);
void tw_from_plane(const tw_slot *w, double u, double v, double ww, double r[3]);
int tw_grid(const tw_slot *w, int quantity, double umin, double umax, double vmin, double vmax, int nu, int nv, double *out);
int tw_probe(const tw_slot *w, double u, double v, double ww, double *out);
int tw_streams(const tw_slot *w, int field, double umin, double umax, double vmin, double vmax, double sep, double *out,
               int cap);

/* ---- topology (tw_topo.c) ---- */
int tw_find_cps(tw_slot *w, int use_previous, double *out);
int tw_track_cps(tw_slot *w, double *out);
int tw_surfaces(tw_slot *w, int rays, int flags, double *out, int cap); /* flags: 1 fans, 2 carried static surface */
int tw_basin_row(tw_slot *w, int j, int nu, int nv, double umin, double umax, double vmin, double vmax, double margin,
                 double *out);
int tw_isosurface(tw_slot *w, double level, double step, double umin, double umax, double vmax, int cut, double *out,
                  int cap);
int tw_ascend(const tw_slot *w, const double r[3], double step);

/* ---- exact comparisons and the page's computations (tw_exact.c) ---- */
/* the gate A family: 0 and the reference case if the settings are two equal-exponent functions with positive weights,
 * possibly weighted by the contact response, possibly in an electric field (Gaussians only); otherwise why not */
int tw_family(const toylc_params *p, refga_case *c, const char **why);
double tw_surface_distance(const refga_case *c, const double r[3]);
int tw_exact_curve(const tw_slot *w, double vmax, int n, double *out);
int tw_surface_checks(tw_slot *w, double *out);
int tw_tiny_numbers(double *out);
int tw_gatea(tw_slot *w, double *out);
int tw_populations(tw_slot *w, double *out);
int tw_methods(tw_slot *w, double *out);
int tw_coupling(tw_slot *w, double *out);
int tw_coupling_quadrature(tw_slot *w, int power, double *out);
int tw_cusp_jump(double *out);
int tw_field_point(tw_slot *w, double strength, double *out);
int tw_field_equivalence(tw_slot *w, double *out);
int tw_current_stats(tw_slot *w, double *out);
int tw_moving_stats(tw_slot *w, double t, double *out);
int tw_symmetry(tw_slot *w, double *out);
int tw_jet_errors(tw_slot *w, int point, double *out);
double tw_jet_repeat(const tw_slot *w, int order, int count);

/* ---- quantum nuclei (tw_quantum.c) ---- */
int tw_quantum_build(const tw_slot *w, double mass_a, double mass_b, double k_par, double k_perp, double *out);
int tw_quantum_grid(const tw_slot *w, int field, double umin, double umax, double vmin, double vmax, int nu, int nv,
                    double *out);
int tw_quantum_profile(const tw_slot *w, double umin, double umax, int n, double *out);

/* ---- agreement with a native build (tw_check.c) ---- */
int tw_check_count(void);
const char *tw_check_name(int i);
double tw_check_tolerance(int i, int kind);
/* writes triples (kind, value, scale): kind 0 must be identical, 1 relative to scale, 2 absolute (bohr) */
int tw_check_run(int i, double *out, int cap);

const char *tw_build_info(void);

#endif
