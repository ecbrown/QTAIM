/*
 * tw_core.c -- slots, settings by name, presets, building a state, the plane the page draws, maps, probes and
 * streamlines. The storage below is the page's: one page, one set of slots.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "tw.h"

static tw_slot tw_slots[TW_SLOTS];
static double tw_exchange[TW_BUFFER];

tw_slot *tw_slot_at(int k) { return (k >= 0 && k < TW_SLOTS) ? &tw_slots[k] : NULL; }
double *tw_buffer(void) { return tw_exchange; }

/* ---------------------------------------------------------------- settings by name */
enum { T_DOUBLE, T_INT, T_WIDTH, T_UNIFORM };
enum { G_NONE, G_GEOM, G_SPIN, G_CONTACT, G_QUAD, G_DIP, G_VPM, G_C, G_DRIVE };

typedef struct { char name[24]; size_t off; int8_t type, group, index; } tw_key;
#define TW_MAXKEYS 224
static tw_key tw_keys[TW_MAXKEYS];
static int tw_nkeys;

static void add_key(const char *name, size_t off, int type, int group, int index)
{
    if (tw_nkeys >= TW_MAXKEYS) return;
    tw_key *k = &tw_keys[tw_nkeys++];
    size_t n = strlen(name);
    if (n >= sizeof k->name) n = sizeof k->name - 1;
    memcpy(k->name, name, n);
    k->name[n] = 0;
    k->off = off;
    k->type = (int8_t)type;
    k->group = (int8_t)group;
    k->index = (int8_t)index;
}

#define KEY(name, member, group) add_key(name, offsetof(tw_slot, member), T_DOUBLE, group, 0)
#define IKEY(name, member, group) add_key(name, offsetof(tw_slot, member), T_INT, group, 0)

static void make_keys(void)
{
    if (tw_nkeys) return;
    KEY("R", R, G_GEOM); KEY("axis_theta", axis_theta, G_GEOM); KEY("axis_phi", axis_phi, G_GEOM);
    KEY("mid_x", mid[0], G_GEOM); KEY("mid_y", mid[1], G_GEOM); KEY("mid_z", mid[2], G_GEOM);
    KEY("c", c_value, G_C); IKEY("c_infinite", c_infinite, G_C);
    KEY("w_a_re", p.w_re[0], G_NONE); KEY("w_a_im", p.w_im[0], G_NONE);
    KEY("w_b_re", p.w_re[1], G_NONE); KEY("w_b_im", p.w_im[1], G_NONE);
    KEY("spin_theta", spin_theta, G_SPIN); KEY("spin_phi", spin_phi, G_SPIN);
    KEY("smooth_a", p.smooth[0], G_NONE); KEY("smooth_b", p.smooth[1], G_NONE);
    KEY("moment_a", moment[0], G_CONTACT); KEY("moment_b", moment[1], G_CONTACT);
    KEY("coupling_log10", coupling_log10, G_CONTACT);
    KEY("E_x", p.E[0], G_NONE); KEY("E_y", p.E[1], G_NONE); KEY("E_z", p.E[2], G_NONE);
    KEY("e_polar", p.e_polar, G_NONE); KEY("e_transfer", p.e_transfer, G_NONE);
    KEY("b_x", p.b[0], G_NONE); KEY("b_y", p.b[1], G_NONE); KEY("b_z", p.b[2], G_NONE);
    KEY("b_o_x", p.b_origin[0], G_NONE); KEY("b_o_y", p.b_origin[1], G_NONE); KEY("b_o_z", p.b_origin[2], G_NONE);
    KEY("b_dia", p.b_dia, G_NONE);
    KEY("rot_x", p.rot[0], G_NONE); KEY("rot_y", p.rot[1], G_NONE); KEY("rot_z", p.rot[2], G_NONE);
    KEY("rot_o_x", p.rot_origin[0], G_NONE); KEY("rot_o_y", p.rot_origin[1], G_NONE);
    KEY("rot_o_z", p.rot_origin[2], G_NONE);
    KEY("quad_a", p.quad[0], G_NONE); KEY("quad_b", p.quad[1], G_NONE);
    KEY("quad_theta_a", quad_theta[0], G_QUAD); KEY("quad_phi_a", quad_phi[0], G_QUAD);
    KEY("quad_theta_b", quad_theta[1], G_QUAD); KEY("quad_phi_b", quad_phi[1], G_QUAD);
    KEY("dip_a", p.dip[0], G_NONE); KEY("dip_b", p.dip[1], G_NONE);
    KEY("dip_theta_a", dip_theta[0], G_DIP); KEY("dip_phi_a", dip_phi[0], G_DIP);
    KEY("dip_theta_b", dip_theta[1], G_DIP); KEY("dip_phi_b", dip_phi[1], G_DIP);
    KEY("nl2", p.nl2, G_NONE); KEY("nl3", p.nl3, G_NONE);
    KEY("mo_spin", p.mo_spin, G_NONE); KEY("mo_phase", p.mo_phase, G_NONE);
    KEY("vp_moment_a", vp_moment[0], G_VPM); KEY("vp_moment_b", vp_moment[1], G_VPM);
    KEY("vp_theta_a", vp_theta[0], G_VPM); KEY("vp_phi_a", vp_phi[0], G_VPM);
    KEY("vp_theta_b", vp_theta[1], G_VPM); KEY("vp_phi_b", vp_phi[1], G_VPM);
    KEY("vp_smooth", p.vp_smooth, G_NONE);
    KEY("v_a_x", p.v_nuc[0][0], G_NONE); KEY("v_a_y", p.v_nuc[0][1], G_NONE); KEY("v_a_z", p.v_nuc[0][2], G_NONE);
    KEY("v_b_x", p.v_nuc[1][0], G_NONE); KEY("v_b_y", p.v_nuc[1][1], G_NONE); KEY("v_b_z", p.v_nuc[1][2], G_NONE);
    KEY("gaunt", p.gaunt, G_NONE); KEY("breit", p.breit, G_NONE); KEY("etf", p.etf, G_NONE);
    IKEY("n_rad_a", p.n_rad[0], G_NONE); IKEY("n_rad_b", p.n_rad[1], G_NONE);
    for (int n = 0; n < 2; ++n)
        for (int k = 0; k < TOYLC_MAX_RADIAL; ++k) {
            char name[24] = {'r', (char)('a' + n), (char)('0' + k), '.', 0};
            size_t base = offsetof(tw_slot, p.rad) + (size_t)(n * TOYLC_MAX_RADIAL + k) * sizeof(toylc_radial);
            strcpy(name + 4, "kind");
            add_key(name, base + offsetof(toylc_radial, kind), T_INT, G_NONE, 0);
            strcpy(name + 4, "expo");
            add_key(name, base + offsetof(toylc_radial, expo), T_DOUBLE, G_NONE, 0);
            strcpy(name + 4, "coef");
            add_key(name, base + offsetof(toylc_radial, coef), T_DOUBLE, G_NONE, 0);
        }
    IKEY("n_drive", p.n_drive, G_NONE);
    static const char *const part[] = {"cx", "cy", "cz", "ux", "uy", "uz", "sxx", "syy", "szz", "sxy", "sxz", "syz",
                                       "amp", "omega", "phase"};
    for (int m = 0; m < TOYLC_MAX_DRIVE; ++m) {
        size_t base = offsetof(tw_slot, p.drive) + (size_t)m * sizeof(toylc_drive);
        char name[24] = {'d', (char)('0' + m), '.', 0};
        strcpy(name + 3, "kind");
        add_key(name, base + offsetof(toylc_drive, kind), T_INT, G_NONE, m);
        for (int i = 0; i < 15; ++i) {
            size_t off = base;
            if (i < 3) off += offsetof(toylc_drive, center) + (size_t)i * sizeof(double);
            else if (i < 6) off += offsetof(toylc_drive, u) + (size_t)(i - 3) * sizeof(double);
            else if (i < 12) off += offsetof(toylc_drive, S) + (size_t)(i - 6) * sizeof(double);
            else if (i == 12) off += offsetof(toylc_drive, amp);
            else if (i == 13) off += offsetof(toylc_drive, omega);
            else off += offsetof(toylc_drive, phase);
            strcpy(name + 3, part[i]);
            add_key(name, off, T_DOUBLE, G_NONE, m);
        }
        strcpy(name + 3, "width");
        add_key(name, offsetof(tw_slot, drive_width) + (size_t)m * sizeof(double), T_WIDTH, G_DRIVE, m);
        strcpy(name + 3, "uniform");
        add_key(name, offsetof(tw_slot, drive_uniform) + (size_t)m * sizeof(int32_t), T_UNIFORM, G_DRIVE, m);
    }
    IKEY("norm_order", norm_order, G_NONE);
    IKEY("plane_mode", plane_mode, G_NONE);
    KEY("plane_angle", plane_angle, G_NONE);
}

int tw_key_count(void)
{
    make_keys();
    return tw_nkeys;
}
const char *tw_key_name(int i)
{
    make_keys();
    return (i >= 0 && i < tw_nkeys) ? tw_keys[i].name : "";
}
int tw_key_index(const char *name)
{
    make_keys();
    for (int i = 0; i < tw_nkeys; ++i)
        if (strcmp(tw_keys[i].name, name) == 0) return i;
    return -1;
}

double tw_get(const tw_slot *w, int key)
{
    make_keys();
    if (key < 0 || key >= tw_nkeys) return NAN;
    const char *base = (const char *)w;
    const tw_key *k = &tw_keys[key];
    if (k->type == T_INT || k->type == T_UNIFORM) {
        int32_t v;
        memcpy(&v, base + k->off, sizeof v);
        return v;
    }
    double v;
    memcpy(&v, base + k->off, sizeof v);
    return v;
}

static void direction(double theta_deg, double phi_deg, double e[3])
{
    double th = theta_deg * (TW_PI / 180.0), ph = phi_deg * (TW_PI / 180.0);
    e[0] = sin(th) * cos(ph);
    e[1] = sin(th) * sin(ph);
    e[2] = cos(th);
}
static void angles(const double v[3], double *theta_deg, double *phi_deg)
{
    double n = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (!(n > 0.0)) {
        *theta_deg = *phi_deg = 0.0;
        return;
    }
    double c = v[2] / n;
    c = c > 1.0 ? 1.0 : (c < -1.0 ? -1.0 : c);
    *theta_deg = acos(c) * (180.0 / TW_PI);
    *phi_deg = (v[0] != 0.0 || v[1] != 0.0) ? atan2(v[1], v[0]) * (180.0 / TW_PI) : 0.0;
}

/* the contact response of the nuclei's moments along z, times 10^k, for the present spin */
static void apply_contact(tw_slot *w)
{
    double s[3];
    toylc_spin(&w->p, s);
    double f = pow(10.0, w->coupling_log10);
    for (int n = 0; n < 2; ++n) {
        double m[3] = {0.0, 0.0, w->moment[n]};
        w->p.hf_eps[n] = f * toylc_hf_eps(m, s, TOYLC_C_LIGHT, TOYLC_HF_ETA);
    }
}

static void apply_group(tw_slot *w, int group, int index)
{
    if (group == G_GEOM) {
        double e[3];
        direction(w->axis_theta, w->axis_phi, e);
        for (int i = 0; i < 3; ++i) {
            w->p.X[0][i] = w->mid[i] - 0.5 * w->R * e[i];
            w->p.X[1][i] = w->mid[i] + 0.5 * w->R * e[i];
        }
    } else if (group == G_SPIN) {
        double th = w->spin_theta * (TW_PI / 180.0), ph = w->spin_phi * (TW_PI / 180.0);
        w->p.chi_re[0] = cos(0.5 * th);
        w->p.chi_im[0] = 0.0;
        w->p.chi_re[1] = sin(0.5 * th) * cos(ph);
        w->p.chi_im[1] = sin(0.5 * th) * sin(ph);
        if (w->moment[0] != 0.0 || w->moment[1] != 0.0) apply_contact(w);
    } else if (group == G_CONTACT) {
        apply_contact(w);
    } else if (group == G_QUAD) {
        for (int n = 0; n < 2; ++n) direction(w->quad_theta[n], w->quad_phi[n], w->p.quad_axis[n]);
    } else if (group == G_DIP) {
        for (int n = 0; n < 2; ++n) direction(w->dip_theta[n], w->dip_phi[n], w->p.dip_moment[n]);
    } else if (group == G_VPM) {
        for (int n = 0; n < 2; ++n) {
            double e[3];
            direction(w->vp_theta[n], w->vp_phi[n], e);
            for (int i = 0; i < 3; ++i) w->p.hf_moment[n][i] = w->vp_moment[n] * e[i];
        }
    } else if (group == G_C) {
        w->p.c = w->c_infinite ? HUGE_VAL : w->c_value;
    } else if (group == G_DRIVE) {
        w->p.drive[index].width = w->drive_uniform[index] ? HUGE_VAL : w->drive_width[index];
    }
}

void tw_set(tw_slot *w, int key, double v)
{
    make_keys();
    if (key < 0 || key >= tw_nkeys) return;
    char *base = (char *)w;
    const tw_key *k = &tw_keys[key];
    if (k->type == T_INT || k->type == T_UNIFORM) {
        int32_t i = (int32_t)v;
        memcpy(base + k->off, &i, sizeof i);
    } else {
        memcpy(base + k->off, &v, sizeof v);
    }
    if (k->group != G_NONE) apply_group(w, k->group, k->index);
}

/* ---------------------------------------------------------------- presets */
typedef struct { const char *id, *title; } tw_preset_entry;
static const tw_preset_entry own_presets[] = {
    {"pair-gauss", "Gaussian pair, unequal weights, tilted axis"},
    {"pair-slater", "Slater pair, point nuclei, c infinite"},
    {"pair-gauss-change", "Gaussian pair with the tiny change"},
    {"pair-slater-change", "Slater pair with the tiny change"},
    {"pair-field", "Gaussian pair in a tilted electric field"},
    {"pair-axial-b", "Equal Gaussians, magnetic field along the axis"},
    {"pair-cross-b", "Equal Gaussians, magnetic field across the axis"},
    {"pair-moving", "Gaussian pair carried by a moving deformation"},
    {"every-setting", "Every setting switched on at once"},
};
#define N_OWN ((int)(sizeof own_presets / sizeof own_presets[0]))

int tw_preset_count(void)
{
    int n = 0;
    while (toylc_preset_name(n)) ++n;
    return N_OWN + n;
}
const char *tw_preset_id(int i)
{
    if (i < 0 || i >= tw_preset_count()) return "";
    return i < N_OWN ? own_presets[i].id : toylc_preset_name(i - N_OWN);
}
const char *tw_preset_title(int i)
{
    if (i < 0 || i >= tw_preset_count()) return "";
    return i < N_OWN ? own_presets[i].title : toylc_preset_name(i - N_OWN);
}
int tw_preset_find(const char *id)
{
    for (int i = 0; i < tw_preset_count(); ++i)
        if (strcmp(tw_preset_id(i), id) == 0) return i;
    return -1;
}

int tw_preset_params(int i, toylc_params *p)
{
    if (i < 0 || i >= tw_preset_count()) return TOYLC_EINVAL;
    if (i >= N_OWN) return toylc_preset(toylc_preset_name(i - N_OWN), p);
    const char *id = own_presets[i].id;
    if (strcmp(id, "pair-gauss") == 0 || strcmp(id, "pair-gauss-change") == 0 || strcmp(id, "pair-field") == 0 ||
        strcmp(id, "every-setting") == 0) {
        toylc_preset("gatea-gauss-offset", p);
        if (strcmp(id, "pair-gauss-change") != 0 && strcmp(id, "every-setting") != 0) p->hf_eps[0] = p->hf_eps[1] = 0.0;
    } else if (strcmp(id, "pair-slater") == 0 || strcmp(id, "pair-slater-change") == 0) {
        toylc_preset("gatea-slater-curved", p);
        if (strcmp(id, "pair-slater") == 0) p->hf_eps[0] = p->hf_eps[1] = 0.0;
    } else {
        toylc_params_default(p);
    }
    if (strcmp(id, "pair-field") == 0 || strcmp(id, "every-setting") == 0) {
        p->E[0] = 0.02;
        p->E[1] = -0.01;
        p->E[2] = 0.03;
        p->e_polar = 1.0;
        p->e_transfer = 0.5;
    }
    if (strcmp(id, "pair-axial-b") == 0) p->b[2] = 0.3;
    if (strcmp(id, "pair-cross-b") == 0) {
        p->b[0] = 0.3;
        p->chi_re[0] = p->chi_re[1] = 1.0 / sqrt(2.0);
    }
    if (strcmp(id, "pair-moving") == 0) {
        p->w_re[1] = 0.6;
        p->n_drive = 1;
        p->drive[0] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0.0, 0.0, 0.0}, 1.0, {0.0, 0.0, 1.0}, {0}, 0.4, 1.0, 0.0};
    }
    if (strcmp(id, "every-setting") == 0) {
        const double b[3] = {0.05, -0.03, 0.08}, rot[3] = {0.01, 0.02, -0.01};
        memcpy(p->b, b, sizeof p->b);
        p->b_dia = 1.0;
        memcpy(p->rot, rot, sizeof p->rot);
        p->quad[0] = 0.04;
        p->quad[1] = -0.02;
        p->quad_axis[0][0] = 1.0;
        p->quad_axis[0][2] = 1.0;
        p->quad_axis[1][1] = 1.0;
        p->dip[0] = 0.03;
        p->dip_moment[0][0] = 0.6;
        p->dip_moment[0][2] = 0.8;
        p->nl2 = 0.3;
        p->nl3 = 0.2;
        p->mo_spin = 0.4;
        p->mo_phase = 0.3;
        p->hf_moment[0][2] = TOYLC_MU_PROTON;
        p->vp_smooth = 0.1;
        p->v_nuc[0][0] = 0.05;
        p->v_nuc[1][1] = -0.03;
        p->gaunt = 1.0;
        p->breit = 1.0;
        p->etf = 1.0;
    }
    return TOYLC_OK;
}

/* the composite settings that describe the parameters of a preset, for display */
static void derive_composites(tw_slot *w)
{
    toylc_params *p = &w->p;
    double d[3] = {p->X[1][0] - p->X[0][0], p->X[1][1] - p->X[0][1], p->X[1][2] - p->X[0][2]};
    w->R = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    angles(d, &w->axis_theta, &w->axis_phi);
    for (int i = 0; i < 3; ++i) w->mid[i] = 0.5 * (p->X[0][i] + p->X[1][i]);
    double s[3];
    toylc_spin(p, s);
    angles(s, &w->spin_theta, &w->spin_phi);
    w->c_infinite = isinf(p->c) ? 1 : 0;
    w->c_value = isinf(p->c) ? TOYLC_C_LIGHT : p->c;
    w->coupling_log10 = 0.0;
    const double mu[3] = {0.0, 0.0, TOYLC_MU_PROTON}, one[3] = {0.0, 0.0, 1.0};
    double mu_eps = toylc_hf_eps(mu, s, TOYLC_C_LIGHT, TOYLC_HF_ETA);
    double unit = toylc_hf_eps(one, s, TOYLC_C_LIGHT, TOYLC_HF_ETA);
    for (int n = 0; n < 2; ++n)
        w->moment[n] = p->hf_eps[n] == 0.0 ? 0.0 : (p->hf_eps[n] == mu_eps ? TOYLC_MU_PROTON : (unit != 0.0 ? p->hf_eps[n] / unit : 0.0));
    for (int n = 0; n < 2; ++n) {
        angles(p->quad_axis[n], &w->quad_theta[n], &w->quad_phi[n]);
        angles(p->dip_moment[n], &w->dip_theta[n], &w->dip_phi[n]);
        angles(p->hf_moment[n], &w->vp_theta[n], &w->vp_phi[n]);
        const double *m = p->hf_moment[n];
        w->vp_moment[n] = sqrt(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
    }
    for (int m = 0; m < TOYLC_MAX_DRIVE; ++m) {
        if (m >= p->n_drive) p->drive[m] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0, 0, 0}, 1.0, {0, 0, 1}, {0}, 0.0, 1.0, 0.0};
        w->drive_uniform[m] = isinf(p->drive[m].width) ? 1 : 0;
        w->drive_width[m] = isinf(p->drive[m].width) ? 1.0 : p->drive[m].width;
    }
    for (int n = 0; n < 2; ++n)
        for (int k = p->n_rad[n]; k < TOYLC_MAX_RADIAL; ++k)
            p->rad[n][k] = (toylc_radial){p->rad[n][0].kind, p->rad[n][0].expo, 0.0};
}

int tw_load(tw_slot *w, int preset)
{
    toylc_params p;
    int st = tw_preset_params(preset, &p);
    if (st != TOYLC_OK) return st;
    memset(w, 0, sizeof *w);
    w->p = p;
    w->norm_order = 20;
    derive_composites(w);
    return TOYLC_OK;
}

/* ---------------------------------------------------------------- building */
static const char *const delta_names[] = {"", "electric field", "magnetic field", "rotation", "nuclear quadrupole",
                                          "spin-dipolar hyperfine", "nonlinear electric", "magneto-optic",
                                          "nuclear moments' vector potential", "moving nuclei", "finite nuclear size",
                                          "small component (from c infinite)", "contact response"};
#define N_DELTA ((int)(sizeof delta_names / sizeof delta_names[0]))
const char *tw_delta_name(int group) { return (group >= 0 && group < N_DELTA) ? delta_names[group] : ""; }

static void switch_off(toylc_params *p, int group)
{
    switch (group) {
    case 1: p->E[0] = p->E[1] = p->E[2] = 0.0; break;
    case 2: p->b[0] = p->b[1] = p->b[2] = 0.0; break;
    case 3: p->rot[0] = p->rot[1] = p->rot[2] = 0.0; break;
    case 4: p->quad[0] = p->quad[1] = 0.0; break;
    case 5: p->dip[0] = p->dip[1] = 0.0; break;
    case 6: p->nl2 = p->nl3 = 0.0; break;
    case 7: p->mo_spin = p->mo_phase = 0.0; break;
    case 8: memset(p->hf_moment, 0, sizeof p->hf_moment); break;
    case 9: memset(p->v_nuc, 0, sizeof p->v_nuc); break;
    case 10: p->smooth[0] = p->smooth[1] = 0.0; break;
    case 11: p->c = HUGE_VAL; break;
    case 12: p->hf_eps[0] = p->hf_eps[1] = 0.0; break;
    default: break;
    }
}

static void put(tw_slot *w, const char *text)
{
    size_t n = strlen(text);
    if (n >= sizeof w->message) n = sizeof w->message - 1;
    memcpy(w->message, text, n);
    w->message[n] = 0;
}

static double norm3(const double *v) { return sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }

/* why the toy refused settings, from the conditions its header and TOY_LC.md state */
static void explain(tw_slot *w)
{
    const toylc_params *p = &w->p;
    if (p->n_rad[0] + p->n_rad[1] < 1) { put(w, "At least one radial function is needed."); return; }
    double cn = 0.0;
    for (int a = 0; a < 2; ++a) cn += p->chi_re[a] * p->chi_re[a] + p->chi_im[a] * p->chi_im[a];
    if (!(cn > 0.0)) { put(w, "The spinor is zero."); return; }
    if (!(p->c > 0.0)) { put(w, "The speed of light must be positive."); return; }
    for (int n = 0; n < 2; ++n)
        for (int k = 0; k < p->n_rad[n]; ++k) {
            const toylc_radial *q = &p->rad[n][k];
            if (!(q->expo > 0.0)) { put(w, "Every exponent must be positive."); return; }
            if (q->kind == TOYLC_SLATER && !(fabs(p->e_polar) * norm3(p->E) < 0.9 * q->expo)) {
                put(w, "A tilted Slater function must still decay: e_polar |E| must stay below 0.9 zeta.");
                return;
            }
        }
    for (int m = 0; m < p->n_drive; ++m) {
        const toylc_drive *q = &p->drive[m];
        double s2 = 0.0;
        for (int k = 0; k < 6; ++k) s2 += (k < 3 ? 1.0 : 2.0) * q->S[k] * q->S[k];
        if (q->kind == TOYLC_DRIVE_SHIFT && !(fabs(q->amp) * norm3(q->u) * 0.8577638849607068 / q->width < 0.9)) {
            put(w, "A shift mode might not be invertible: |amp| |u| sqrt(2/e) / width must stay below 0.9.");
            return;
        }
        if (q->kind == TOYLC_DRIVE_STRAIN && !(fabs(q->amp) * sqrt(s2) * (isfinite(q->width) ? 1.2130613194252668 : 1.0) < 0.9)) {
            put(w, "A strain mode might not be invertible: the amplitude times the strain is too large.");
            return;
        }
        if ((q->kind == TOYLC_DRIVE_TWIST || q->kind == TOYLC_DRIVE_ROTATE) && !(norm3(q->u) > 0.0)) {
            put(w, "A twist or rotation needs an axis u that is not zero.");
            return;
        }
        if (!(q->width > 0.0)) { put(w, "A drive width must be positive."); return; }
    }
    int moving = (norm3(p->v_nuc[0]) > 0.0 || norm3(p->v_nuc[1]) > 0.0) && (p->gaunt != 0.0 || p->breit != 0.0);
    if (isfinite(p->c) && (norm3(p->hf_moment[0]) > 0.0 || norm3(p->hf_moment[1]) > 0.0 || moving) && !(p->vp_smooth > 0.0)) {
        put(w, "The vector potentials of the nuclei need a smoothing length above zero.");
        return;
    }
    for (int n = 0; n < 2; ++n)
        if (p->quad[n] != 0.0 && !(norm3(p->quad_axis[n]) > 0.0)) { put(w, "A quadrupole needs an axis."); return; }
    if (w->delta_group) { put(w, "The toy cannot designate this change for these settings."); return; }
    put(w, "The toy refused these settings.");
}

/* builds the state of the present settings; critical points of the previous build stay as seeds until recomputed */
int32_t tw_build(tw_slot *w)
{
    int32_t st;
    w->built = 0;
    put(w, "");
    if (w->delta_group > 0 && w->delta_group < N_DELTA) {
        toylc_params base = w->p;
        switch_off(&base, w->delta_group);
        st = toylc_build_delta(&w->p, &base, &w->s);
        if (st == TOYLC_OK) put(w, "Perturbation designated; the change of the normalisation is integrated by quadrature.");
    } else {
        st = toylc_build(&w->p, &w->s);
        if (st == TOYLC_ENORM && w->norm_order > 0) {
            double estimate = 0.0;
            st = toylc_normalize_numeric(&w->s, w->norm_order, &estimate);
            if (st == TOYLC_OK) put(w, "No closed form for the normalisation: integrated by quadrature.");
        } else if (st == TOYLC_ENORM) {
            put(w, "No closed form for the normalisation: shown with N = 1.");
        }
    }
    w->status = st;
    w->built = st == TOYLC_OK || (st == TOYLC_ENORM && !w->delta_group);
    if (!w->built) {
        w->ncp = 0;
        explain(w);
    } else {
        toylc_set_time(&w->s, w->t);
    }
    tw_plane(w, w->plane_mode, w->plane_angle);
    return st;
}

void tw_time(tw_slot *w, double t)
{
    w->t = t;
    if (w->built) toylc_set_time(&w->s, t);
}

int tw_info(const tw_slot *w, double *out)
{
    refga_case c;
    const char *why = "";
    out[0] = w->status;
    out[1] = w->built;
    out[2] = w->built ? w->s.norm_flags : -1;
    out[3] = w->built ? w->s.norm_estimate : 0.0;
    out[4] = w->built ? w->s.N0 : 0.0;
    out[5] = w->built ? w->s.dN : 0.0;
    out[6] = w->built ? w->s.n_prim : 0;
    out[7] = w->built ? w->s.axial : 0;
    out[8] = tw_family(&w->p, &c, &why);
    out[9] = w->p.c;
    out[10] = w->p.hf_eps[0];
    out[11] = w->p.hf_eps[1];
    out[12] = w->p.n_drive;
    out[13] = w->t;
    return 14;
}

/* ---------------------------------------------------------------- the plane */
static void cross(const double a[3], const double b[3], double c[3])
{
    c[0] = a[1] * b[2] - a[2] * b[1];
    c[1] = a[2] * b[0] - a[0] * b[2];
    c[2] = a[0] * b[1] - a[1] * b[0];
}
static double dot(const double a[3], const double b[3]) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

/* a plane through the midpoint of the nuclei. Modes 0 and 1 hold both nuclei: u along the axis from the midpoint, v
 * across it, turned by the angle from the direction axis x z (x when the axis is z), or (mode 1) through the first bond
 * point found. Mode 2: across the axis, u along that direction and v along axis x u */
void tw_plane(tw_slot *w, int mode, double angle_deg)
{
    const toylc_params *p = &w->p;
    w->plane_mode = mode;
    w->plane_angle = angle_deg;
    double a[3], z[3] = {0.0, 0.0, 1.0}, q[3], f[3];
    for (int i = 0; i < 3; ++i) {
        w->origin[i] = 0.5 * (p->X[0][i] + p->X[1][i]);
        a[i] = p->X[1][i] - p->X[0][i];
    }
    double R = norm3(a);
    if (R > 0.0)
        for (int i = 0; i < 3; ++i) a[i] /= R;
    else a[0] = a[1] = 0.0, a[2] = 1.0;
    cross(a, z, f);
    double n = norm3(f);
    if (n < 1e-12) {
        f[0] = 1.0;
        f[1] = f[2] = 0.0;
        double d = dot(f, a);
        for (int i = 0; i < 3; ++i) f[i] -= d * a[i];
        n = norm3(f);
    }
    for (int i = 0; i < 3; ++i) f[i] /= n;
    cross(a, f, q);
    int found = 0;
    if (mode == 1) {
        for (int k = 0; k < w->ncp && !found; ++k) {
            if (w->cp[k].signature != -1) continue;
            double d[3] = {w->cp[k].x[0] - w->origin[0], w->cp[k].x[1] - w->origin[1], w->cp[k].x[2] - w->origin[2]};
            double along = dot(d, a);
            for (int i = 0; i < 3; ++i) d[i] -= along * a[i];
            double m = norm3(d);
            if (m > 1e-6) {
                for (int i = 0; i < 3; ++i) f[i] = d[i] / m;
                found = 1;
            }
        }
    }
    if (!found) {
        double ang = angle_deg * (TW_PI / 180.0), c = cos(ang), s = sin(ang);
        double g[3];
        for (int i = 0; i < 3; ++i) g[i] = c * f[i] + s * q[i];
        memcpy(f, g, sizeof f);
    }
    if (mode == 2) {
        memcpy(w->eu, f, sizeof f);
        cross(a, f, w->ev);
        memcpy(w->en, a, sizeof a);
        return;
    }
    memcpy(w->eu, a, sizeof a);
    memcpy(w->ev, f, sizeof f);
    cross(a, f, w->en);
}

void tw_to_plane(const tw_slot *w, const double r[3], double uvw[3])
{
    double d[3] = {r[0] - w->origin[0], r[1] - w->origin[1], r[2] - w->origin[2]};
    uvw[0] = dot(d, w->eu);
    uvw[1] = dot(d, w->ev);
    uvw[2] = dot(d, w->en);
}
void tw_from_plane(const tw_slot *w, double u, double v, double ww, double r[3])
{
    for (int i = 0; i < 3; ++i) r[i] = w->origin[i] + u * w->eu[i] + v * w->ev[i] + ww * w->en[i];
}

/* ---------------------------------------------------------------- maps */
static double quantity(const tw_slot *w, int what, const toylc_point *pt)
{
    switch (what) {
    case 0: return pt->J0 > 1e-300 ? log10(pt->J0) : -300.0;
    case 1: return pt->J0;
    case 2: return pt->dJ0;
    case 3: return pt->J0 > 0.0 ? pt->dJ0 / pt->J0 : 0.0;
    case 4: return dot(pt->j, w->eu);
    case 5: return dot(pt->j, w->ev);
    case 6: return dot(pt->j, w->en);
    case 7: {
        double m = norm3(pt->j);
        return m > 1e-300 ? log10(m) : -300.0;
    }
    case 8: return pt->source;
    case 9: return pt->J0t;
    case 10: return pt->J0 > 0.0 ? (pt->J0 - pt->rhoL) / pt->J0 : 0.0;
    case 11: return norm3(pt->g);
    default: return NAN;
    }
}

/* nv rows of nu values, u across and v up; the two numbers after them are the least and greatest finite value */
int tw_grid(const tw_slot *w, int what, double umin, double umax, double vmin, double vmax, int nu, int nv, double *out)
{
    if (!w->built || nu < 2 || nv < 2 || nu * nv + 2 > TW_BUFFER) return 0;
    int order = (what == 8 || what == 11) ? 1 : 0;
    double lo = HUGE_VAL, hi = -HUGE_VAL;
    for (int j = 0; j < nv; ++j) {
        double v = vmin + (vmax - vmin) * j / (nv - 1);
        for (int i = 0; i < nu; ++i) {
            double u = umin + (umax - umin) * i / (nu - 1), r[3];
            tw_from_plane(w, u, v, 0.0, r);
            toylc_point pt;
            int st = toylc_eval(&w->s, r, order, &pt);
            double q = (st == TOYLC_OK || st == TOYLC_ECUSP) ? quantity(w, what, &pt) : NAN;
            out[j * nu + i] = q;
            if (isfinite(q) && q > -299.0) {
                if (q < lo) lo = q;
                if (q > hi) hi = q;
            }
        }
    }
    out[nu * nv] = lo;
    out[nu * nv + 1] = hi;
    return nu * nv + 2;
}

int tw_probe(const tw_slot *w, double u, double v, double ww, double *out)
{
    double r[3];
    tw_from_plane(w, u, v, ww, r);
    toylc_point pt;
    int st = w->built ? toylc_eval(&w->s, r, 2, &pt) : TOYLC_EINVAL;
    if (st != TOYLC_OK) {
        for (int k = 0; k < 22; ++k) out[k] = NAN;
        if (w->built && toylc_eval(&w->s, r, 0, &pt) != TOYLC_EINVAL) out[0] = pt.J0;
        out[18] = r[0];
        out[19] = r[1];
        out[20] = r[2];
        out[21] = st;
        return 22;
    }
    double H[9], ev[3], V[9];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) H[3 * i + j] = toylc_h(pt.H, i, j);
    toylc_eig3(H, ev, V);
    out[0] = pt.J0;
    out[1] = pt.dJ0;
    out[2] = dot(pt.g, w->eu);
    out[3] = dot(pt.g, w->ev);
    out[4] = dot(pt.g, w->en);
    out[5] = norm3(pt.g);
    memcpy(out + 6, ev, sizeof ev);
    out[9] = dot(pt.j, w->eu);
    out[10] = dot(pt.j, w->ev);
    out[11] = dot(pt.j, w->en);
    out[12] = pt.divj;
    out[13] = pt.source;
    out[14] = pt.rhoL;
    out[15] = pt.GL;
    out[16] = pt.KL;
    out[17] = pt.J0t;
    out[18] = r[0];
    out[19] = r[1];
    out[20] = r[2];
    out[21] = st;
    return 22;
}

/* ---------------------------------------------------------------- streamlines in the plane */
/* the field's two components in the plane (0: grad J0, 1: j), normalised; returns its length, or -1 */
static double plane_field(const tw_slot *w, int field, double u, double v, double f[2])
{
    double r[3];
    tw_from_plane(w, u, v, 0.0, r);
    toylc_point pt;
    if (toylc_eval(&w->s, r, field == 0 ? 1 : 0, &pt) != TOYLC_OK) return -1.0;
    const double *g = field == 0 ? pt.g : pt.j;
    double a = dot(g, w->eu), b = dot(g, w->ev), n = sqrt(a * a + b * b);
    if (!(n > 0.0) || !isfinite(n)) return -1.0;
    f[0] = a / n;
    f[1] = b / n;
    return n / (pt.J0 > 0.0 ? pt.J0 : 1.0);
}

#define TW_OCC 160
#define TW_LINE 600

/* evenly spaced streamlines: for each line, its number of points and the points (u, v); a zero ends the list */
int tw_streams(const tw_slot *w, int field, double umin, double umax, double vmin, double vmax, double sep, double *out,
               int cap)
{
    static int16_t occupied[TW_OCC * TW_OCC];
    static double line[2 * (2 * TW_LINE + 1)];
    if (!w->built || !(sep > 0.0)) return 0;
    int nu = (int)ceil((umax - umin) / sep), nv = (int)ceil((vmax - vmin) / sep);
    if (nu < 1 || nv < 1 || nu > TW_OCC || nv > TW_OCC) return 0;
    memset(occupied, 0, sizeof occupied);
    int used = 0, id = 0;
    const double h = 0.35 * sep;
    for (int cell = 0; cell < nu * nv; ++cell) {
        int ci = cell % nu, cj = cell / nu;
        if (occupied[cj * TW_OCC + ci]) continue;
        ++id;
        double seed[2] = {umin + (ci + 0.5) * sep, vmin + (cj + 0.5) * sep};
        int count[2] = {0, 0};
        static double side[2][2 * TW_LINE];
        for (int dir = 0; dir < 2; ++dir) {
            double x = seed[0], y = seed[1], sgn = dir ? -1.0 : 1.0;
            for (int k = 0; k < TW_LINE; ++k) {
                double f1[2], f2[2];
                if (plane_field(w, field, x, y, f1) < 1e-9) break;
                if (plane_field(w, field, x + 0.5 * sgn * h * f1[0], y + 0.5 * sgn * h * f1[1], f2) < 1e-9) break;
                double nx = x + sgn * h * f2[0], ny = y + sgn * h * f2[1];
                if (nx < umin || nx > umax || ny < vmin || ny > vmax) break;
                if (field == 0) {
                    int near = 0;
                    for (int c = 0; c < w->ncp; ++c) {
                        if (w->cp[c].signature != -3) continue;
                        double q[3];
                        tw_to_plane(w, w->cp[c].x, q);
                        if ((nx - q[0]) * (nx - q[0]) + (ny - q[1]) * (ny - q[1]) + q[2] * q[2] < 0.0025) near = 1;
                    }
                    if (near) break;
                }
                int i = (int)((nx - umin) / sep), j = (int)((ny - vmin) / sep);
                if (i >= nu) i = nu - 1;
                if (j >= nv) j = nv - 1;
                int16_t o = occupied[j * TW_OCC + i];
                if (o && o != id) break;
                occupied[j * TW_OCC + i] = (int16_t)id;
                x = nx;
                y = ny;
                side[dir][2 * count[dir]] = x;
                side[dir][2 * count[dir] + 1] = y;
                ++count[dir];
                /* a closed streamline (current loops): stop on returning to the seed */
                if (k > 8 && (x - seed[0]) * (x - seed[0]) + (y - seed[1]) * (y - seed[1]) < 0.5 * h * h) break;
            }
        }
        occupied[cj * TW_OCC + ci] = (int16_t)id;
        int n = 0;
        for (int k = count[1] - 1; k >= 0; --k, ++n) {
            line[2 * n] = side[1][2 * k];
            line[2 * n + 1] = side[1][2 * k + 1];
        }
        line[2 * n] = seed[0];
        line[2 * n + 1] = seed[1];
        ++n;
        for (int k = 0; k < count[0]; ++k, ++n) {
            line[2 * n] = side[0][2 * k];
            line[2 * n + 1] = side[0][2 * k + 1];
        }
        if (n < 4) continue;
        if (used + 2 * n + 2 > cap) break;
        out[used++] = n;
        memcpy(out + used, line, (size_t)(2 * n) * sizeof(double));
        used += 2 * n;
    }
    out[used++] = 0.0;
    return used;
}
