/*
 * qtaim_wfx.c — Keith 1..84 Primitive Mapping, .wfn, Free-Form Wide-WFN,
 *               QTAIM-WFX-3.0 / PGA-WFX-2.0 Reader & Writer, <EDF>, and
 *               Automatic Analytic Overlap Orthonormality / Permutation Guard
 *
 * Implements CONVENTIONS.md Section 4 in pure ISO C17 (zero VLAs, zero globals).
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

#include <errno.h>

int32_t qtaim_keith_type_to_lxyz(int32_t ptype, int32_t *lxyz_out3)
{
    static const int32_t tab35[35][3] = {
        /* 1: s */
        {0, 0, 0},
        /* 2..4: p */
        {1, 0, 0}, {0, 1, 0}, {0, 0, 1},
        /* 5..10: d (axis-first) */
        {2, 0, 0}, {0, 2, 0}, {0, 0, 2}, {1, 1, 0}, {1, 0, 1}, {0, 1, 1},
        /* 11..20: f (axis-first) */
        {3, 0, 0}, {0, 3, 0}, {0, 0, 3},
        {2, 1, 0}, {2, 0, 1}, {0, 2, 1},
        {1, 2, 0}, {1, 0, 2}, {0, 1, 2},
        {1, 1, 1},
        /* 21..35: g (axis-first) */
        {4, 0, 0}, {0, 4, 0}, {0, 0, 4},
        {3, 1, 0}, {3, 0, 1}, {1, 3, 0}, {0, 3, 1}, {1, 0, 3}, {0, 1, 3},
        {2, 2, 0}, {2, 0, 2}, {0, 2, 2},
        {2, 1, 1}, {1, 2, 1}, {1, 1, 2}
    };

    if (!lxyz_out3 || ptype < 1) {
        return QTAIM_ERR_RANGE;
    }
    if (ptype <= 35) {
        lxyz_out3[0] = tab35[ptype - 1][0];
        lxyz_out3[1] = tab35[ptype - 1][1];
        lxyz_out3[2] = tab35[ptype - 1][2];
        return QTAIM_OK;
    }
    /* Keith reverse-lexicographic h (36..56, L=5) and i (57..84, L=6) */
    if (ptype <= 56) {
        int32_t rem = ptype - 36;
        for (int32_t lx = 0; lx <= 5; ++lx) {
            int32_t row_len = 6 - lx;
            if (rem < row_len) {
                lxyz_out3[0] = lx;
                lxyz_out3[1] = rem;
                lxyz_out3[2] = 5 - lx - rem;
                return QTAIM_OK;
            }
            rem -= row_len;
        }
    }
    if (ptype <= 84) {
        int32_t rem = ptype - 57;
        for (int32_t lx = 0; lx <= 6; ++lx) {
            int32_t row_len = 7 - lx;
            if (rem < row_len) {
                lxyz_out3[0] = lx;
                lxyz_out3[1] = rem;
                lxyz_out3[2] = 6 - lx - rem;
                return QTAIM_OK;
            }
            rem -= row_len;
        }
    }
    return QTAIM_ERR_RANGE;
}

int32_t qtaim_lxyz_to_keith_type(int32_t lx, int32_t ly, int32_t lz)
{
    if (lx < 0 || ly < 0 || lz < 0) {
        return QTAIM_ERR_RANGE;
    }
    int32_t ltot = lx + ly + lz;
    if (ltot <= 4) {
        for (int32_t t = 1; t <= 35; ++t) {
            int32_t e[3];
            qtaim_keith_type_to_lxyz(t, e);
            if (e[0] == lx && e[1] == ly && e[2] == lz) {
                return t;
            }
        }
        return QTAIM_ERR_RANGE;
    }
    if (ltot == 5) {
        return 36 + (lx * (13 - lx)) / 2 + ly;
    }
    if (ltot == 6) {
        return 57 + (lx * (15 - lx)) / 2 + ly;
    }
    return 1 + (ltot * (ltot + 1) * (ltot + 2)) / 6 + (lx * (2 * ltot + 3 - lx)) / 2 + ly;
}

int32_t qtaim_wfn_set_edf_primitives(
    qtaim_wfn *wfn,
    int32_t n_edf,
    const int32_t *edf_atom,
    const int32_t *edf_type,
    const double *edf_exp,
    const double *edf_coeff)
{
    if (!wfn || n_edf < 0 || (n_edf > 0 && (!edf_atom || !edf_type || !edf_exp || !edf_coeff))) {
        return QTAIM_ERR_ARG;
    }
    if (n_edf > 0 && (!qtaim_alphas_ok(edf_exp, (size_t)n_edf) || !qtaim_all_finite(edf_coeff, (size_t)n_edf))) {
        return QTAIM_ERR_ARG; /* the primitives already attached stay */
    }
    free(wfn->edf_terms);
    wfn->edf_terms = NULL;
    wfn->n_edf = 0;
    if (n_edf == 0) {
        qtaim_wfn_detect_mirror_planes(wfn);
        return QTAIM_OK;
    }
    qtaim_edf_term *et = (qtaim_edf_term *)calloc((size_t)n_edf, sizeof(qtaim_edf_term));
    if (!et) return QTAIM_ERR_NOMEM;
    for (int32_t k = 0; k < n_edf; ++k) {
        int32_t a = edf_atom[k];
        if (a < 0 || a >= wfn->n_atoms) {
            free(et);
            return QTAIM_ERR_RANGE;
        }
        if (qtaim_keith_type_to_lxyz(edf_type[k], et[k].exp_xyz) != QTAIM_OK) {
            free(et);
            return QTAIM_ERR_PARSE;
        }
        et[k].center[0] = wfn->atom_xyz[3 * a + 0];
        et[k].center[1] = wfn->atom_xyz[3 * a + 1];
        et[k].center[2] = wfn->atom_xyz[3 * a + 2];
        et[k].alpha = edf_exp[k];
        et[k].coeff = edf_coeff[k];
    }
    wfn->edf_terms = et;
    wfn->n_edf = n_edf;
    qtaim_wfn_detect_mirror_planes(wfn);
    return QTAIM_OK;
}

/* Parse Fortran D/d exponent floats cleanly alongside standard C E/e floats */
static double qtaim_strtod_fortran(const char *s, char **endptr)
{
    while (*s && isspace((unsigned char)*s)) ++s;
    char tmp[64];
    size_t k = 0;
    while (s[k] && !isspace((unsigned char)s[k]) && s[k] != '<' && k < 62) {
        char c = s[k];
        if (c == 'D' || c == 'd') c = 'E';
        tmp[k] = c;
        ++k;
    }
    tmp[k] = '\0';
    if (k == 0) {
        if (endptr) *endptr = (char *)s;
        return 0.0;
    }
    char *loc_end = NULL;
    double val = strtod(tmp, &loc_end);
    if (endptr) {
        *endptr = (char *)(s + (loc_end - tmp));
    }
    return val;
}

static const char *qtaim_find_xml_tag(const char *buf, const char *tag)
{
    const char *p = strstr(buf, tag);
    if (!p) return NULL;
    const char *gt = strchr(p, '>');
    return gt ? (gt + 1) : NULL;
}

#define QTAIM_DET_ORTHO_TOL 1e-3 /* beyond this the orbitals do not form the determinant their occupations claim */

/* Exactly n finite reals from *pp; fixed-column files may write a sign against the previous number */
static int qtaim_read_reals(const char **pp, size_t n, double *out)
{
    const char *p = *pp;
    for (size_t i = 0; i < n; ++i) {
        while (*p && isspace((unsigned char)*p)) ++p;
        if (!*p || *p == '<') return 0;
        char *e = NULL;
        double v = qtaim_strtod_fortran(p, &e);
        if (e == p || !isfinite(v) || (*e && !isspace((unsigned char)*e) && *e != '<' && *e != '+' && *e != '-')) {
            return 0;
        }
        out[i] = v;
        p = e;
    }
    *pp = p;
    return 1;
}

static int qtaim_read_ints(const char **pp, size_t n, int32_t *out)
{
    const char *p = *pp;
    for (size_t i = 0; i < n; ++i) {
        while (*p && isspace((unsigned char)*p)) ++p;
        char *e = NULL;
        long v = strtol(p, &e, 10);
        if (e == p || (*e && !isspace((unsigned char)*e) && *e != '<') || v < -2000000000L || v > 2000000000L) return 0;
        out[i] = (int32_t)v;
        p = e;
    }
    *pp = p;
    return 1;
}

/* Skip white space and consume the literal text; 0 if something else comes next */
static int qtaim_expect(const char **pp, const char *text)
{
    const char *p = *pp;
    size_t n = strlen(text);
    while (*p && isspace((unsigned char)*p)) ++p;
    if (strncmp(p, text, n) != 0) return 0;
    *pp = p + n;
    return 1;
}

/* <name> followed by exactly n values and </name> */
static int qtaim_block_reals(const char *buf, const char *open, const char *close, size_t n, double *out)
{
    const char *p = qtaim_find_xml_tag(buf, open);
    return p && qtaim_read_reals(&p, n, out) && qtaim_expect(&p, close);
}

static int qtaim_block_ints(const char *buf, const char *open, const char *close, size_t n, int32_t *out)
{
    const char *p = qtaim_find_xml_tag(buf, open);
    return p && qtaim_read_ints(&p, n, out) && qtaim_expect(&p, close);
}

#define QTAIM_WFX_PI 3.14159265358979323846
#define QTAIM_FS_PER_AU 0.024188843265857

typedef struct qtaim_em_target {
    double *efield;
    double *bfield;
    double *gauge_origin;
    int32_t *has_gauge_origin;
    double *vec_potential;
    int32_t *has_vec_potential;
    int32_t *london_giao;
    double *time_au;
    int32_t *time_step_index;
    int32_t *has_ext_field_frame;
    int32_t *n_pulse_modes;
    qtaim_em_pulse_mode **pulse_modes;
    int32_t *n_freq1;
    void **freq1_blocks;
    int32_t *n_freq2;
    void **freq2_blocks;
    double **nuclear_vel;
    int32_t n_atoms;
} qtaim_em_target;

QTAIM_INTERNAL void qtaim_freq_rdm_blocks_free(void *blocks_vp, int32_t count)
{
    if (!blocks_vp) return;
    qtaim_freq_rdm_block *blocks = (qtaim_freq_rdm_block *)blocks_vp;
    for (int32_t i = 0; i < count; ++i) {
        free(blocks[i].re);
        free(blocks[i].im);
    }
    free(blocks);
}

static int qtaim_wfx_repeated_blocks_closed(const char *buf, const char *name)
{
    char open[96], close[96];
    if (snprintf(open, sizeof(open), "<%s>", name) >= (int)sizeof(open) ||
        snprintf(close, sizeof(close), "</%s>", name) >= (int)sizeof(close)) return 0;
    size_t open_len = strlen(open), close_len = strlen(close);
    const char *p = buf;
    while ((p = strstr(p, open)) != NULL) {
        const char *after_open = p + open_len;
        const char *c = strstr(after_open, close);
        if (!c) return 0;
        const char *next_o = strstr(after_open, open);
        if (next_o && next_o < c) return 0;
        p = c + close_len;
    }
    return 1;
}

/* Every block the loader looks at must be closed where it is opened; the extended formats also end with a marker */
static int qtaim_wfx_is_complete(const char *buf)
{
    static const char *const names[] = {
        "Number of Nuclei", "Number of Primitives", "Number of Occupied Molecular Orbitals", "Number of Electrons",
        "Nuclear Charges", "Nuclear Cartesian Coordinates", "Primitive Centers", "Primitive Types",
        "Primitive Exponents", "Molecular Orbital Occupation Numbers", "Molecular Orbital Spin Types",
        "Molecular Orbital Primitive Coefficients", "Molecular Orbital Primitive Coefficients Imag",
        "Primitive Exponents Lx Ly Lz", "Extended MO Count",
        "Extended MO Primitive Coefficients", "State Specific 1-RDMs", "Active 2-RDMs",
        "External Electromagnetic Fields", "External Field", "Field Gauge Origin",
        "External Vector Potential", "London GIAO Flag",
        "Frequency Dependent Electromagnetic Fields", "Frequency Response 1-RDMs", "Frequency Response 2-RDMs",
        "Time-Dependent Wavefunction Frames", "Number of Frames", "Time", "Time Step Index", "Time Units",
        "Nuclear Velocities",
        "Number of EDF Primitives", "EDF Primitive Centers",
        "EDF Primitive Types", "EDF Primitive Exponents", "EDF Primitive Coefficients",
        "Relativistic 4c and X2C Spinor Blocks", "Relativistic Hamiltonian", "Quaternion Kramers Spinor Basis",
        "Kramers State Specific Spinor 1-RDMs", "Kramers State Specific Active 2-RDMs",
        "Active Spinor Map", "QTAIM Pair Density Unavailable"};
    static const char *const rep_names[] = {
        "Frame", "EM Mode", "FRDM1 Block", "FRDM2 Block", "KRDM Block", "K2RDM Block",
        "RDM Block", "2RDM Block", "Real Part", "Imag Part"};
    char open[96], close[96];
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); ++i) {
        if (snprintf(open, sizeof(open), "<%s>", names[i]) >= (int)sizeof(open) ||
            snprintf(close, sizeof(close), "</%s>", names[i]) >= (int)sizeof(close)) return 0;
        const char *p = strstr(buf, open);
        if (p && !strstr(p, close)) return 0;
    }
    for (size_t i = 0; i < sizeof(rep_names) / sizeof(rep_names[0]); ++i) {
        if (!qtaim_wfx_repeated_blocks_closed(buf, rep_names[i])) return 0;
    }
    if ((strstr(buf, "<QTAIM Extended WFX Version>") || strstr(buf, "<PGA Extended WFX Version>")) &&
        !strstr(buf, "<End of WFX File>")) {
        return 0;
    }
    return 1;
}

/* Counts that the file could hold and that keep the matrix sizes in range */
static int qtaim_counts_ok(int32_t n_atoms, int32_t n_prims, int32_t n_mo, size_t len)
{
    return n_atoms > 0 && n_prims > 0 && n_mo > 0 && (size_t)n_atoms <= len && (size_t)n_prims <= len &&
           (size_t)n_mo <= len && n_prims <= 46340 && (uint64_t)n_mo * (uint64_t)n_prims <= (uint64_t)len;
}

/* Analytic MO overlap check max_{p,q} |(C S C^T)_{pq} - delta_{pq}| + third-party f/g permutation repair */
static double qtaim_check_mo_orthonormality(const qtaim_wfn *wfn)
{
    int32_t nao = wfn->nao;
    int32_t nmo = wfn->n_no;
    double *S = (double *)calloc((size_t)(nao * nao), sizeof(double));
    if (!S) return 0.0;
    if (qtaim_md_int1e(wfn, S, NULL, NULL) != QTAIM_OK) {
        free(S);
        return 0.0;
    }
    double max_err = 0.0;
    for (int32_t p = 0; p < nmo; ++p) {
        const double *cp = wfn->no_C + (size_t)p * (size_t)nao;
        const double *cp_im = wfn->mo_C_im ? wfn->mo_C_im + (size_t)p * (size_t)nao : NULL;
        for (int32_t q = 0; q <= p; ++q) {
            const double *cq = wfn->no_C + (size_t)q * (size_t)nao;
            const double *cq_im = wfn->mo_C_im ? wfn->mo_C_im + (size_t)q * (size_t)nao : NULL;
            double ov = 0.0, ov_im = 0.0;
            for (int32_t mu = 0; mu < nao; ++mu) {
                double row_s = 0.0, row_s_im = 0.0;
                const double *s_row = S + (size_t)mu * (size_t)nao;
                for (int32_t nu = 0; nu < nao; ++nu) {
                    row_s += s_row[nu] * cq[nu];
                    if (cq_im) row_s_im += s_row[nu] * cq_im[nu];
                }
                ov += cp[mu] * row_s;
                if (cp_im && cq_im) {
                    ov += cp_im[mu] * row_s_im;
                    ov_im += cp[mu] * row_s_im - cp_im[mu] * row_s;
                }
            }
            /* Note: for fractional natural orbitals, <phi_p | phi_q> = delta_{pq} (unit-norm orbitals) */
            if (wfn->no_spin && wfn->no_spin[p] != QTAIM_SPIN_ANY && wfn->no_spin[q] != QTAIM_SPIN_ANY &&
                wfn->no_spin[p] != wfn->no_spin[q]) {
                continue; /* alpha and beta spatial orbitals need not be orthogonal */
            }
            double target = (p == q) ? 1.0 : 0.0;
            double err = cp_im ? hypot(ov - target, ov_im) : fabs(ov - target);
            if (err > max_err) max_err = err;
        }
    }
    free(S);
    return max_err;
}

/* Attempt lexicographic f-shell (10-component) or d-shell (6-component) permutation repair if ortho_err > 1e-6 */
static int32_t qtaim_try_third_party_shell_repair(qtaim_wfn *wfn, double *ortho_err_inout)
{
    if (*ortho_err_inout <= 1e-6) {
        return 0;
    }
    /* Lexicographic f-shell order (xxx, xxy, xxz, xyy, xyz, xzz, yyy, yyz, yzz, zzz) mapped to Keith 11..20 */
    static const int32_t lex_f_exps[10][3] = {
        {3,0,0}, {2,1,0}, {2,0,1}, {1,2,0}, {1,1,1}, {1,0,2}, {0,3,0}, {0,2,1}, {0,1,2}, {0,0,3}
    };
    static const int32_t lex_d_exps[6][3] = {
        {2,0,0}, {1,1,0}, {1,0,1}, {0,2,0}, {0,1,1}, {0,0,2}
    };

    int32_t nao = wfn->nao;
    qtaim_prim_term *backup = (qtaim_prim_term *)malloc((size_t)nao * sizeof(qtaim_prim_term));
    if (!backup) return 0;
    memcpy(backup, wfn->terms, (size_t)nao * sizeof(qtaim_prim_term));

    int changed = 0;
    for (int32_t i = 0; i < nao; ) {
        int lsum = wfn->terms[i].exp_xyz[0] + wfn->terms[i].exp_xyz[1] + wfn->terms[i].exp_xyz[2];
        if (lsum == 3 && i + 10 <= nao) {
            int same_sh = 1;
            for (int k = 1; k < 10; ++k) {
                if (fabs(wfn->terms[i + k].alpha - wfn->terms[i].alpha) > 1e-12) { same_sh = 0; break; }
            }
            if (same_sh) {
                for (int k = 0; k < 10; ++k) {
                    wfn->terms[i + k].exp_xyz[0] = lex_f_exps[k][0];
                    wfn->terms[i + k].exp_xyz[1] = lex_f_exps[k][1];
                    wfn->terms[i + k].exp_xyz[2] = lex_f_exps[k][2];
                }
                changed = 1;
                i += 10;
                continue;
            }
        } else if (lsum == 2 && i + 6 <= nao) {
            int same_sh = 1;
            for (int k = 1; k < 6; ++k) {
                if (fabs(wfn->terms[i + k].alpha - wfn->terms[i].alpha) > 1e-12) { same_sh = 0; break; }
            }
            if (same_sh) {
                for (int k = 0; k < 6; ++k) {
                    wfn->terms[i + k].exp_xyz[0] = lex_d_exps[k][0];
                    wfn->terms[i + k].exp_xyz[1] = lex_d_exps[k][1];
                    wfn->terms[i + k].exp_xyz[2] = lex_d_exps[k][2];
                }
                changed = 1;
                i += 6;
                continue;
            }
        }
        ++i;
    }

    if (changed) {
        double new_err = qtaim_check_mo_orthonormality(wfn);
        if (new_err < 0.1 * (*ortho_err_inout) && new_err < 1e-8) {
            *ortho_err_inout = new_err;
            qtaim_wfn_rebuild_hermite(wfn);
            free(backup);
            return 1;
        }
        memcpy(wfn->terms, backup, (size_t)nao * sizeof(qtaim_prim_term));
    }
    free(backup);
    return 0;
}

static qtaim_wfn *qtaim_finalize_raw_prim_wfn(
    int32_t n_atoms,
    double *Z,
    double *xyz,
    int32_t n_prims,
    const int32_t *p_ctr,
    const int32_t *p_typ,
    const int32_t *p_lxyz_explicit, /* nullable [3 * n_prims] */
    const double *p_exp,
    int32_t n_mo,
    double *occ,
    double *mo_C,
    double *mo_C_im, /* nullable [n_mo * n_prims]; owned by the handle */
    const double *rdm1_mo_override, /* nullable [n_mo * n_mo] */
    int32_t check_unit_mos,
    uint8_t *mo_spin, /* nullable [n_mo], QTAIM_SPIN_*; owned by the handle */
    double *ortho_err_out,
    int32_t *perm_repaired_out,
    int32_t *status_out)
{
    qtaim_wfn *wfn = (qtaim_wfn *)calloc(1, sizeof(qtaim_wfn));
    if (!wfn) {
        free(mo_C_im);
        free(mo_spin);
        if (status_out) *status_out = QTAIM_ERR_NOMEM;
        return NULL;
    }
    wfn->no_spin = mo_spin;
    wfn->mo_C_im = mo_C_im;
    wfn->pair_unavailable = 1; /* until a setter delivers a pair density */
    wfn->n_atoms = n_atoms;
    wfn->cart = 1;
    wfn->nao = n_prims;
    wfn->n_no = n_mo;
    wfn->atomic_Z = Z;
    wfn->atom_xyz = xyz;
    wfn->no_occ = occ;
    wfn->no_C = mo_C;
    wfn->c_light = QTAIM_C_AU;
    wfn->ao_term_off = (int32_t *)malloc((size_t)(n_prims + 1) * sizeof(int32_t));
    wfn->terms = (qtaim_prim_term *)calloc((size_t)n_prims, sizeof(qtaim_prim_term));
    wfn->dm1_ao = (double *)calloc((size_t)(n_prims * n_prims), sizeof(double));
    if (!wfn->ao_term_off || !wfn->terms || !wfn->dm1_ao) {
        qtaim_wfn_destroy(wfn);
        if (status_out) *status_out = QTAIM_ERR_NOMEM;
        return NULL;
    }

    for (int32_t ip = 0; ip < n_prims; ++ip) {
        wfn->ao_term_off[ip] = ip;
        int32_t a = p_ctr[ip];
        if (a < 0 || a >= n_atoms) {
            qtaim_wfn_destroy(wfn);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return NULL;
        }
        wfn->terms[ip].center[0] = xyz[3 * a + 0];
        wfn->terms[ip].center[1] = xyz[3 * a + 1];
        wfn->terms[ip].center[2] = xyz[3 * a + 2];
        wfn->terms[ip].alpha = p_exp[ip];
        wfn->terms[ip].weight = 1.0;
        if (p_lxyz_explicit) {
            const int32_t *l = p_lxyz_explicit + 3 * ip;
            int32_t bad = (l[0] < 0 || l[1] < 0 || l[2] < 0) ? QTAIM_ERR_ARG
                          : (l[0] > QTAIM_MAX_PRIM_L || l[1] > QTAIM_MAX_PRIM_L || l[2] > QTAIM_MAX_PRIM_L ||
                             l[0] + l[1] + l[2] > QTAIM_MAX_PRIM_L) ? QTAIM_ERR_UNSUPPORTED : QTAIM_OK;
            if (bad != QTAIM_OK) {
                qtaim_wfn_destroy(wfn);
                if (status_out) *status_out = bad;
                return NULL;
            }
            wfn->terms[ip].exp_xyz[0] = p_lxyz_explicit[3 * ip + 0];
            wfn->terms[ip].exp_xyz[1] = p_lxyz_explicit[3 * ip + 1];
            wfn->terms[ip].exp_xyz[2] = p_lxyz_explicit[3 * ip + 2];
        } else if (qtaim_keith_type_to_lxyz(p_typ[ip], wfn->terms[ip].exp_xyz) != QTAIM_OK) {
            qtaim_wfn_destroy(wfn);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return NULL;
        }
    }
    wfn->ao_term_off[n_prims] = n_prims;

    /* If an explicit non-diagonal 1-RDM (<State Specific 1-RDMs> ZVEC_RELAXED / CI_UNRELAXED) was supplied,
     * diagonalize it via qtaim_dsyev to obtain exact natural orbitals & occupations! */
    if (rdm1_mo_override) {
        double *ev = (double *)calloc((size_t)n_mo, sizeof(double));
        double *U  = (double *)calloc((size_t)(n_mo * n_mo), sizeof(double));
        double *C_new = (double *)calloc((size_t)(n_mo * n_prims), sizeof(double));
        double *C_im_new = mo_C_im ? (double *)calloc((size_t)(n_mo * n_prims), sizeof(double)) : NULL;
        if (ev && U && C_new && (!mo_C_im || C_im_new) && qtaim_dsyev(n_mo, rdm1_mo_override, ev, U) == QTAIM_OK) {
            for (int32_t j = 0; j < n_mo; ++j) {
                int32_t src = n_mo - 1 - j;
                occ[j] = ev[src];
                for (int32_t ip = 0; ip < n_prims; ++ip) {
                    double acc = 0.0, acc_im = 0.0;
                    for (int32_t p = 0; p < n_mo; ++p) {
                        acc += U[p * n_mo + src] * mo_C[p * n_prims + ip];
                        if (mo_C_im) acc_im += U[p * n_mo + src] * mo_C_im[p * n_prims + ip];
                    }
                    C_new[j * n_prims + ip] = acc;
                    if (C_im_new) C_im_new[j * n_prims + ip] = acc_im;
                }
            }
            memcpy(mo_C, C_new, (size_t)(n_mo * n_prims) * sizeof(double));
            if (mo_C_im && C_im_new) memcpy(mo_C_im, C_im_new, (size_t)(n_mo * n_prims) * sizeof(double));
        } else {
            int32_t rc = (ev && U && C_new && (!mo_C_im || C_im_new)) ? QTAIM_ERR_CONVERGE : QTAIM_ERR_NOMEM;
            free(ev); free(U); free(C_new); free(C_im_new);
            qtaim_wfn_destroy(wfn);
            if (status_out) *status_out = rc;
            return NULL;
        }
        free(ev); free(U); free(C_new); free(C_im_new);
    }

    double nelec = 0.0;
    for (int32_t im = 0; im < n_mo; ++im) nelec += occ[im];
    wfn->nelec = nelec;

    /* no occupied orbital may use a primitive above the bound of the density code */
    for (int32_t im = 0; im < n_mo; ++im) {
        if (occ[im] != 0.0 &&
            (qtaim_vector_above_density_l(wfn, mo_C + (size_t)im * n_prims) ||
             (mo_C_im && qtaim_vector_above_density_l(wfn, mo_C_im + (size_t)im * n_prims)))) {
            qtaim_wfn_destroy(wfn);
            if (status_out) *status_out = QTAIM_ERR_UNSUPPORTED;
            return NULL;
        }
    }

    double o_err = 0.0;
    int32_t repaired = 0;
    if (check_unit_mos) {
        o_err = qtaim_check_mo_orthonormality(wfn);
        repaired = qtaim_try_third_party_shell_repair(wfn, &o_err);
    }
    if (ortho_err_out) *ortho_err_out = o_err;
    if (perm_repaired_out) *perm_repaired_out = repaired;

    for (int32_t mu = 0; mu < n_prims; ++mu) {
        for (int32_t nu = 0; nu < n_prims; ++nu) {
            double s = 0.0;
            for (int32_t im = 0; im < n_mo; ++im) {
                s += occ[im] * mo_C[(size_t)im * n_prims + mu] * mo_C[(size_t)im * n_prims + nu];
                if (mo_C_im) {
                    s += occ[im] * mo_C_im[(size_t)im * n_prims + mu] * mo_C_im[(size_t)im * n_prims + nu];
                }
            }
            wfn->dm1_ao[(size_t)mu * n_prims + nu] = s;
        }
    }

    /* a setter that fails (no determinant, or no memory for the modes) leaves the handle unavailable */
    if (fabs(nelec - 1.0) < 1e-10) {
        (void)qtaim_wfn_set_1e_exact_cumulant(wfn);
    } else if (check_unit_mos && o_err <= QTAIM_DET_ORTHO_TOL) {
        (void)qtaim_wfn_set_rhf_exchange_cumulant(wfn);
    } else {
        /* spinor channel rows, or orbitals that cannot form a determinant */
        wfn->no_exchange = 1;
        qtaim_wfn_mark_pair_unavailable(wfn);
    }
    if (status_out) *status_out = QTAIM_OK;
    return wfn;
}

/* Small-component blocks of either spinor tag family (PGA-WFX-2.0 from DIRAC, or the unspaced older names) */
static int qtaim_wfx_has_small_component(const char *buf)
{
    const char *cnt = qtaim_find_xml_tag(buf, "<Small Component Primitive Count>");
    if (cnt && strtol(cnt, NULL, 10) > 0) return 1;
    return strstr(buf, "<Small Component Primitive Centers>") || strstr(buf, "<Small Spinor ") ||
           strstr(buf, "<Small Quaternion ") || strstr(buf, "<SmallQuaternion");
}

static int qtaim_wfx_is_spinor(const char *buf)
{
    return strstr(buf, "<Relativistic 4c and X2C Spinor Blocks>") || strstr(buf, "<Relativistic Hamiltonian>") ||
           strstr(buf, "<Kramers Spinor Quaternion Coefficients>") || strstr(buf, "<Quaternion Kramers Spinor Basis>");
}

/* First word of <Relativistic Hamiltonian>, in upper case; empty without the tag */
static void qtaim_wfx_hamiltonian(const char *buf, char *word, size_t cap)
{
    const char *h = qtaim_find_xml_tag(buf, "<Relativistic Hamiltonian>");
    size_t k = 0;
    while (h && *h && isspace((unsigned char)*h)) ++h;
    while (h && *h && !isspace((unsigned char)*h) && *h != '<' && k + 1 < cap) word[k++] = (char)toupper((unsigned char)*h++);
    word[k] = '\0';
}

/* Optional speed of light (second token) in <Relativistic Hamiltonian>; falls back to QTAIM_C_AU. */
static double qtaim_wfx_hamiltonian_c_light(const char *buf)
{
    const char *h = qtaim_find_xml_tag(buf, "<Relativistic Hamiltonian>");
    if (!h) return QTAIM_C_AU;
    while (*h && isspace((unsigned char)*h)) ++h;
    while (*h && !isspace((unsigned char)*h) && *h != '<') ++h;
    while (*h && isspace((unsigned char)*h)) ++h;
    if (*h && *h != '<') {
        errno = 0;
        char *end = NULL;
        double c = strtod(h, &end);
        if (end != h && errno != ERANGE && isfinite(c) && c > 0.0) return c;
    }
    return QTAIM_C_AU;
}

/* Four-component data, labelled or present. A 4C label without small-component functions still holds the large
 * component only; the older <Relativistic4cSpinorBlocks> family is four-component throughout. */
static int qtaim_wfx_is_four_component(const char *buf)
{
    char h[32];
    qtaim_wfx_hamiltonian(buf, h, sizeof(h));
    return qtaim_wfx_has_small_component(buf) || strstr(buf, "<Relativistic4cSpinorBlocks>") ||
           strncmp(h, "4C", 2) == 0 || strcmp(h, "SF-DYALL") == 0;
}

static int qtaim_wfx_is_spin_free(const char *buf)
{
    char h[32];
    qtaim_wfx_hamiltonian(buf, h, sizeof(h));
    return strcmp(h, "LEVY-LEBLOND") == 0 || strcmp(h, "LEVY_LEBLOND") == 0 || strcmp(h, "SF-X2C") == 0;
}

static int32_t qtaim_wfx_select_rdm(const char *section, int32_t want_state, int32_t want_kind,
                                    const char **data, int32_t *state, int32_t *kind)
{
    const char section_end[] = "</State Specific 1-RDMs>";
    const char block_open[] = "<RDM Block>";
    const char block_end[] = "</RDM Block>";
    const char *end = strstr(section, section_end);
    if (!end || (want_state && strstr(end + sizeof(section_end) - 1, "<State Specific 1-RDMs>"))) {
        return QTAIM_ERR_PARSE;
    }

    const char *open = strstr(section, block_open);
    while (open && open < end) {
        const char *header = open + sizeof(block_open) - 1;
        const char *close = strstr(header, block_end);
        const char *next = strstr(header, block_open);
        if (!close || close >= end || (next && next < close)) return QTAIM_ERR_PARSE;
        while (header < close && isspace((unsigned char)*header)) ++header;
        const char *line = strchr(header, '\n');
        if (!line || line >= close) return QTAIM_ERR_PARSE;

        char *number_end = NULL;
        errno = 0;
        long ordinal = strtol(header, &number_end, 10);
        if (number_end == header || number_end >= line || !isspace((unsigned char)*number_end) ||
            errno == ERANGE || ordinal < 1 || ordinal > INT32_MAX) return QTAIM_ERR_PARSE;
        const char *word = number_end;
        while (word < line && isspace((unsigned char)*word)) ++word;
        const char *word_end = word;
        while (word_end < line && !isspace((unsigned char)*word_end)) ++word_end;
        if (word == word_end) return QTAIM_ERR_PARSE;
        /* Explicit selection requires exactly "<ordinal> <kind>"; a plain load accepts further tokens, such as the
         * dimension, as version 1.10 did. */
        const char *rest = word_end;
        while (rest < line && isspace((unsigned char)*rest)) ++rest;
        if (want_state && rest != line) return QTAIM_ERR_PARSE;

        size_t len = (size_t)(word_end - word);
        int32_t found_kind = 0;
        if (len == sizeof("CI_UNRELAXED") - 1 && memcmp(word, "CI_UNRELAXED", len) == 0) {
            found_kind = QTAIM_WFX_CI_UNRELAXED;
        } else if (len == sizeof("ZVEC_RELAXED") - 1 && memcmp(word, "ZVEC_RELAXED", len) == 0) {
            found_kind = QTAIM_WFX_ZVEC_RELAXED;
        }
        if (want_state && !found_kind) return QTAIM_ERR_PARSE;

        if (want_state ? ordinal == want_state && found_kind == want_kind : found_kind > *kind) {
            if (want_state && *data) return QTAIM_ERR_PARSE;
            *data = line + 1;
            *state = (int32_t)ordinal;
            *kind = found_kind;
        }
        open = next;
    }
    return want_state && !*data ? QTAIM_ERR_UNSUPPORTED : QTAIM_OK;
}

static int qtaim_wfx_symmetric_rdm(const double *rdm, int32_t n_mo)
{
    for (int32_t row = 1; row < n_mo; ++row) {
        for (int32_t col = 0; col < row; ++col) {
            double a = rdm[(size_t)row * n_mo + col], b = rdm[(size_t)col * n_mo + row];
            if (fabs(a - b) > 1e-12 * fmax(1.0, fmax(fabs(a), fabs(b)))) return 0;
        }
    }
    return 1;
}

/* <Molecular Orbital Spin Types>, one line per listed orbital: "Alpha", "Beta" or "Alpha and Beta". Singly occupied
 * orbitals labelled with both spins take one spin only if the alpha and beta electron counts force it (all of them
 * parallel). Returns NULL when the file labels nothing; *bad is set if the block cannot be read. */
static uint8_t *qtaim_wfx_orbital_spins(const char *buf, int32_t n_mo, int32_t n_listed, const double *occ,
                                        int *bad)
{
    *bad = 0;
    uint8_t *spin = (uint8_t *)calloc((size_t)n_mo, sizeof(uint8_t));
    if (!spin) { *bad = 1; return NULL; }
    const char *s = qtaim_find_xml_tag(buf, "<Molecular Orbital Spin Types>");
    for (int32_t i = 0; s && i < n_listed && i < n_mo; ++i) {
        while (*s && isspace((unsigned char)*s)) ++s;
        if (*s == '<' || !*s) { *bad = 1; break; }
        const char *eol = strchr(s, '\n');
        size_t len = eol ? (size_t)(eol - s) : strlen(s);
        while (len > 0 && isspace((unsigned char)s[len - 1])) --len;
        if (len == 5 && strncmp(s, "Alpha", 5) == 0) spin[i] = QTAIM_SPIN_ALPHA;
        else if (len == 4 && strncmp(s, "Beta", 4) == 0) spin[i] = QTAIM_SPIN_BETA;
        else if (!(len == 14 && strncmp(s, "Alpha and Beta", 14) == 0)) { *bad = 1; break; }
        s = eol ? eol + 1 : s + len;
    }
    if (!*bad && s && n_listed <= n_mo && !qtaim_expect(&s, "</Molecular Orbital Spin Types>")) *bad = 1;

    const char *pa = qtaim_find_xml_tag(buf, "<Number of Alpha Electrons>");
    const char *pb = qtaim_find_xml_tag(buf, "<Number of Beta Electrons>");
    if (!*bad && pa && pb) {
        long left_a = strtol(pa, NULL, 10), left_b = strtol(pb, NULL, 10), n_open = 0;
        for (int32_t i = 0; i < n_mo; ++i) {
            int one = fabs(occ[i] - 1.0) <= QTAIM_OCC_TOL;
            int two = fabs(occ[i] - 2.0) <= QTAIM_OCC_TOL;
            if (two) { --left_a; --left_b; }
            else if (one && spin[i] == QTAIM_SPIN_ALPHA) --left_a;
            else if (one && spin[i] == QTAIM_SPIN_BETA) --left_b;
            else if (one) ++n_open;
        }
        int fill = 0;
        if (n_open > 0 && left_a == n_open && left_b == 0) fill = QTAIM_SPIN_ALPHA;
        if (n_open > 0 && left_b == n_open && left_a == 0) fill = QTAIM_SPIN_BETA;
        for (int32_t i = 0; fill && i < n_mo; ++i) {
            if (spin[i] == QTAIM_SPIN_ANY && fabs(occ[i] - 1.0) <= QTAIM_OCC_TOL) spin[i] = (uint8_t)fill;
        }
        /* orbitals of known spin and integer occupation must add up to the stated counts */
        long na = 0, nb = 0;
        int labelled = 0, decided = 1;
        for (int32_t i = 0; i < n_mo; ++i) {
            labelled |= spin[i] != QTAIM_SPIN_ANY;
            if (fabs(occ[i] - 2.0) <= QTAIM_OCC_TOL) { ++na; ++nb; }
            else if (fabs(occ[i] - 1.0) <= QTAIM_OCC_TOL && spin[i] == QTAIM_SPIN_ALPHA) ++na;
            else if (fabs(occ[i] - 1.0) <= QTAIM_OCC_TOL && spin[i] == QTAIM_SPIN_BETA) ++nb;
            else if (fabs(occ[i]) > QTAIM_OCC_TOL) decided = 0;
        }
        if (labelled && decided && (na != strtol(pa, NULL, 10) || nb != strtol(pb, NULL, 10))) *bad = 1;
    }
    for (int32_t i = 0; !*bad && i < n_mo; ++i) {
        if (spin[i] != QTAIM_SPIN_ANY) return spin;
    }
    free(spin);
    return NULL;
}

/* The <Active 2-RDMs> section: 1 if the handle now carries its pair density, or if it declares no active orbitals
 * (then the occupations speak for themselves); 0 if anything in it is missing, unreadable or inconsistent. */
static int qtaim_wfx_apply_active_2rdm(qtaim_wfn *wfn, const char *buf, const double *mo_C_orig,
                                       const double *rdm_override, int32_t wfx_state)
{
    const char *p = qtaim_find_xml_tag(buf, "<Active 2-RDMs>");
    int32_t n_act = -1, n_mo = wfn->n_no;
    if (!p || !mo_C_orig || !qtaim_read_ints(&p, 1, &n_act)) return 0;
    if (n_act == 0) return qtaim_expect(&p, "</Active 2-RDMs>");
    if (n_act < 0 || n_act > n_mo || n_act > 200) return 0;
    size_t na = (size_t)n_act, n4 = na * na * na * na;
    if (n4 > strlen(buf)) return 0;
    int32_t *act_idx = (int32_t *)calloc(na, sizeof(int32_t));
    int32_t *is_act  = (int32_t *)calloc((size_t)n_mo, sizeof(int32_t));
    int32_t *in_idx  = (int32_t *)calloc((size_t)n_mo, sizeof(int32_t));
    double  *d1_act  = (double *)calloc(na * na, sizeof(double));
    double  *p2_act  = (double *)calloc(n4, sizeof(double));
    int ok = act_idx && is_act && in_idx && d1_act && p2_act && qtaim_read_ints(&p, na, act_idx);
    for (int32_t u = 0; ok && u < n_act; ++u) {
        int32_t id = --act_idx[u];
        ok = id >= 0 && id < n_mo && !is_act[id];
        if (ok) is_act[id] = 1;
    }
    int32_t state = 0;
    ok = ok && qtaim_expect(&p, "<2RDM Block>") && qtaim_read_ints(&p, 1, &state) &&
         (!wfx_state || state == wfx_state) &&
         qtaim_read_reals(&p, n4, p2_act) && qtaim_expect(&p, "</2RDM Block>");
    /* every other orbital is doubly occupied or empty */
    int32_t n_inact = 0;
    for (int32_t im = 0; ok && im < n_mo; ++im) {
        if (is_act[im]) continue;
        double occ = rdm_override ? rdm_override[(size_t)im * n_mo + im] : wfn->no_occ[im];
        if (fabs(occ - 2.0) <= QTAIM_INACTIVE_TOL) in_idx[n_inact++] = im;
        else ok = fabs(occ) <= QTAIM_INACTIVE_TOL;
    }
    if (ok) {
        for (int32_t u = 0; u < n_act; ++u) {
            for (int32_t v = 0; v < n_act; ++v) {
                d1_act[u * n_act + v] = rdm_override ? rdm_override[(size_t)act_idx[u] * n_mo + act_idx[v]]
                                                     : ((u == v) ? wfn->no_occ[act_idx[u]] : 0.0);
            }
        }
        ok = qtaim_wfn_set_active_2rdm(wfn, n_inact, in_idx, n_act, act_idx, mo_C_orig, d1_act, p2_act) == QTAIM_OK;
    }
    free(act_idx); free(is_act); free(in_idx); free(d1_act); free(p2_act);
    return ok;
}

/* Parse classic fixed-column .wfn and arbitrary-width free-form Wide-WFN */
static qtaim_wfn *qtaim_parse_wfn_or_wide(
    const char *buf,
    int32_t *format_out,
    double *ortho_err_out,
    int32_t *perm_repaired_out,
    int32_t *status_out)
{
    int is_wide = (strncmp(buf, "WIDE WFN", 8) == 0 || strstr(buf, "WIDE_WFN") != NULL);
    const char *line2 = strchr(buf, '\n');
    if (!line2) {
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    ++line2;

    /* Extract the 3 header integers (n_mo, n_prims, n_atoms) cleanly from line 2 regardless of width! */
    int32_t hdr_ints[3] = {0, 0, 0};
    int n_hdr = 0;
    const char *p = line2;
    while (*p && *p != '\n' && n_hdr < 3) {
        if (isdigit((unsigned char)*p)) {
            char *endp = NULL;
            hdr_ints[n_hdr++] = (int32_t)strtol(p, &endp, 10);
            p = endp;
        } else {
            ++p;
        }
    }
    int32_t n_mo = hdr_ints[0], n_prims = hdr_ints[1], n_atoms = hdr_ints[2];
    if (!qtaim_counts_ok(n_atoms, n_prims, n_mo, strlen(buf))) {
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    if (n_prims > 999 || n_atoms > 999) is_wide = 1;
    if (format_out) *format_out = is_wide ? QTAIM_FMT_WIDE_WFN : QTAIM_FMT_WFN_CLASSIC;

    double  *Z     = (double *)calloc((size_t)n_atoms, sizeof(double));
    double  *xyz   = (double *)calloc((size_t)(n_atoms * 3), sizeof(double));
    int32_t *p_ctr = (int32_t *)calloc((size_t)n_prims, sizeof(int32_t));
    int32_t *p_typ = (int32_t *)calloc((size_t)n_prims, sizeof(int32_t));
    double  *p_exp = (double *)calloc((size_t)n_prims, sizeof(double));
    double  *occ   = (double *)calloc((size_t)n_mo, sizeof(double));
    double  *mo_C  = (double *)calloc((size_t)(n_mo * n_prims), sizeof(double));
    if (!Z || !xyz || !p_ctr || !p_typ || !p_exp || !occ || !mo_C) {
        free(Z); free(xyz); free(p_ctr); free(p_typ); free(p_exp); free(occ); free(mo_C);
        if (status_out) *status_out = QTAIM_ERR_NOMEM;
        return NULL;
    }

    const char *cur = strchr(line2, '\n');
    if (cur) ++cur;

    /* Read n_atoms nuclear coordinate + CHARGE lines */
    for (int32_t a = 0; a < n_atoms && cur; ++a) {
        const char *eol = strchr(cur, '\n');
        size_t len = eol ? (size_t)(eol - cur) : strlen(cur);
        char lbuf[512];
        if (len >= sizeof(lbuf)) len = sizeof(lbuf) - 1;
        memcpy(lbuf, cur, len);
        lbuf[len] = '\0';

        const char *lp = strchr(lbuf, ')');
        if (!lp) {
            /* Wide-WFN free-form atom line: Symbol Index X Y Z Charge */
            lp = lbuf;
            while (*lp && isspace((unsigned char)*lp)) ++lp;
            while (*lp && !isspace((unsigned char)*lp)) ++lp;
            char *ep = NULL;
            (void)strtol(lp, &ep, 10);
            xyz[3 * a + 0] = qtaim_strtod_fortran(ep, &ep);
            xyz[3 * a + 1] = qtaim_strtod_fortran(ep, &ep);
            xyz[3 * a + 2] = qtaim_strtod_fortran(ep, &ep);
            const char *chg = strstr(ep, "=");
            Z[a] = chg ? qtaim_strtod_fortran(chg + 1, &ep) : qtaim_strtod_fortran(ep, &ep);
        } else {
            char *ep = (char *)(lp + 1);
            xyz[3 * a + 0] = qtaim_strtod_fortran(ep, &ep);
            xyz[3 * a + 1] = qtaim_strtod_fortran(ep, &ep);
            xyz[3 * a + 2] = qtaim_strtod_fortran(ep, &ep);
            const char *chg = strstr(ep, "=");
            Z[a] = chg ? qtaim_strtod_fortran(chg + 1, &ep) : 1.0;
        }
        cur = eol ? (eol + 1) : NULL;
    }

    /* Read CENTRE ASSIGNMENTS (supports both 20I3 fixed-column and free-form Wide-WFN) */
    int32_t n_c_read = 0;
    while (cur && n_c_read < n_prims) {
        const char *eol = strchr(cur, '\n');
        if (strncmp(cur, "CENTRE ASSIGNMENTS", 18) == 0 || strncmp(cur, "CENTER ASSIGNMENTS", 18) == 0) {
            size_t len = eol ? (size_t)(eol - cur) : strlen(cur);
            const char *s = cur + (len > 20 ? 20 : len); /* a truncated line must not be read past its end */
            if (!is_wide) {
                /* Classic 20I3 fixed-width columns (handles touching 3-digit ints like 100101) */
                while (s < (eol ? eol : s + strlen(s)) && n_c_read < n_prims) {
                    if ((eol ? (size_t)(eol - s) : strlen(s)) < 3) break;
                    char f3[4] = {s[0], s[1], s[2], '\0'};
                    if (f3[0] != ' ' || f3[1] != ' ' || f3[2] != ' ') {
                        p_ctr[n_c_read++] = (int32_t)strtol(f3, NULL, 10) - 1;
                    }
                    s += 3;
                }
            } else {
                char *ep = (char *)s;
                while ((!eol || ep < eol) && n_c_read < n_prims) {
                    while (ep < eol && isspace((unsigned char)*ep)) ++ep;
                    if (eol && ep >= eol) break;
                    char *next = NULL;
                    long v = strtol(ep, &next, 10);
                    if (next == ep) break;
                    ep = next;
                    p_ctr[n_c_read++] = (int32_t)v - 1;
                }
            }
        }
        cur = eol ? (eol + 1) : NULL;
    }

    /* Read TYPE ASSIGNMENTS */
    int32_t n_t_read = 0;
    while (cur && n_t_read < n_prims) {
        const char *eol = strchr(cur, '\n');
        if (strncmp(cur, "TYPE ASSIGNMENTS", 16) == 0) {
            size_t len = eol ? (size_t)(eol - cur) : strlen(cur);
            const char *s = cur + (len > 20 ? 20 : len); /* a truncated line must not be read past its end */
            if (!is_wide) {
                while (s < (eol ? eol : s + strlen(s)) && n_t_read < n_prims) {
                    if ((eol ? (size_t)(eol - s) : strlen(s)) < 3) break;
                    char f3[4] = {s[0], s[1], s[2], '\0'};
                    if (f3[0] != ' ' || f3[1] != ' ' || f3[2] != ' ') {
                        p_typ[n_t_read++] = (int32_t)strtol(f3, NULL, 10);
                    }
                    s += 3;
                }
            } else {
                char *ep = (char *)s;
                while ((!eol || ep < eol) && n_t_read < n_prims) {
                    while (ep < eol && isspace((unsigned char)*ep)) ++ep;
                    if (eol && ep >= eol) break;
                    char *next = NULL;
                    long v = strtol(ep, &next, 10);
                    if (next == ep) break;
                    ep = next;
                    p_typ[n_t_read++] = (int32_t)v;
                }
            }
        }
        cur = eol ? (eol + 1) : NULL;
    }

    /* Read EXPONENTS */
    int32_t n_e_read = 0;
    while (cur && n_e_read < n_prims) {
        const char *eol = strchr(cur, '\n');
        const char *s = (strncmp(cur, "EXPONENTS", 9) == 0) ? (cur + 9) : cur;
        char *ep = (char *)s;
        while ((!eol || ep < eol) && n_e_read < n_prims) {
            while ((!eol || ep < eol) && isspace((unsigned char)*ep)) ++ep;
            if (eol && ep >= eol) break;
            char *next_ep = NULL;
            double val = qtaim_strtod_fortran(ep, &next_ep);
            if (next_ep == ep) break;
            p_exp[n_e_read++] = val;
            ep = next_ep;
        }
        cur = eol ? (eol + 1) : NULL;
    }

    /* Read n_mo MO blocks, each complete, then END DATA */
    int complete = n_c_read == n_prims && n_t_read == n_prims && n_e_read == n_prims && cur != NULL;
    complete = complete && qtaim_coords_ok(xyz, 3 * (size_t)n_atoms);
    for (int32_t ip = 0; ip < n_prims; ++ip) complete = complete && qtaim_alpha_ok(p_exp[ip]);
    for (int32_t im = 0; complete && im < n_mo; ++im) {
        while (*cur && isspace((unsigned char)*cur)) ++cur;
        const char *eol = strchr(cur, '\n');
        const char *occ_kw = strstr(cur, "OCC NO =");
        if (!occ_kw || (eol && occ_kw > eol)) occ_kw = strstr(cur, "OCC=");
        complete = eol && strncmp(cur, "MO", 2) == 0 && occ_kw && occ_kw < eol;
        if (!complete) break;
        const char *v = strchr(occ_kw, '=') + 1;
        complete = qtaim_read_reals(&v, 1, &occ[im]) && v <= eol;
        cur = eol + 1;
        complete = complete && qtaim_read_reals(&cur, (size_t)n_prims, mo_C + (size_t)im * n_prims);
        while (complete && (*cur == ' ' || *cur == '\t' || *cur == '\r')) ++cur;
        complete = complete && (*cur == '\n' || !*cur); /* no coefficients beyond the count */
    }
    complete = complete && qtaim_expect(&cur, "END DATA");
    if (!complete) {
        free(Z); free(xyz); free(p_ctr); free(p_typ); free(p_exp); free(occ); free(mo_C);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    int withheld = strstr(cur, "QTAIM PAIR_DENSITY UNAVAILABLE") != NULL;

    qtaim_wfn *wfn = qtaim_finalize_raw_prim_wfn(
        n_atoms, Z, xyz, n_prims, p_ctr, p_typ, NULL, p_exp,
        n_mo, occ, mo_C, NULL, NULL, 1, NULL, ortho_err_out, perm_repaired_out, status_out);
    free(p_ctr); free(p_typ); free(p_exp);
    if (wfn && withheld && wfn->nelec > 1.0 + 1e-10) {
        wfn->no_exchange = 1;
        qtaim_wfn_mark_pair_unavailable(wfn);
    }
    return wfn;
}

static char *qtaim_wfx_read_entire_file(const char *path, size_t *len_out, int32_t *status_out);
static int qtaim_wfx_has_frames(const char *buf);
static int32_t qtaim_wfx_materialize_frame(
    const char *buf, size_t len, int32_t frame_index,
    char **mat_buf_out, size_t *mat_len_out, qtaim_wfx_frame_meta *meta_out, int32_t *status_out);
static int32_t qtaim_wfx_parse_em_extensions(const char *buf, size_t len, qtaim_em_target *tgt);

static qtaim_em_target qtaim_wfx_bind_wfn_em(qtaim_wfn *wfn)
{
    qtaim_em_target tgt = {0};
    tgt.efield = wfn->ext_efield;
    tgt.bfield = wfn->ext_bfield;
    tgt.gauge_origin = wfn->em_gauge_origin;
    tgt.has_gauge_origin = &wfn->em_has_gauge_origin;
    tgt.vec_potential = wfn->em_vec_potential;
    tgt.has_vec_potential = &wfn->em_has_vec_potential;
    tgt.london_giao = &wfn->em_london_giao;
    tgt.time_au = &wfn->em_time_au;
    tgt.time_step_index = &wfn->em_time_step_index;
    tgt.has_ext_field_frame = &wfn->has_ext_field_frame;
    tgt.n_pulse_modes = &wfn->em_n_pulse_modes;
    tgt.pulse_modes = &wfn->em_pulse_modes;
    tgt.n_freq1 = &wfn->n_freq1;
    tgt.freq1_blocks = &wfn->freq1_blocks;
    tgt.n_freq2 = &wfn->n_freq2;
    tgt.freq2_blocks = &wfn->freq2_blocks;
    tgt.nuclear_vel = &wfn->nuclear_vel;
    tgt.n_atoms = wfn->n_atoms;
    return tgt;
}

static qtaim_em_target qtaim_wfx_bind_4c_em(qtaim_wfx_4c_density *density)
{
    qtaim_em_target tgt = {0};
    tgt.efield = density->em_efield;
    tgt.bfield = density->em_bfield;
    tgt.gauge_origin = density->em_gauge_origin;
    tgt.has_gauge_origin = &density->em_has_gauge_origin;
    tgt.vec_potential = density->em_vec_potential;
    tgt.has_vec_potential = &density->em_has_vec_potential;
    tgt.london_giao = &density->em_london_giao;
    tgt.time_au = &density->em_time_au;
    tgt.time_step_index = &density->em_time_step_index;
    tgt.has_ext_field_frame = &density->em_has_field_frame;
    tgt.n_pulse_modes = &density->em_n_pulse_modes;
    tgt.pulse_modes = &density->em_pulse_modes;
    tgt.n_freq1 = &density->n_freq1;
    tgt.freq1_blocks = &density->freq1_blocks;
    tgt.n_freq2 = &density->n_freq2;
    tgt.freq2_blocks = &density->freq2_blocks;
    tgt.nuclear_vel = &density->nuclear_vel;
    tgt.n_atoms = density->n_atoms;
    return tgt;
}

static qtaim_wfn *qtaim_wfn_load_buffer_selected(
    const char *raw_buf,
    size_t raw_len,
    int32_t *format_out,
    double *ortho_err_out,
    int32_t *perm_repaired_out,
    int32_t want_state,
    int32_t want_kind,
    int32_t frame_index,
    qtaim_wfx_frame_meta *meta_out,
    int32_t *status_out)
{
    if (status_out) *status_out = QTAIM_OK;
    if (format_out) *format_out = QTAIM_FMT_UNKNOWN;
    if (ortho_err_out) *ortho_err_out = 0.0;
    if (perm_repaired_out) *perm_repaired_out = 0;
    if (!raw_buf || raw_len == 0) {
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }

    /* Dispatch between XML-like .wfx / QTAIM-WFX-3.0 and .wfn / Wide-WFN */
    if (!strstr(raw_buf, "<Number of Nuclei>")) {
        if (want_state || frame_index != 0) {
            if (status_out) *status_out = want_state ? QTAIM_ERR_UNSUPPORTED : QTAIM_ERR_RANGE;
            return NULL;
        }
        qtaim_wfn *res = qtaim_parse_wfn_or_wide(raw_buf, format_out, ortho_err_out, perm_repaired_out, status_out);
        if (res && meta_out) {
            memset(meta_out, 0, sizeof(*meta_out));
        }
        return res;
    }

    if (format_out) {
        if (strstr(raw_buf, "<QTAIM Extended WFX Version>")) *format_out = QTAIM_FMT_QTAIM_WFX_3;
        else if (strstr(raw_buf, "<PGA Extended WFX Version>")) *format_out = QTAIM_FMT_PGA_WFX_2_0;
        else *format_out = QTAIM_FMT_WFX_1_0;
    }

    /* the scalar orbitals of a four-component file are its large component alone */
    if (qtaim_wfx_is_four_component(raw_buf)) {
        if (status_out) *status_out = QTAIM_ERR_UNSUPPORTED;
        return NULL;
    }
    if (!qtaim_wfx_is_complete(raw_buf)) {
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }

    char *mat_buf = NULL;
    size_t mat_len = 0;
    const char *buf = raw_buf;
    size_t buf_len = raw_len;
    qtaim_wfx_frame_meta local_meta = {0};
    int has_frames = qtaim_wfx_has_frames(raw_buf);
    if (has_frames) {
        int32_t frc = qtaim_wfx_materialize_frame(raw_buf, raw_len, frame_index, &mat_buf, &mat_len,
                                                  &local_meta, status_out);
        if (frc != QTAIM_OK) return NULL;
        buf = mat_buf;
        buf_len = mat_len;
        if (!qtaim_wfx_is_complete(buf)) {
            free(mat_buf);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return NULL;
        }
    } else if (frame_index != 0) {
        if (status_out) *status_out = QTAIM_ERR_RANGE;
        return NULL;
    }

    int spinor = qtaim_wfx_is_spinor(buf);
    int spin_free = spinor && qtaim_wfx_is_spin_free(buf);

    const char *p_nat = qtaim_find_xml_tag(buf, "<Number of Nuclei>");
    const char *p_npr = qtaim_find_xml_tag(buf, "<Number of Primitives>");
    const char *p_nmo = qtaim_find_xml_tag(buf, "<Number of Occupied Molecular Orbitals>");
    if (!p_nat || !p_npr || !p_nmo) {
        free(mat_buf);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    int32_t n_atoms = (int32_t)strtol(p_nat, NULL, 10);
    int32_t n_prims = (int32_t)strtol(p_npr, NULL, 10);
    int32_t n_mo_occ = (int32_t)strtol(p_nmo, NULL, 10);

    /* Check if QTAIM-WFX-3.0 / PGA-WFX-2.0 provides <Extended MO Count> + <State Specific 1-RDMs> */
    const char *p_ext_mo = qtaim_find_xml_tag(buf, "<Extended MO Count>");
    const char *p_ext_cf = qtaim_find_xml_tag(buf, "<Extended MO Primitive Coefficients>");
    const char *p_ss_rdm = qtaim_find_xml_tag(buf, "<State Specific 1-RDMs>");
    if (want_state && (!p_ss_rdm || !p_ext_mo || !p_ext_cf)) {
        free(mat_buf);
        if (status_out) *status_out = p_ss_rdm ? QTAIM_ERR_PARSE : QTAIM_ERR_UNSUPPORTED;
        return NULL;
    }
    int32_t n_mo = (p_ext_mo && p_ext_cf && p_ss_rdm) ? (int32_t)strtol(p_ext_mo, NULL, 10) : n_mo_occ;

    if (!qtaim_counts_ok(n_atoms, n_prims, n_mo, buf_len) || n_mo_occ <= 0 || n_mo_occ > n_mo) {
        free(mat_buf);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }

    double  *Z     = (double *)calloc((size_t)n_atoms, sizeof(double));
    double  *xyz   = (double *)calloc((size_t)(n_atoms * 3), sizeof(double));
    int32_t *p_ctr = (int32_t *)calloc((size_t)n_prims, sizeof(int32_t));
    int32_t *p_typ = (int32_t *)calloc((size_t)n_prims, sizeof(int32_t));
    double  *p_exp = (double *)calloc((size_t)n_prims, sizeof(double));
    double  *occ   = (double *)calloc((size_t)n_mo, sizeof(double));
    double  *mo_C  = (double *)calloc((size_t)(n_mo * n_prims), sizeof(double));
    const char *s_moc_im = qtaim_find_xml_tag(buf, "<Molecular Orbital Primitive Coefficients Imag>");
    double  *mo_C_im = s_moc_im ? (double *)calloc((size_t)(n_mo * n_prims), sizeof(double)) : NULL;

    const char *s_moc = (p_ext_mo && p_ext_cf && p_ss_rdm)
        ? p_ext_cf
        : qtaim_find_xml_tag(buf, "<Molecular Orbital Primitive Coefficients>");
    const char *moc_end = (p_ext_mo && p_ext_cf && p_ss_rdm) ? "</Extended MO Primitive Coefficients>"
                                                             : "</Molecular Orbital Primitive Coefficients>";
    int32_t *p_lxyz = NULL;
    double *rdm_override = NULL;
    int32_t wfx_state = 0, density_kind = 0;
    int32_t fail = QTAIM_OK;

    if (!Z || !xyz || !p_ctr || !p_typ || !p_exp || !occ || !mo_C || (s_moc_im && !mo_C_im)) {
        fail = QTAIM_ERR_NOMEM;
    } else if (!s_moc ||
               !qtaim_block_reals(buf, "<Nuclear Charges>", "</Nuclear Charges>", (size_t)n_atoms, Z) ||
               !qtaim_block_reals(buf, "<Nuclear Cartesian Coordinates>", "</Nuclear Cartesian Coordinates>",
                                  3 * (size_t)n_atoms, xyz) ||
               !qtaim_block_ints(buf, "<Primitive Centers>", "</Primitive Centers>", (size_t)n_prims, p_ctr) ||
               !qtaim_block_ints(buf, "<Primitive Types>", "</Primitive Types>", (size_t)n_prims, p_typ) ||
               !qtaim_block_reals(buf, "<Primitive Exponents>", "</Primitive Exponents>", (size_t)n_prims, p_exp) ||
               !qtaim_block_reals(buf, "<Molecular Orbital Occupation Numbers>",
                                  "</Molecular Orbital Occupation Numbers>", (size_t)n_mo_occ, occ)) {
        fail = QTAIM_ERR_PARSE;
    }
    for (int32_t ip = 0; fail == QTAIM_OK && ip < n_prims; ++ip) {
        --p_ctr[ip];
        if (!qtaim_alpha_ok(p_exp[ip])) fail = QTAIM_ERR_PARSE;
    }
    if (fail == QTAIM_OK && !qtaim_coords_ok(xyz, 3 * (size_t)n_atoms)) fail = QTAIM_ERR_PARSE;
    const char *cur = s_moc;
    for (int32_t im = 0; fail == QTAIM_OK && im < n_mo; ++im) {
        int32_t number = 0;
        if (!qtaim_expect(&cur, "<MO Number>") || !qtaim_read_ints(&cur, 1, &number) ||
            !qtaim_expect(&cur, "</MO Number>") ||
            !qtaim_read_reals(&cur, (size_t)n_prims, mo_C + (size_t)im * n_prims)) {
            fail = QTAIM_ERR_PARSE;
        }
    }
    if (fail == QTAIM_OK && !qtaim_expect(&cur, moc_end)) fail = QTAIM_ERR_PARSE;

    if (fail == QTAIM_OK && s_moc_im) {
        const char *cur_im = s_moc_im;
        for (int32_t im = 0; fail == QTAIM_OK && im < n_mo; ++im) {
            int32_t number = 0;
            if (!qtaim_expect(&cur_im, "<MO Number>") || !qtaim_read_ints(&cur_im, 1, &number) ||
                !qtaim_expect(&cur_im, "</MO Number>") ||
                !qtaim_read_reals(&cur_im, (size_t)n_prims, mo_C_im + (size_t)im * n_prims)) {
                fail = QTAIM_ERR_PARSE;
            }
        }
        if (fail == QTAIM_OK && !qtaim_expect(&cur_im, "</Molecular Orbital Primitive Coefficients Imag>")) {
            fail = QTAIM_ERR_PARSE;
        }
    }

    /* Optional <Primitive Exponents Lx Ly Lz> for l >= 5 */
    if (fail == QTAIM_OK && strstr(buf, "<Primitive Exponents Lx Ly Lz>")) {
        p_lxyz = (int32_t *)calloc((size_t)(3 * n_prims), sizeof(int32_t));
        if (!p_lxyz) {
            fail = QTAIM_ERR_NOMEM;
        } else if (!qtaim_block_ints(buf, "<Primitive Exponents Lx Ly Lz>", "</Primitive Exponents Lx Ly Lz>",
                                     3 * (size_t)n_prims, p_lxyz)) {
            fail = QTAIM_ERR_PARSE;
        }
        for (int32_t i = 0; fail == QTAIM_OK && i < n_prims; ++i) {
            const int32_t *l = p_lxyz + 3 * i;
            if (l[0] < 0 || l[1] < 0 || l[2] < 0 || l[0] > QTAIM_MAX_ANGULAR_MOMENTUM ||
                l[1] > QTAIM_MAX_ANGULAR_MOMENTUM || l[2] > QTAIM_MAX_ANGULAR_MOMENTUM ||
                l[0] + l[1] + l[2] > QTAIM_MAX_ANGULAR_MOMENTUM) {
                fail = QTAIM_ERR_PARSE;
            }
        }
    }

    if (fail == QTAIM_OK && p_ss_rdm && p_ext_mo && p_ext_cf) {
        const char *p = NULL;
        fail = qtaim_wfx_select_rdm(p_ss_rdm, want_state, want_kind, &p, &wfx_state, &density_kind);
        if (fail == QTAIM_OK && p) {
            size_t n2 = (size_t)n_mo * (size_t)n_mo;
            if (n2 > strlen(p)) {
                fail = QTAIM_ERR_PARSE;
            } else {
                rdm_override = (double *)calloc(n2, sizeof(double));
                if (!rdm_override) fail = QTAIM_ERR_NOMEM;
                else if (!qtaim_read_reals(&p, n2, rdm_override) || !qtaim_expect(&p, "</RDM Block>") ||
                         (want_state && !qtaim_wfx_symmetric_rdm(rdm_override, n_mo))) {
                    fail = QTAIM_ERR_PARSE;
                }
            }
        }
    }
    if (fail != QTAIM_OK) {
        free(Z); free(xyz); free(p_ctr); free(p_typ); free(p_exp); free(occ); free(mo_C); free(mo_C_im);
        free(p_lxyz); free(rdm_override); free(mat_buf);
        if (status_out) *status_out = fail;
        return NULL;
    }

    /* Preserve pre-NO canonical MO coefficients in case <Active 2-RDMs> references them */
    double *mo_C_orig = (double *)malloc((size_t)(n_mo * n_prims) * sizeof(double));
    if (mo_C_orig) memcpy(mo_C_orig, mo_C, (size_t)(n_mo * n_prims) * sizeof(double));

    /* spin labels describe the listed orbitals; they do not survive rotation to the natural orbitals of a 1-RDM */
    int bad_spin = 0;
    uint8_t *mo_spin = qtaim_wfx_orbital_spins(buf, n_mo, n_mo_occ, occ, &bad_spin);
    if (rdm_override && mo_spin) {
        free(mo_spin);
        mo_spin = NULL;
        bad_spin = 1;
    }

    qtaim_wfn *wfn = qtaim_finalize_raw_prim_wfn(
        n_atoms, Z, xyz, n_prims, p_ctr, p_typ, p_lxyz, p_exp,
        n_mo, occ, mo_C, mo_C_im, rdm_override, 1, mo_spin, ortho_err_out, perm_repaired_out, status_out);
    free(p_ctr); free(p_typ); free(p_exp); free(p_lxyz);

    if (wfn) {
        wfn->wfx_state = wfx_state;
        wfn->wfx_density_kind = density_kind;
        wfn->em_frame_index = has_frames ? frame_index : 0;
        if (bad_spin && wfn->nelec > 1.0 + 1e-10) {
            wfn->no_exchange = 1;
            qtaim_wfn_mark_pair_unavailable(wfn);
        }
        /* a spinor determinant of occupied Kramers pairs is a scalar closed shell only without spin-orbit
         * coupling, and the multiplicity of a spinor open shell does not fix the spins of its orbitals */
        if (spinor && wfn->nelec > 1.0 + 1e-10) {
            int closed = spin_free;
            for (int32_t i = 0; i < wfn->n_no; ++i) {
                if (fabs(wfn->no_occ[i]) > QTAIM_OCC_TOL && fabs(wfn->no_occ[i] - 2.0) > QTAIM_OCC_TOL) closed = 0;
            }
            if (!closed) {
                wfn->no_exchange = 1;
                qtaim_wfn_mark_pair_unavailable(wfn);
            }
        }
        /* Active pair data belong to the expectation density and the same WFX state. */
        int pair_unavailable = density_kind == QTAIM_WFX_ZVEC_RELAXED;
        if (!pair_unavailable && strstr(buf, "<Active 2-RDMs>") && (!spinor || spin_free)) {
            pair_unavailable = !qtaim_wfx_apply_active_2rdm(wfn, buf, mo_C_orig, rdm_override, wfx_state);
        }
        if (pair_unavailable && wfn->nelec > 1.0 + 1e-10) {
            /* a correlated pair density that could not be used is not replaced by an exchange formula */
            wfn->no_exchange = 1;
            qtaim_wfn_mark_pair_unavailable(wfn);
        }
        /* Expanded EM fields, gauge, London GIAO, pulses, freq-response RDMs, time & velocities */
        {
            qtaim_em_target em = qtaim_wfx_bind_wfn_em(wfn);
            fail = qtaim_wfx_parse_em_extensions(buf, buf_len, &em);
        }
        if (fail == QTAIM_OK && has_frames && !strstr(buf, "<Time Step Index>")) {
            wfn->em_time_step_index = local_meta.time_step_index;
        }
        /* Optional <Number of EDF Primitives> (ECP / core electron density restoration) */
        const char *s_nedf = (fail == QTAIM_OK) ? qtaim_find_xml_tag(buf, "<Number of EDF Primitives>") : NULL;
        if (s_nedf) {
            int32_t n_edf = 0;
            if (!qtaim_read_ints(&s_nedf, 1, &n_edf) || n_edf < 0 || (size_t)n_edf > buf_len) {
                fail = QTAIM_ERR_PARSE;
            } else if (n_edf > 0) {
                int32_t *ea = (int32_t *)calloc((size_t)n_edf, sizeof(int32_t));
                int32_t *ey = (int32_t *)calloc((size_t)n_edf, sizeof(int32_t));
                double  *ex = (double *)calloc((size_t)n_edf, sizeof(double));
                double  *ef = (double *)calloc((size_t)n_edf, sizeof(double));
                if (!ea || !ey || !ex || !ef) {
                    fail = QTAIM_ERR_NOMEM;
                } else if (!qtaim_block_ints(buf, "<EDF Primitive Centers>", "</EDF Primitive Centers>", (size_t)n_edf, ea) ||
                           !qtaim_block_ints(buf, "<EDF Primitive Types>", "</EDF Primitive Types>", (size_t)n_edf, ey) ||
                           !qtaim_block_reals(buf, "<EDF Primitive Exponents>", "</EDF Primitive Exponents>",
                                              (size_t)n_edf, ex) ||
                           !qtaim_block_reals(buf, "<EDF Primitive Coefficients>", "</EDF Primitive Coefficients>",
                                              (size_t)n_edf, ef)) {
                    fail = QTAIM_ERR_PARSE;
                } else {
                    for (int32_t i = 0; i < n_edf; ++i) --ea[i];
                    fail = qtaim_wfn_set_edf_primitives(wfn, n_edf, ea, ey, ex, ef);
                }
                free(ea); free(ey); free(ex); free(ef);
            }
        }
        /* the handle must hold the electrons the header states */
        const char *s_ne = (fail == QTAIM_OK) ? qtaim_find_xml_tag(buf, "<Number of Electrons>") : NULL;
        if (s_ne) {
            double ne = 0.0;
            if (!qtaim_read_reals(&s_ne, 1, &ne) || !(fabs(wfn->nelec - ne) <= QTAIM_NELEC_TOL)) fail = QTAIM_ERR_PARSE;
        }
        if (fail == QTAIM_OK && strstr(buf, "<QTAIM Pair Density Unavailable>") && wfn->nelec > 1.0 + 1e-10) {
            wfn->no_exchange = 1;
            qtaim_wfn_mark_pair_unavailable(wfn);
        }
        if (fail == QTAIM_OK && meta_out) {
            qtaim_wfn_get_frame_meta(wfn, meta_out, NULL);
        }
        if (fail != QTAIM_OK) {
            qtaim_wfn_destroy(wfn);
            wfn = NULL;
            if (status_out) *status_out = fail;
        }
    }

    free(mo_C_orig);
    free(rdm_override);
    free(mat_buf);
    return wfn;
}

static qtaim_wfn *qtaim_wfn_load_file_selected(
    const char *path,
    int32_t *format_out,
    double *ortho_err_out,
    int32_t *perm_repaired_out,
    int32_t want_state,
    int32_t want_kind,
    int32_t *status_out)
{
    size_t len = 0;
    char *buf = qtaim_wfx_read_entire_file(path, &len, status_out);
    if (!buf) {
        if (format_out) *format_out = QTAIM_FMT_UNKNOWN;
        if (ortho_err_out) *ortho_err_out = 0.0;
        if (perm_repaired_out) *perm_repaired_out = 0;
        return NULL;
    }
    qtaim_wfn *wfn = qtaim_wfn_load_buffer_selected(
        buf, len, format_out, ortho_err_out, perm_repaired_out, want_state, want_kind, 0, NULL, status_out);
    free(buf);
    return wfn;
}

qtaim_wfn *qtaim_wfn_load_file(const char *path, int32_t *format_out, double *ortho_err_out,
                               int32_t *perm_repaired_out, int32_t *status_out)
{
    return qtaim_wfn_load_file_selected(path, format_out, ortho_err_out, perm_repaired_out, 0, 0, status_out);
}

qtaim_wfn *qtaim_wfn_load_wfx(const char *wfx_path, int32_t *status_out)
{
    return qtaim_wfn_load_file(wfx_path, NULL, NULL, NULL, status_out);
}

QTAIM_INTERNAL char *qtaim_wfx_read_file_buf(const char *path, size_t *len_out, int32_t *status_out)
{
    return qtaim_wfx_read_entire_file(path, len_out, status_out);
}

QTAIM_INTERNAL double qtaim_wfx_strtod_fortran(const char *s, char **endptr)
{
    return qtaim_strtod_fortran(s, endptr);
}

QTAIM_INTERNAL qtaim_wfn *qtaim_wfx_load_wfn_buffer_internal(
    const char *buf, size_t len, int32_t *status_out)
{
    if (!buf || len == 0) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    return qtaim_wfn_load_buffer_selected(buf, len, NULL, NULL, NULL, 0, 0, 0, NULL, status_out);
}

qtaim_wfn *qtaim_wfn_load_wfx_state(const char *path, int32_t wfx_state, int32_t density_kind,
                                   int32_t *status_out)
{
    if (wfx_state <= 0 || (density_kind != QTAIM_WFX_CI_UNRELAXED && density_kind != QTAIM_WFX_ZVEC_RELAXED)) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    return qtaim_wfn_load_file_selected(path, NULL, NULL, NULL, wfx_state, density_kind, status_out);
}

int32_t qtaim_wfn_get_wfx_state(const qtaim_wfn *wfn, int32_t *wfx_state_out, int32_t *density_kind_out)
{
    if (!wfn || !wfx_state_out || !density_kind_out) return QTAIM_ERR_ARG;
    *wfx_state_out = wfn->wfx_state;
    *density_kind_out = wfn->wfx_density_kind;
    return wfn->wfx_state ? QTAIM_OK : QTAIM_ERR_UNSUPPORTED;
}

/* Selected four-component density handle struct qtaim_wfx_4c_density is defined in qtaim_internal.h. */

typedef struct qtaim_wfx_4c_prim_sort {
    double center[3];
    double alpha;
    uint8_t small;
    int32_t orig_idx;
} qtaim_wfx_4c_prim_sort;

static int qtaim_wfx_4c_prim_sort_cmp(const void *pa, const void *pb)
{
    const qtaim_wfx_4c_prim_sort *a = (const qtaim_wfx_4c_prim_sort *)pa;
    const qtaim_wfx_4c_prim_sort *b = (const qtaim_wfx_4c_prim_sort *)pb;
    for (int k = 0; k < 3; ++k) {
        if (a->center[k] < b->center[k]) return -1;
        if (a->center[k] > b->center[k]) return 1;
    }
    if (a->alpha > b->alpha) return -1;
    if (a->alpha < b->alpha) return 1;
    if (a->small != b->small) return (a->small < b->small) ? -1 : 1;
    return (a->orig_idx < b->orig_idx) ? -1 : (a->orig_idx > b->orig_idx ? 1 : 0);
}

static int qtaim_wfx_4c_cmp_i32(const void *pa, const void *pb)
{
    int32_t a = *(const int32_t *)pa;
    int32_t b = *(const int32_t *)pb;
    return (a < b) ? -1 : (a > b ? 1 : 0);
}

static int qtaim_wfx_4c_mul_size(size_t a, size_t b, size_t *out)
{
    if (!out || (a != 0 && b > SIZE_MAX / a)) return 0;
    *out = a * b;
    return 1;
}

static void qtaim_wfx_4c_destroy_members(qtaim_wfx_4c_density *density)
{
    if (!density) return;
    free(density->atomic_Z);
    free(density->nuclear_zeta);
    free(density->real_atomic_Z);
    free(density->atom_xyz);
    free(density->real_atom_xyz);
    free(density->terms);
    free(density->l_re); free(density->l_im); free(density->s_re); free(density->s_im);
    free(density->d_re); free(density->d_im);
    free(density->k2_act_spinors);
    free(density->k2_re); free(density->k2_im);
    free(density->k2_cum_re); free(density->k2_cum_im);
    free(density->active_spinors);
    free(density->nz_ai_p); free(density->nz_ai_q);
    free(density->nz_c_off);
    free(density->nz_c_ai);
    free(density->nz_c_re); free(density->nz_c_im);
    free(density->nz_p); free(density->nz_q);
    free(density->nz_re); free(density->nz_im);
    free(density->prim_comp_base);
    free(density->shell_off);
    free(density->prim_cmax);
    free(density->sh_chunk_off);
    free(density->chunk_prim_off);
    free(density->chunk_comp_base);
    free(density->chunk_act_off);
    free(density->chunk_data_off);
    free(density->chunk_ai);
    free(density->chunk_c_re);
    free(density->chunk_c_im);
    free(density->chunk_row_re_max);
    free(density->chunk_row_im_max);
    free(density->em_pulse_modes);
    free(density->nuclear_vel);
    qtaim_freq_rdm_blocks_free(density->freq1_blocks, density->n_freq1);
    qtaim_freq_rdm_blocks_free(density->freq2_blocks, density->n_freq2);
    free(density);
}

static int qtaim_wfx_4c_read_int_tag(const char *buf, const char *open, const char *close, int32_t *value)
{
    const char *p = qtaim_find_xml_tag(buf, open);
    if (!p || !value) return 0;
    while (*p && isspace((unsigned char)*p)) ++p;
    errno = 0;
    char *end = NULL;
    long n = strtol(p, &end, 10);
    const char *cursor = end;
    if (end == p || errno == ERANGE || n < INT32_MIN || n > INT32_MAX || !qtaim_expect(&cursor, close)) {
        return 0;
    }
    const char *again = strstr(cursor, open);
    if (again) return 0;
    *value = (int32_t)n;
    return 1;
}

static int qtaim_wfx_4c_skip_reals(const char **pp, size_t n)
{
    const char *p = pp ? *pp : NULL;
    if (!p) return 0;
    for (size_t i = 0; i < n; ++i) {
        while (*p && isspace((unsigned char)*p)) ++p;
        if (!*p || *p == '<') return 0;
        char *e = NULL;
        double v = qtaim_strtod_fortran(p, &e);
        if (e == p || !isfinite(v) || (*e && !isspace((unsigned char)*e) && *e != '<' && *e != '+' && *e != '-')) {
            return 0;
        }
        p = e;
    }
    *pp = p;
    return 1;
}

static int qtaim_wfx_4c_skip_ints(const char **pp, size_t n)
{
    const char *p = pp ? *pp : NULL;
    if (!p) return 0;
    for (size_t i = 0; i < n; ++i) {
        while (*p && isspace((unsigned char)*p)) ++p;
        if (!*p || *p == '<') return 0;
        errno = 0;
        char *e = NULL;
        long v = strtol(p, &e, 10);
        if (e == p || errno == ERANGE || (*e && !isspace((unsigned char)*e) && *e != '<') ||
            v < -2000000000L || v > 2000000000L) return 0;
        p = e;
    }
    *pp = p;
    return 1;
}

static int qtaim_wfx_4c_read_span_reals(const char *begin, const char *end, const char *tag, size_t n, double *out)
{
    char open[96], close[96];
    if (!begin || !end || !tag || snprintf(open, sizeof(open), "<%s>", tag) >= (int)sizeof(open) ||
        snprintf(close, sizeof(close), "</%s>", tag) >= (int)sizeof(close)) return 0;
    const char *p = strstr(begin, open);
    if (!p || p >= end) return 0;
    p += strlen(open);
    const char *stop = strstr(p, close);
    if (!stop || stop >= end) return 0;
    const char *duplicate = strstr(stop + strlen(close), open);
    if (duplicate && duplicate < end) return 0;
    int ok = out ? qtaim_read_reals(&p, n, out) : qtaim_wfx_4c_skip_reals(&p, n);
    return ok && qtaim_expect(&p, close) && p <= end;
}

static int qtaim_wfx_4c_validate_block(const char *buf, const char *open, const char *close,
                                       size_t n, int real_values)
{
    const char *p = qtaim_find_xml_tag(buf, open);
    if (!p) return 0;
    const char *end = strstr(p, close);
    if (!end || strstr(end + strlen(close), open)) return 0;
    int ok = real_values ? qtaim_wfx_4c_skip_reals(&p, n) : qtaim_wfx_4c_skip_ints(&p, n);
    return ok && qtaim_expect(&p, close);
}

static int qtaim_wfx_4c_read_token(const char **pp, const char *end, char *out, size_t cap)
{
    if (!pp || !*pp || !end || !out || cap < 2) return 0;
    const char *p = *pp;
    while (p < end && isspace((unsigned char)*p)) ++p;
    const char *first = p;
    while (p < end && !isspace((unsigned char)*p)) ++p;
    size_t n = (size_t)(p - first);
    if (n == 0 || n >= cap) return 0;
    memcpy(out, first, n);
    out[n] = '\0';
    *pp = p;
    return 1;
}

static int qtaim_wfx_4c_parse_positive_token(const char *token, int32_t *out)
{
    if (!token || !*token || !out) return 0;
    errno = 0;
    char *end = NULL;
    long value = strtol(token, &end, 10);
    if (end == token || *end || errno == ERANGE || value < 1 || value > INT32_MAX) return 0;
    *out = (int32_t)value;
    return 1;
}

static int32_t qtaim_wfx_4c_find_selected_rdm(const char *buf, int32_t want_state, const char *want_kind,
                                               int32_t n_spinors, const char **body_out, const char **close_out)
{
    const char section_open[] = "<Kramers State Specific Spinor 1-RDMs>";
    const char section_close[] = "</Kramers State Specific Spinor 1-RDMs>";
    const char block_open[] = "<KRDM Block>";
    const char block_close[] = "</KRDM Block>";
    const char *section = strstr(buf, section_open);
    if (!section) return QTAIM_ERR_UNSUPPORTED;
    const char *end = strstr(section + sizeof(section_open) - 1, section_close);
    if (!end || strstr(end + sizeof(section_close) - 1, section_open)) return QTAIM_ERR_PARSE;

    size_t n_matrix = 0;
    if (!qtaim_wfx_4c_mul_size((size_t)n_spinors, (size_t)n_spinors, &n_matrix)) return QTAIM_ERR_RANGE;
    size_t required_values = 0;
    size_t text_len = strlen(buf);
    if (!qtaim_wfx_4c_mul_size(n_matrix, 2, &required_values) || required_values > text_len) return QTAIM_ERR_PARSE;

    int selected = 0;
    const char *selected_body = NULL, *selected_close = NULL;
    const char *open = strstr(section, block_open);
    while (open && open < end) {
        const char *header = open + sizeof(block_open) - 1;
        const char *close = strstr(header, block_close);
        const char *next = strstr(header, block_open);
        if (!close || close >= end || (next && next < close)) return QTAIM_ERR_PARSE;
        while (header < close && isspace((unsigned char)*header)) ++header;
        const char *line_end = memchr(header, '\n', (size_t)(close - header));
        if (!line_end) return QTAIM_ERR_PARSE;
        char state_token[32], kind_token[64], dimension_token[32], extra[2];
        const char *cursor = header;
        if (!qtaim_wfx_4c_read_token(&cursor, line_end, state_token, sizeof(state_token)) ||
            !qtaim_wfx_4c_read_token(&cursor, line_end, kind_token, sizeof(kind_token)) ||
            !qtaim_wfx_4c_read_token(&cursor, line_end, dimension_token, sizeof(dimension_token))) return QTAIM_ERR_PARSE;
        while (cursor < line_end && isspace((unsigned char)*cursor)) ++cursor;
        if (cursor != line_end) {
            (void)qtaim_wfx_4c_read_token(&cursor, line_end, extra, sizeof(extra));
            return QTAIM_ERR_PARSE;
        }
        int32_t state = 0, dimension = 0;
        if (!qtaim_wfx_4c_parse_positive_token(state_token, &state) ||
            !qtaim_wfx_4c_parse_positive_token(dimension_token, &dimension)) return QTAIM_ERR_PARSE;
        if (state == want_state && strcmp(kind_token, want_kind) == 0) {
            if (selected || dimension != n_spinors) return QTAIM_ERR_PARSE;
            const char *body = line_end + 1;
            if (!qtaim_wfx_4c_read_span_reals(body, close, "Real Part", n_matrix, NULL) ||
                !qtaim_wfx_4c_read_span_reals(body, close, "Imag Part", n_matrix, NULL)) return QTAIM_ERR_PARSE;
            selected = 1;
            selected_body = body;
            selected_close = close;
        }
        open = next;
    }
    if (!selected) return QTAIM_ERR_UNSUPPORTED;
    *body_out = selected_body;
    *close_out = selected_close;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_parse_selected_rdm(const char *buf, int32_t want_state, const char *want_kind,
                                               int32_t n_spinors, double electron_count,
                                               double **d_re_out, double **d_im_out, double *trace_out)
{
    const char *body = NULL, *close = NULL;
    int32_t status = qtaim_wfx_4c_find_selected_rdm(buf, want_state, want_kind, n_spinors, &body, &close);
    if (status != QTAIM_OK) return status;
    size_t n_matrix = 0;
    if (!qtaim_wfx_4c_mul_size((size_t)n_spinors, (size_t)n_spinors, &n_matrix) ||
        n_matrix > SIZE_MAX / sizeof(double)) return QTAIM_ERR_RANGE;
    double *d_re = (double *)calloc(n_matrix, sizeof(double));
    double *d_im = (double *)calloc(n_matrix, sizeof(double));
    if (!d_re || !d_im) { free(d_re); free(d_im); return QTAIM_ERR_NOMEM; }
    if (!qtaim_wfx_4c_read_span_reals(body, close, "Real Part", n_matrix, d_re) ||
        !qtaim_wfx_4c_read_span_reals(body, close, "Imag Part", n_matrix, d_im)) {
        free(d_re); free(d_im);
        return QTAIM_ERR_PARSE;
    }

    double scale = 1.0, hermiticity = 0.0, trace = 0.0, trace_im = 0.0;
    for (int32_t i = 0; i < n_spinors; ++i) {
        size_t ii = (size_t)i * (size_t)n_spinors + (size_t)i;
        trace += d_re[ii];
        trace_im += d_im[ii];
        for (int32_t j = 0; j < n_spinors; ++j) {
            size_t ij = (size_t)i * (size_t)n_spinors + (size_t)j;
            size_t ji = (size_t)j * (size_t)n_spinors + (size_t)i;
            double magnitude = hypot(d_re[ij], d_im[ij]);
            if (magnitude > scale) scale = magnitude;
            double delta = hypot(d_re[ij] - d_re[ji], d_im[ij] + d_im[ji]);
            if (delta > hermiticity) hermiticity = delta;
        }
    }
    if (hermiticity > 1.0e-12 * scale || fabs(trace_im) > 1.0e-12 * scale ||
        fabs(trace - electron_count) > 1.0e-8 * fmax(1.0, electron_count)) {
        free(d_re); free(d_im);
        return QTAIM_ERR_PARSE;
    }
    *d_re_out = d_re;
    *d_im_out = d_im;
    *trace_out = trace;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_parse_dhf_rdm(const char *buf, int32_t want_state, const char *want_kind,
                                          int32_t n_spinors, double electron_count,
                                          double **d_re_out, double **d_im_out, double *trace_out)
{
    if (want_state != 1 || (strcmp(want_kind, "DHF") != 0 && strcmp(want_kind, "SCF") != 0)) {
        return QTAIM_ERR_UNSUPPORTED;
    }
    const char outer_open[] = "<Quaternion Kramers Spinor Basis>";
    const char outer_close[] = "</Quaternion Kramers Spinor Basis>";
    const char number_open[] = "<Spinor Number>";
    const char number_close[] = "</Spinor Number>";
    const char *outer = strstr(buf, outer_open);
    if (!outer) return QTAIM_ERR_UNSUPPORTED;
    const char *begin = outer + sizeof(outer_open) - 1;
    const char *end = strstr(begin, outer_close);
    if (!end) return QTAIM_ERR_PARSE;

    size_t n_matrix = 0;
    if (!qtaim_wfx_4c_mul_size((size_t)n_spinors, (size_t)n_spinors, &n_matrix) ||
        n_matrix > SIZE_MAX / sizeof(double)) return QTAIM_ERR_RANGE;
    double *d_re = (double *)calloc(n_matrix, sizeof(double));
    double *d_im = (double *)calloc(n_matrix, sizeof(double));
    if (!d_re || !d_im) { free(d_re); free(d_im); return QTAIM_ERR_NOMEM; }

    double trace = 0.0;
    const char *cursor = begin;
    for (int32_t s = 0; s < n_spinors; ++s) {
        const char *num = strstr(cursor, number_open);
        if (!num || num >= end) { free(d_re); free(d_im); return QTAIM_ERR_PARSE; }
        const char *num_end = strstr(num + sizeof(number_open) - 1, number_close);
        if (!num_end || num_end >= end) { free(d_re); free(d_im); return QTAIM_ERR_PARSE; }
        const char *p = num_end + sizeof(number_close) - 1;
        while (p < end && isspace((unsigned char)*p)) ++p;
        const char *line_end = memchr(p, '\n', (size_t)(end - p));
        if (!line_end) line_end = end;
        char tok[64];
        const char *lp = p;
        for (int k = 0; k < 3; ++k) {
            if (!qtaim_wfx_4c_read_token(&lp, line_end, tok, sizeof(tok))) {
                free(d_re); free(d_im); return QTAIM_ERR_PARSE;
            }
        }
        if (!qtaim_wfx_4c_read_token(&lp, line_end, tok, sizeof(tok))) {
            free(d_re); free(d_im); return QTAIM_ERR_PARSE;
        }
        char *eptr = NULL;
        double occ = strtod(tok, &eptr);
        if (eptr == tok || !isfinite(occ) || occ < -1e-12) {
            free(d_re); free(d_im); return QTAIM_ERR_PARSE;
        }
        if (fabs(occ) > 0.0) {
            d_re[(size_t)s * (size_t)n_spinors + (size_t)s] = occ;
            trace += occ;
        }
        cursor = line_end < end ? line_end + 1 : end;
    }
    if (electron_count > 0.0 && fabs(trace - electron_count) > 1e-2 * fmax(1.0, electron_count)) {
        free(d_re); free(d_im); return QTAIM_ERR_PARSE;
    }
    *d_re_out = d_re;
    *d_im_out = d_im;
    *trace_out = trace;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_parse_cosci_identity(const char *buf, int32_t wfx_state, const char *kind,
                                                 int32_t *root_out, int32_t *symmetry_out)
{
    const char *open = "<COSCI TRDM Density Provenance>";
    const char *close = "</COSCI TRDM Density Provenance>";
    const char *section = strstr(buf, open);
    *root_out = 0;
    *symmetry_out = 0;
    if (!section) return QTAIM_OK;
    const char *end = strstr(section + strlen(open), close);
    if (!end || strstr(end + strlen(close), open)) return QTAIM_ERR_PARSE;

    int32_t stored_state = 0, root = 0, symmetry = 0;
    int have_kind = 0, have_state = 0, have_root = 0, have_symmetry = 0, matched_kind = 0;
    const char *p = section + strlen(open);
    while (p < end) {
        while (p < end && isspace((unsigned char)*p)) ++p;
        if (p >= end) break;
        const char *line_end = memchr(p, '\n', (size_t)(end - p));
        if (!line_end) line_end = end;
        char key[64], value[128];
        const char *cursor = p;
        if (!qtaim_wfx_4c_read_token(&cursor, line_end, key, sizeof(key))) return QTAIM_ERR_PARSE;
        if (strcmp(key, "density_kind") == 0 || strcmp(key, "wfx_state") == 0 ||
            strcmp(key, "state_root") == 0 || strcmp(key, "state_symmetry") == 0) {
            if (!qtaim_wfx_4c_read_token(&cursor, line_end, value, sizeof(value))) return QTAIM_ERR_PARSE;
        } else {
            p = line_end < end ? line_end + 1 : end;
            continue;
        }
        while (cursor < line_end && isspace((unsigned char)*cursor)) ++cursor;
        if (cursor < line_end) return QTAIM_ERR_PARSE;
        if (strcmp(key, "density_kind") == 0) {
            if (have_kind++) return QTAIM_ERR_PARSE;
            matched_kind = (strcmp(value, kind) == 0);
        } else if (strcmp(key, "wfx_state") == 0) {
            if (have_state++ || !qtaim_wfx_4c_parse_positive_token(value, &stored_state)) return QTAIM_ERR_PARSE;
        } else if (strcmp(key, "state_root") == 0) {
            if (have_root++ || !qtaim_wfx_4c_parse_positive_token(value, &root)) return QTAIM_ERR_PARSE;
        } else if (strcmp(key, "state_symmetry") == 0) {
            if (have_symmetry++ || !qtaim_wfx_4c_parse_positive_token(value, &symmetry)) return QTAIM_ERR_PARSE;
        }
        p = line_end < end ? line_end + 1 : end;
    }
    if (matched_kind) {
        if (!have_state || !have_root || !have_symmetry || stored_state != wfx_state) return QTAIM_ERR_PARSE;
        *root_out = root;
        *symmetry_out = symmetry;
    }
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_parse_nuclear_and_energies(const char *buf, qtaim_wfx_4c_density *density)
{
    if (!buf || !density || density->n_atoms < 1) return QTAIM_ERR_PARSE;
    density->state_energy = NAN;
    density->total_energy = NAN;
    density->nuclear_zeta = (double *)calloc((size_t)density->n_atoms, sizeof(double));
    if (!density->nuclear_zeta) return QTAIM_ERR_NOMEM;

    int has_dist = 0, dist_gaussian = 0;
    const char *d_open = "<Nuclear Charge Distribution>";
    const char *d_close = "</Nuclear Charge Distribution>";
    const char *dp = strstr(buf, d_open);
    if (dp) {
        const char *p = dp + strlen(d_open);
        const char *dend = strstr(p, d_close);
        if (!dend || strstr(dend + strlen(d_close), d_open)) return QTAIM_ERR_PARSE;
        char tok[32], extra[8];
        if (!qtaim_wfx_4c_read_token(&p, dend, tok, sizeof(tok)) ||
            qtaim_wfx_4c_read_token(&p, dend, extra, sizeof(extra))) {
            return QTAIM_ERR_PARSE;
        }
        if (strcmp(tok, "GAUSSIAN") == 0) {
            dist_gaussian = 1;
        } else if (strcmp(tok, "POINT") == 0) {
            dist_gaussian = 0;
        } else {
            return QTAIM_ERR_PARSE;
        }
        has_dist = 1;
    }

    const char *z_open = "<Nuclear Gaussian Exponents>";
    const char *z_close = "</Nuclear Gaussian Exponents>";
    if (strstr(buf, z_open)) {
        if (!qtaim_wfx_4c_validate_block(buf, z_open, z_close, (size_t)density->n_atoms, 1) ||
            !qtaim_block_reals(buf, z_open, z_close, (size_t)density->n_atoms, density->nuclear_zeta) ||
            !qtaim_all_finite(density->nuclear_zeta, (size_t)density->n_atoms)) {
            return QTAIM_ERR_PARSE;
        }
        for (int32_t a = 0; a < density->n_atoms; ++a) {
            if (density->nuclear_zeta[a] < 0.0) return QTAIM_ERR_PARSE;
            if (has_dist && !dist_gaussian && density->nuclear_zeta[a] > 0.0) return QTAIM_ERR_PARSE;
        }
    } else if (has_dist && dist_gaussian) {
        return QTAIM_ERR_PARSE;
    }

    const char *e_open = "<Energy = T + Vne + Vee + Vnn>";
    const char *e_close = "</Energy = T + Vne + Vee + Vnn>";
    if (strstr(buf, e_open)) {
        double etot = NAN;
        if (!qtaim_wfx_4c_validate_block(buf, e_open, e_close, 1u, 1) ||
            !qtaim_block_reals(buf, e_open, e_close, 1u, &etot) ||
            !isfinite(etot)) {
            return QTAIM_ERR_PARSE;
        }
        density->total_energy = etot;
    }

    const char *s_open = "<State Ensemble Metadata>";
    const char *s_close = "</State Ensemble Metadata>";
    const char *sp = strstr(buf, s_open);
    if (sp) {
        const char *p = sp + strlen(s_open);
        const char *send = strstr(p, s_close);
        if (!send || strstr(send + strlen(s_close), s_open)) return QTAIM_ERR_PARSE;
        char tok[64];
        int32_t n_roots = 0;
        if (!qtaim_wfx_4c_read_token(&p, send, tok, sizeof(tok)) ||
            !qtaim_wfx_4c_parse_positive_token(tok, &n_roots)) {
            return QTAIM_ERR_PARSE;
        }
        int32_t want_state = (density->source_root > 0) ? density->source_root : density->wfx_state;
        for (int32_t r = 0; r < n_roots; ++r) {
            while (p < send && isspace((unsigned char)*p)) ++p;
            if (p >= send) return QTAIM_ERR_PARSE;
            const char *line_end = (const char *)memchr(p, '\n', (size_t)(send - p));
            if (!line_end) line_end = send;
            const char *c = p;
            int32_t row_idx = 0;
            char mult_tok[64], irr_tok[64], wt_tok[64], en_tok[64];
            if (!qtaim_wfx_4c_read_token(&c, line_end, tok, sizeof(tok)) ||
                !qtaim_wfx_4c_parse_positive_token(tok, &row_idx) ||
                !qtaim_wfx_4c_read_token(&c, line_end, mult_tok, sizeof(mult_tok)) ||
                !qtaim_wfx_4c_read_token(&c, line_end, irr_tok, sizeof(irr_tok)) ||
                !qtaim_wfx_4c_read_token(&c, line_end, wt_tok, sizeof(wt_tok)) ||
                !qtaim_wfx_4c_read_token(&c, line_end, en_tok, sizeof(en_tok))) {
                return QTAIM_ERR_PARSE;
            }
            char *em = NULL, *ei = NULL, *ew = NULL, *ee = NULL;
            long mult_v = strtol(mult_tok, &em, 10);
            long irr_v = strtol(irr_tok, &ei, 10);
            double weight = qtaim_strtod_fortran(wt_tok, &ew);
            double energy = qtaim_strtod_fortran(en_tok, &ee);
            if (em == mult_tok || *em || mult_v < 0 || mult_v > INT32_MAX ||
                ei == irr_tok || *ei || irr_v < 0 || irr_v > INT32_MAX ||
                ew == wt_tok || *ew || !isfinite(weight) ||
                ee == en_tok || *ee || !isfinite(energy)) {
                return QTAIM_ERR_PARSE;
            }
            if (row_idx == want_state && !isfinite(density->state_energy)) {
                density->state_energy = energy;
            }
            p = line_end < send ? line_end + 1 : send;
        }
    }
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_parse_spinor_count(const char *buf, int32_t *n_spinors_out)
{
    int32_t n_spinors = 0;
    int has_count = strstr(buf, "<Kramers Spinor Count>") != NULL;
    int has_pair_count = strstr(buf, "<Kramers Pair Spinor Count>") != NULL;
    if (has_count && has_pair_count) {
        int32_t n_pairs = 0;
        if (!qtaim_wfx_4c_read_int_tag(buf, "<Kramers Spinor Count>", "</Kramers Spinor Count>", &n_spinors) ||
            !qtaim_wfx_4c_read_int_tag(buf, "<Kramers Pair Spinor Count>",
                                       "</Kramers Pair Spinor Count>", &n_pairs) ||
            n_spinors < 1 || n_pairs < 1 || n_pairs > INT32_MAX / 2 || n_spinors != 2 * n_pairs) {
            return QTAIM_ERR_PARSE;
        }
        *n_spinors_out = n_spinors;
        return QTAIM_OK;
    }
    if (has_count) {
        if (!qtaim_wfx_4c_read_int_tag(buf, "<Kramers Spinor Count>", "</Kramers Spinor Count>", &n_spinors)) {
            return QTAIM_ERR_PARSE;
        }
        if (n_spinors < 1) return QTAIM_ERR_PARSE;
        *n_spinors_out = n_spinors;
        return QTAIM_OK;
    }
    int32_t n_pairs = 0;
    if (!qtaim_wfx_4c_read_int_tag(buf, "<Kramers Pair Spinor Count>", "</Kramers Pair Spinor Count>", &n_pairs) ||
        n_pairs < 1 || n_pairs > INT32_MAX / 2) return QTAIM_ERR_PARSE;
    *n_spinors_out = 2 * n_pairs;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_parse_spinor_basis(const char *buf, int32_t n_spinors, int32_t n_prim_l,
                                               int32_t n_prim_s, double *l_re, double *l_im,
                                               double *s_re, double *s_im)
{
    const char outer_open[] = "<Quaternion Kramers Spinor Basis>";
    const char outer_close[] = "</Quaternion Kramers Spinor Basis>";
    const char number_open[] = "<Spinor Number>";
    const char number_close[] = "</Spinor Number>";
    int collect = l_re || l_im || s_re || s_im;
    if (collect && (!l_re || !l_im || !s_re || !s_im)) return QTAIM_ERR_ARG;
    const char *outer = strstr(buf, outer_open);
    if (!outer) return QTAIM_ERR_UNSUPPORTED;
    const char *begin = outer + sizeof(outer_open) - 1;
    const char *end = strstr(begin, outer_close);
    if (!end || strstr(end + sizeof(outer_close) - 1, outer_open)) return QTAIM_ERR_PARSE;

    int32_t n_max = (n_prim_l > n_prim_s) ? n_prim_l : n_prim_s;
    size_t temp_n = 0;
    if (!qtaim_wfx_4c_mul_size((size_t)n_max, 4, &temp_n) || temp_n > SIZE_MAX / sizeof(double)) {
        return QTAIM_ERR_RANGE;
    }
    double *temp = collect ? (double *)calloc(temp_n, sizeof(double)) : NULL;
    if (collect && !temp) return QTAIM_ERR_NOMEM;

    const char *cursor = begin;
    int32_t status = QTAIM_OK;
    for (int32_t spinor = 0; spinor < n_spinors; ++spinor) {
        const char *number = strstr(cursor, number_open);
        if (!number || number >= end) { status = QTAIM_ERR_PARSE; break; }
        const char *number_value = number + sizeof(number_open) - 1;
        const char *number_end = strstr(number_value, number_close);
        if (!number_end || number_end >= end) { status = QTAIM_ERR_PARSE; break; }
        int32_t ordinal = 0;
        if (!qtaim_read_ints(&number_value, 1, &ordinal) || !qtaim_expect(&number_value, number_close) ||
            ordinal != spinor + 1) {
            status = QTAIM_ERR_PARSE;
            break;
        }
        const char *body = number_end + sizeof(number_close) - 1;
        const char *next = strstr(body, number_open);
        const char *block_end = (next && next < end) ? next : end;
        if (!qtaim_wfx_4c_read_span_reals(body, block_end, "Large Spinor AlphaRe AlphaIm BetaRe BetaIm",
                                         (size_t)4 * (size_t)n_prim_l, collect ? temp : NULL)) {
            status = QTAIM_ERR_PARSE;
            break;
        }
        if (collect) {
            size_t l_base = (size_t)spinor * (size_t)n_prim_l * 2;
            for (int32_t ip = 0; ip < n_prim_l; ++ip) {
                for (int32_t component = 0; component < 2; ++component) {
                    size_t src = (size_t)ip * 4 + (size_t)component * 2;
                    size_t dst = l_base + (size_t)ip * 2 + (size_t)component;
                    l_re[dst] = temp[src];
                    l_im[dst] = temp[src + 1];
                }
            }
        }
        if (n_prim_s > 0) {
            if (!qtaim_wfx_4c_read_span_reals(body, block_end, "Small Spinor AlphaRe AlphaIm BetaRe BetaIm",
                                             (size_t)4 * (size_t)n_prim_s, collect ? temp : NULL)) {
                status = QTAIM_ERR_PARSE;
                break;
            }
            if (collect) {
                size_t s_base = (size_t)spinor * (size_t)n_prim_s * 2;
                for (int32_t ip = 0; ip < n_prim_s; ++ip) {
                    for (int32_t component = 0; component < 2; ++component) {
                        size_t src = (size_t)ip * 4 + (size_t)component * 2;
                        size_t dst = s_base + (size_t)ip * 2 + (size_t)component;
                        s_re[dst] = temp[src];
                        s_im[dst] = temp[src + 1];
                    }
                }
            }
        }
        cursor = block_end;
    }
    if (status == QTAIM_OK) {
        const char *extra = strstr(cursor, number_open);
        if (extra && extra < end) status = QTAIM_ERR_PARSE;
    }
    free(temp);
    return status;
}

static int32_t qtaim_wfx_4c_classify_pair(const char *buf, int32_t wfx_state, const char *density_kind,
                                          size_t len, qtaim_wfx_4c_density *density)
{
    if (!buf || !density) return QTAIM_ERR_ARG;
    const int32_t n_sp = density->n_spinors;
    const double *d_re = density->d_re, *d_im = density->d_im;
    if (strstr(buf, "<QTAIM Pair Density Unavailable>") != NULL) {
        density->pair_unavailable = 1;
        density->xc_tier = QTAIM_XC_UNAVAILABLE;
        return QTAIM_OK;
    }

    const char *sec = qtaim_find_xml_tag(buf, "<Kramers State Specific Active 2-RDMs>");
    if (sec) {
        const char *sec_end = strstr(sec, "</Kramers State Specific Active 2-RDMs>");
        if (!sec_end || strstr(sec_end, "<Kramers State Specific Active 2-RDMs>")) return QTAIM_ERR_PARSE;
        int32_t hdr[3] = {0, 0, 0};
        const char *cur = sec;
        if (!qtaim_read_ints(&cur, 3, hdr)) return QTAIM_ERR_PARSE;
        int32_t n_roots = hdr[0], n_act = hdr[1], n_sp_hdr = hdr[2];
        if (n_roots < 1 || n_act < 0 || n_act > n_sp || n_act > 128 || n_sp_hdr != n_sp) return QTAIM_ERR_PARSE;
        const char *map_open = qtaim_find_xml_tag(cur, "<Active Spinor Map>");
        if (!map_open || map_open >= sec_end) return QTAIM_ERR_PARSE;
        const char *map_close = strstr(map_open, "</Active Spinor Map>");
        if (!map_close || map_close >= sec_end) return QTAIM_ERR_PARSE;
        if (n_act > 0) {
            int32_t *act_raw = (int32_t *)calloc((size_t)n_act, sizeof(int32_t));
            char *is_k2 = (char *)calloc((size_t)n_sp, 1);
            if (!act_raw || !is_k2) { free(act_raw); free(is_k2); return QTAIM_ERR_NOMEM; }
            const char *mcur = map_open;
            if (!qtaim_read_ints(&mcur, (size_t)n_act, act_raw) || mcur > map_close) {
                free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
            }
            for (int32_t u = 0; u < n_act; ++u) {
                int32_t id = --act_raw[u];
                if (id < 0 || id >= n_sp || is_k2[id]) {
                    free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
                }
                is_k2[id] = 1;
            }
            size_t n2 = (size_t)n_act * (size_t)n_act;
            size_t n4 = n2 * n2;
            if (n4 > len || n4 > SIZE_MAX / sizeof(double)) {
                free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
            }
            const char block_open[] = "<K2RDM Block>", block_close[] = "</K2RDM Block>";
            int want_relaxed = density_kind && strstr(density_kind, "RELAXED") != NULL &&
                               strstr(density_kind, "UNRELAXED") == NULL;
            const char *open = strstr(map_close, block_open);
            const char *sel_body = NULL, *sel_close = NULL;
            int selected = 0;
            while (open && open < sec_end) {
                const char *header = open + sizeof(block_open) - 1;
                const char *close = strstr(header, block_close);
                const char *next = strstr(header, block_open);
                if (!close || close >= sec_end || (next && next < close)) {
                    free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
                }
                while (header < close && isspace((unsigned char)*header)) ++header;
                const char *line_end = memchr(header, '\n', (size_t)(close - header));
                if (!line_end) { free(act_raw); free(is_k2); return QTAIM_ERR_PARSE; }
                char st_tok[32], kd_tok[64], dim_tok[32], extra[2];
                const char *bcur = header;
                if (!qtaim_wfx_4c_read_token(&bcur, line_end, st_tok, sizeof(st_tok)) ||
                    !qtaim_wfx_4c_read_token(&bcur, line_end, kd_tok, sizeof(kd_tok)) ||
                    !qtaim_wfx_4c_read_token(&bcur, line_end, dim_tok, sizeof(dim_tok))) {
                    free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
                }
                while (bcur < line_end && isspace((unsigned char)*bcur)) ++bcur;
                if (bcur != line_end) {
                    (void)qtaim_wfx_4c_read_token(&bcur, line_end, extra, sizeof(extra));
                    free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
                }
                int32_t st_val = 0, dim_val = 0;
                if (!qtaim_wfx_4c_parse_positive_token(st_tok, &st_val) ||
                    !qtaim_wfx_4c_parse_positive_token(dim_tok, &dim_val) ||
                    dim_val != n_act) {
                    free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
                }
                const char *body = line_end + 1;
                if (!qtaim_wfx_4c_read_span_reals(body, close, "Real Part", n4, NULL) ||
                    !qtaim_wfx_4c_read_span_reals(body, close, "Imag Part", n4, NULL)) {
                    free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
                }
                int kind_ok = !(want_relaxed && strstr(kd_tok, "UNRELAXED") != NULL) &&
                              (strcmp(kd_tok, density_kind) == 0 ||
                               strstr(kd_tok, density_kind) != NULL ||
                               (strstr(kd_tok, "UNRELAXED") != NULL &&
                                (strstr(density_kind, "UNRELAXED") != NULL || strcmp(density_kind, "MCSCF") == 0)));
                if (st_val == wfx_state && kind_ok) {
                    if (selected) { free(act_raw); free(is_k2); return QTAIM_ERR_PARSE; }
                    selected = 1;
                    sel_body = body;
                    sel_close = close;
                }
                open = next;
            }
            if (selected) {
                double *k2_re = (double *)calloc(n4, sizeof(double));
                double *k2_im = (double *)calloc(n4, sizeof(double));
                double *cum_re = (double *)calloc(n4, sizeof(double));
                double *cum_im = (double *)calloc(n4, sizeof(double));
                if (!k2_re || !k2_im || !cum_re || !cum_im) {
                    free(k2_re); free(k2_im); free(cum_re); free(cum_im);
                    free(act_raw); free(is_k2); return QTAIM_ERR_NOMEM;
                }
                if (!qtaim_wfx_4c_read_span_reals(sel_body, sel_close, "Real Part", n4, k2_re) ||
                    !qtaim_wfx_4c_read_span_reals(sel_body, sel_close, "Imag Part", n4, k2_im)) {
                    free(k2_re); free(k2_im); free(cum_re); free(cum_im);
                    free(act_raw); free(is_k2); return QTAIM_ERR_PARSE;
                }
                double n_act_e = 0.0, n_inact_e = 0.0;
                for (int32_t u = 0; u < n_act; ++u) n_act_e += d_re[(size_t)act_raw[u] * n_sp + act_raw[u]];
                for (int32_t p = 0; p < n_sp; ++p) if (!is_k2[p]) n_inact_e += d_re[(size_t)p * n_sp + p];
                double cross_err = 0.0, inact_err = 0.0;
                for (int32_t p = 0; p < n_sp; ++p) {
                    for (int32_t q = 0; q < n_sp; ++q) {
                        if (is_k2[p] != is_k2[q]) {
                            double m = hypot(d_re[(size_t)p * n_sp + q], d_im[(size_t)p * n_sp + q]);
                            if (m > cross_err) cross_err = m;
                        } else if (!is_k2[p]) {
                            double d2r = 0.0, d2i = 0.0;
                            for (int32_t r = 0; r < n_sp; ++r) {
                                if (is_k2[r]) continue;
                                double ar = d_re[(size_t)p * n_sp + r], ai = d_im[(size_t)p * n_sp + r];
                                double br = d_re[(size_t)r * n_sp + q], bi = d_im[(size_t)r * n_sp + q];
                                d2r += ar * br - ai * bi;
                                d2i += ar * bi + ai * br;
                            }
                            double e = hypot(d2r - d_re[(size_t)p * n_sp + q], d2i - d_im[(size_t)p * n_sp + q]);
                            if (e > inact_err) inact_err = e;
                        }
                    }
                }
                double g_trace_re = 0.0, g_trace_im = 0.0, ptrace_err = 0.0, sym_err = 0.0;
                size_t s1 = (size_t)n_act;
                for (int32_t p = 0; p < n_act; ++p) {
                    for (int32_t q = 0; q < n_act; ++q) {
                        double ptr = 0.0, pti = 0.0;
                        size_t d_pq = (size_t)act_raw[p] * n_sp + act_raw[q];
                        for (int32_t r = 0; r < n_act; ++r) {
                            size_t idx = (((size_t)p * s1 + q) * s1 + r) * s1 + r;
                            ptr += k2_re[idx];
                            pti += k2_im[idx];
                            for (int32_t s = 0; s < n_act; ++s) {
                                size_t i_pqrs = (((size_t)p * s1 + q) * s1 + r) * s1 + s;
                                size_t i_rspq = (((size_t)r * s1 + s) * s1 + p) * s1 + q;
                                size_t i_qpsr = (((size_t)q * s1 + p) * s1 + s) * s1 + r;
                                double e1 = hypot(k2_re[i_pqrs] - k2_re[i_rspq], k2_im[i_pqrs] - k2_im[i_rspq]);
                                double e2 = hypot(k2_re[i_pqrs] - k2_re[i_qpsr], k2_im[i_pqrs] + k2_im[i_qpsr]);
                                if (e1 > sym_err) sym_err = e1;
                                if (e2 > sym_err) sym_err = e2;
                                size_t d_rs = (size_t)act_raw[r] * n_sp + act_raw[s];
                                size_t d_ps = (size_t)act_raw[p] * n_sp + act_raw[s];
                                size_t d_rq = (size_t)act_raw[r] * n_sp + act_raw[q];
                                double h_re = d_re[d_pq] * d_re[d_rs] - d_im[d_pq] * d_im[d_rs];
                                double h_im = d_re[d_pq] * d_im[d_rs] + d_im[d_pq] * d_re[d_rs];
                                double x_re = d_re[d_ps] * d_re[d_rq] - d_im[d_ps] * d_im[d_rq];
                                double x_im = d_re[d_ps] * d_im[d_rq] + d_im[d_ps] * d_re[d_rq];
                                cum_re[i_pqrs] = k2_re[i_pqrs] - (h_re - x_re);
                                cum_im[i_pqrs] = k2_im[i_pqrs] - (h_im - x_im);
                            }
                        }
                        if (p == q) { g_trace_re += ptr; g_trace_im += pti; }
                        double exp_r = (n_act_e - 1.0) * d_re[d_pq];
                        double exp_i = (n_act_e - 1.0) * d_im[d_pq];
                        double pe = hypot(ptr - exp_r, pti - exp_i);
                        if (pe > ptrace_err) ptrace_err = pe;
                    }
                }
                double sc = fmax(1.0, n_act_e);
                double exp_tr = n_act_e * (n_act_e - 1.0);
                double tr_err = hypot(g_trace_re - exp_tr, g_trace_im);
                if (cross_err <= 1e-3 && inact_err <= 1e-3 * fmax(1.0, n_inact_e) &&
                    fabs(n_inact_e - floor(n_inact_e + 0.5)) <= 1e-3 &&
                    sym_err <= 1e-3 * fmax(1.0, exp_tr) &&
                    ptrace_err <= 1e-3 * sc &&
                    tr_err <= 1e-3 * fmax(1.0, exp_tr)) {
                    density->has_active_2rdm = 1;
                    density->n_k2_act = n_act;
                    density->rdm2_trace = g_trace_re;
                    density->k2_act_spinors = act_raw;
                    density->k2_re = k2_re;
                    density->k2_im = k2_im;
                    density->k2_cum_re = cum_re;
                    density->k2_cum_im = cum_im;
                    density->xc_tier = QTAIM_XC_EXACT_2RDM;
                    density->pair_unavailable = 0;
                    free(is_k2);
                    return QTAIM_OK;
                }
                free(k2_re); free(k2_im); free(cum_re); free(cum_im);
                free(act_raw); free(is_k2);
                density->pair_unavailable = 1;
                density->xc_tier = QTAIM_XC_UNAVAILABLE;
                return QTAIM_OK;
            }
            free(act_raw); free(is_k2);
        }
    }

    double max_idem = 0.0;
    for (int32_t p = 0; p < n_sp; ++p) {
        for (int32_t q = 0; q < n_sp; ++q) {
            size_t pq = (size_t)p * n_sp + q;
            double d2r = 0.0, d2i = 0.0;
            for (int32_t r = 0; r < n_sp; ++r) {
                double ar = d_re[(size_t)p * n_sp + r], ai = d_im[(size_t)p * n_sp + r];
                if (ar == 0.0 && ai == 0.0) continue;
                double br = d_re[(size_t)r * n_sp + q], bi = d_im[(size_t)r * n_sp + q];
                d2r += ar * br - ai * bi;
                d2i += ar * bi + ai * br;
            }
            double e = hypot(d2r - d_re[pq], d2i - d_im[pq]);
            if (e > max_idem) max_idem = e;
        }
    }
    if (fabs(density->rdm_trace - floor(density->rdm_trace + 0.5)) <= 1e-3 &&
        max_idem <= 1e-4 * fmax(1.0, density->rdm_trace)) {
        density->pair_unavailable = 0;
        density->xc_tier = (fabs(density->rdm_trace - 1.0) <= 1e-3) ? QTAIM_XC_NONE : QTAIM_XC_HF_EXCHANGE;
    } else {
        density->pair_unavailable = 1;
        density->xc_tier = QTAIM_XC_UNAVAILABLE;
    }
    return QTAIM_OK;
}

static qtaim_wfx_4c_density *qtaim_wfx_4c_parse_file(const char *buf, size_t len, int32_t wfx_state,
                                                      const char *density_kind, int32_t *status_out)
{
    qtaim_wfx_4c_density *density = NULL;
    double *charges = NULL, *l_exp = NULL, *s_exp = NULL;
    int32_t *l_center = NULL, *s_center = NULL, *l_type = NULL, *s_type = NULL;
    double *d_re = NULL, *d_im = NULL;
    int32_t n_atoms = 0, n_prim_l = 0, n_prim_s = 0, n_spinors = 0, n_electrons = 0;
    int32_t status = QTAIM_ERR_PARSE;
    size_t n_basis = 0, n_lc = 0, n_sc = 0, n_lcoef = 0, n_scoef = 0, n_matrix = 0;
    size_t n_xyz = 0, n_basis_values = 0, n_rdm_values = 0;
    double trace = 0.0;
    int32_t source_root = 0, source_symmetry = 0;

    if (!qtaim_wfx_is_four_component(buf)) {
        status = QTAIM_ERR_UNSUPPORTED;
        goto cleanup;
    }
    if (!qtaim_wfx_is_complete(buf)) {
        status = QTAIM_ERR_PARSE;
        goto cleanup;
    }
    if (!qtaim_wfx_4c_read_int_tag(buf, "<Number of Nuclei>", "</Number of Nuclei>", &n_atoms) ||
        !qtaim_wfx_4c_read_int_tag(buf, "<Number of Primitives>", "</Number of Primitives>", &n_prim_l) ||
        !qtaim_wfx_4c_read_int_tag(buf, "<Number of Electrons>", "</Number of Electrons>", &n_electrons) ||
        !qtaim_wfx_4c_read_int_tag(buf, "<Small Component Primitive Count>",
                                   "</Small Component Primitive Count>", &n_prim_s) ||
        n_atoms < 1 || n_prim_l < 1 || n_prim_s < 0 || n_electrons < 1 ||
        (size_t)n_atoms > len || (size_t)n_prim_l > len || (size_t)n_prim_s > len ||
        (int64_t)n_prim_l + (int64_t)n_prim_s > INT32_MAX) {
        status = QTAIM_ERR_PARSE;
        goto cleanup;
    }
    n_basis = (size_t)n_prim_l + (size_t)n_prim_s;
    if (!qtaim_wfx_4c_mul_size((size_t)n_atoms, 3, &n_xyz) ||
        !qtaim_wfx_4c_mul_size((size_t)n_prim_l, 2, &n_lc) ||
        !qtaim_wfx_4c_mul_size((size_t)n_prim_s, 2, &n_sc)) {
        status = QTAIM_ERR_RANGE;
        goto cleanup;
    }
    status = qtaim_wfx_4c_parse_spinor_count(buf, &n_spinors);
    if (status != QTAIM_OK) goto cleanup;
    if ((size_t)n_spinors > len || !qtaim_wfx_4c_mul_size(n_basis, (size_t)n_spinors, &n_basis_values) ||
        !qtaim_wfx_4c_mul_size(n_basis_values, 4, &n_basis_values) || n_basis_values > len ||
        !qtaim_wfx_4c_mul_size((size_t)n_spinors, (size_t)n_spinors, &n_matrix) ||
        !qtaim_wfx_4c_mul_size(n_matrix, 2, &n_rdm_values) || n_rdm_values > len ||
        !qtaim_wfx_4c_mul_size((size_t)n_spinors, n_lc, &n_lcoef) ||
        !qtaim_wfx_4c_mul_size((size_t)n_spinors, n_sc, &n_scoef) ||
        n_lcoef > SIZE_MAX / sizeof(double) || n_scoef > SIZE_MAX / sizeof(double) ||
        n_matrix > SIZE_MAX / sizeof(double)) {
        status = QTAIM_ERR_PARSE;
        goto cleanup;
    }

    /* Validate every count-sized textual block and the selected state before any allocation driven by those counts. */
    if (!qtaim_wfx_4c_validate_block(buf, "<Nuclear Charges>", "</Nuclear Charges>", (size_t)n_atoms, 1) ||
        !qtaim_wfx_4c_validate_block(buf, "<Nuclear Cartesian Coordinates>",
                                     "</Nuclear Cartesian Coordinates>", n_xyz, 1) ||
        !qtaim_wfx_4c_validate_block(buf, "<Primitive Centers>", "</Primitive Centers>", (size_t)n_prim_l, 0) ||
        !qtaim_wfx_4c_validate_block(buf, "<Primitive Types>", "</Primitive Types>", (size_t)n_prim_l, 0) ||
        !qtaim_wfx_4c_validate_block(buf, "<Primitive Exponents>", "</Primitive Exponents>", (size_t)n_prim_l, 1)) {
        status = QTAIM_ERR_PARSE;
        goto cleanup;
    }
    if (n_prim_s > 0 &&
        (!qtaim_wfx_4c_validate_block(buf, "<Small Component Primitive Centers>",
                                      "</Small Component Primitive Centers>", (size_t)n_prim_s, 0) ||
         !qtaim_wfx_4c_validate_block(buf, "<Small Component Primitive Types>",
                                      "</Small Component Primitive Types>", (size_t)n_prim_s, 0) ||
         !qtaim_wfx_4c_validate_block(buf, "<Small Component Primitive Exponents>",
                                      "</Small Component Primitive Exponents>", (size_t)n_prim_s, 1))) {
        status = QTAIM_ERR_PARSE;
        goto cleanup;
    }
    status = qtaim_wfx_4c_parse_spinor_basis(buf, n_spinors, n_prim_l, n_prim_s, NULL, NULL, NULL, NULL);
    if (status != QTAIM_OK) goto cleanup;
    status = qtaim_wfx_4c_parse_selected_rdm(buf, wfx_state, density_kind, n_spinors, (double)n_electrons,
                                              &d_re, &d_im, &trace);
    if (status == QTAIM_ERR_UNSUPPORTED && !strstr(buf, "<Kramers State Specific Spinor 1-RDMs>")) {
        status = qtaim_wfx_4c_parse_dhf_rdm(buf, wfx_state, density_kind, n_spinors, (double)n_electrons,
                                            &d_re, &d_im, &trace);
    }
    if (status != QTAIM_OK) goto cleanup;
    status = qtaim_wfx_4c_parse_cosci_identity(buf, wfx_state, density_kind, &source_root, &source_symmetry);
    if (status != QTAIM_OK) goto cleanup;

    density = (qtaim_wfx_4c_density *)calloc(1, sizeof(*density));
    if (!density) { status = QTAIM_ERR_NOMEM; goto cleanup; }
    charges = (double *)calloc((size_t)n_atoms, sizeof(double));
    density->atom_xyz = (double *)calloc(n_xyz, sizeof(double));
    l_center = (int32_t *)calloc((size_t)n_prim_l, sizeof(int32_t));
    l_type = (int32_t *)calloc((size_t)n_prim_l, sizeof(int32_t));
    l_exp = (double *)calloc((size_t)n_prim_l, sizeof(double));
    s_center = (int32_t *)calloc(n_prim_s > 0 ? (size_t)n_prim_s : 1u, sizeof(int32_t));
    s_type = (int32_t *)calloc(n_prim_s > 0 ? (size_t)n_prim_s : 1u, sizeof(int32_t));
    s_exp = (double *)calloc(n_prim_s > 0 ? (size_t)n_prim_s : 1u, sizeof(double));
    density->terms = (qtaim_prim_term *)calloc(n_basis, sizeof(qtaim_prim_term));
    density->l_re = (double *)calloc(n_lcoef, sizeof(double));
    density->l_im = (double *)calloc(n_lcoef, sizeof(double));
    density->s_re = (double *)calloc(n_scoef, sizeof(double));
    density->s_im = (double *)calloc(n_scoef, sizeof(double));
    if (!charges || !density->atom_xyz || !l_center || !l_type || !l_exp || !s_center || !s_type || !s_exp ||
        !density->terms || !density->l_re || !density->l_im || !density->s_re || !density->s_im) {
        status = QTAIM_ERR_NOMEM;
        goto cleanup;
    }

    if (!qtaim_block_reals(buf, "<Nuclear Charges>", "</Nuclear Charges>", (size_t)n_atoms, charges) ||
        !qtaim_block_reals(buf, "<Nuclear Cartesian Coordinates>", "</Nuclear Cartesian Coordinates>",
                           n_xyz, density->atom_xyz) ||
        !qtaim_block_ints(buf, "<Primitive Centers>", "</Primitive Centers>", (size_t)n_prim_l, l_center) ||
        !qtaim_block_ints(buf, "<Primitive Types>", "</Primitive Types>", (size_t)n_prim_l, l_type) ||
        !qtaim_block_reals(buf, "<Primitive Exponents>", "</Primitive Exponents>", (size_t)n_prim_l, l_exp) ||
        (n_prim_s > 0 &&
         (!qtaim_block_ints(buf, "<Small Component Primitive Centers>", "</Small Component Primitive Centers>",
                            (size_t)n_prim_s, s_center) ||
          !qtaim_block_ints(buf, "<Small Component Primitive Types>", "</Small Component Primitive Types>",
                            (size_t)n_prim_s, s_type) ||
          !qtaim_block_reals(buf, "<Small Component Primitive Exponents>", "</Small Component Primitive Exponents>",
                             (size_t)n_prim_s, s_exp))) ||
        !qtaim_all_finite(charges, (size_t)n_atoms) || !qtaim_coords_ok(density->atom_xyz, n_xyz) ||
        !qtaim_alphas_ok(l_exp, (size_t)n_prim_l) ||
        (n_prim_s > 0 && !qtaim_alphas_ok(s_exp, (size_t)n_prim_s))) {
        status = QTAIM_ERR_PARSE;
        goto cleanup;
    }

    for (int32_t part = 0; part < 2; ++part) {
        int32_t n_prim = (part == 0) ? n_prim_l : n_prim_s;
        const int32_t *center = (part == 0) ? l_center : s_center;
        const int32_t *type = (part == 0) ? l_type : s_type;
        const double *exponent = (part == 0) ? l_exp : s_exp;
        int32_t offset = (part == 0) ? 0 : n_prim_l;
        for (int32_t ip = 0; ip < n_prim; ++ip) {
            int32_t atom = center[ip] - 1;
            qtaim_prim_term *term = &density->terms[offset + ip];
            if (atom < 0 || atom >= n_atoms || qtaim_keith_type_to_lxyz(type[ip], term->exp_xyz) != QTAIM_OK ||
                term->exp_xyz[0] + term->exp_xyz[1] + term->exp_xyz[2] > QTAIM_MAX_ANGULAR_MOMENTUM) {
                status = QTAIM_ERR_PARSE;
                goto cleanup;
            }
            term->center[0] = density->atom_xyz[3 * atom + 0];
            term->center[1] = density->atom_xyz[3 * atom + 1];
            term->center[2] = density->atom_xyz[3 * atom + 2];
            term->alpha = exponent[ip];
            term->weight = 1.0;
        }
    }

    status = qtaim_wfx_4c_parse_spinor_basis(buf, n_spinors, n_prim_l, n_prim_s,
                                              density->l_re, density->l_im, density->s_re, density->s_im);
    if (status != QTAIM_OK) goto cleanup;
    if (!qtaim_all_finite(density->l_re, n_lcoef) || !qtaim_all_finite(density->l_im, n_lcoef) ||
        !qtaim_all_finite(density->s_re, n_scoef) || !qtaim_all_finite(density->s_im, n_scoef)) {
        status = QTAIM_ERR_PARSE;
        goto cleanup;
    }

    density->n_atoms = n_atoms;
    density->n_prims = (int32_t)n_basis;
    density->n_prim_l = n_prim_l;
    density->n_prim_s = n_prim_s;
    density->n_spinors = n_spinors;
    density->wfx_state = wfx_state;
    density->electron_count = (double)n_electrons;
    density->rdm_trace = trace;
    density->c_light = qtaim_wfx_hamiltonian_c_light(buf);
    density->source_root = source_root;
    density->source_symmetry = source_symmetry;
    (void)snprintf(density->density_kind, sizeof(density->density_kind), "%s", density_kind);
    density->d_re = d_re; d_re = NULL;
    density->d_im = d_im; d_im = NULL;

    density->atomic_Z = (double *)calloc((size_t)n_atoms, sizeof(double));
    if (!density->atomic_Z) { status = QTAIM_ERR_NOMEM; goto cleanup; }
    memcpy(density->atomic_Z, charges, (size_t)n_atoms * sizeof(double));
    status = qtaim_wfx_4c_parse_nuclear_and_energies(buf, density);
    if (status != QTAIM_OK) goto cleanup;

    int32_t real_n = 0;
    for (int32_t a = 0; a < n_atoms; ++a) if (charges[a] > 0.0) ++real_n;
    if (real_n == 0) real_n = n_atoms;
    density->real_n_atoms = real_n;
    density->real_atomic_Z = (double *)calloc((size_t)real_n, sizeof(double));
    density->real_atom_xyz = (double *)calloc(3u * (size_t)real_n, sizeof(double));
    if (!density->real_atomic_Z || !density->real_atom_xyz) { status = QTAIM_ERR_NOMEM; goto cleanup; }
    if (real_n == n_atoms) {
        memcpy(density->real_atomic_Z, charges, (size_t)n_atoms * sizeof(double));
        memcpy(density->real_atom_xyz, density->atom_xyz, 3u * (size_t)n_atoms * sizeof(double));
    } else {
        int32_t dst = 0;
        for (int32_t a = 0; a < n_atoms; ++a) {
            if (charges[a] > 0.0) {
                density->real_atomic_Z[dst] = charges[a];
                memcpy(&density->real_atom_xyz[3 * dst], &density->atom_xyz[3 * a], 3 * sizeof(double));
                ++dst;
            }
        }
    }

    char *is_active = (char *)calloc((size_t)n_spinors, 1);
    size_t n_nz = 0;
    if (!is_active) { status = QTAIM_ERR_NOMEM; goto cleanup; }
    status = qtaim_wfx_4c_classify_pair(buf, wfx_state, density_kind, len, density);
    if (status != QTAIM_OK) { free(is_active); goto cleanup; }
    if (density->has_active_2rdm && density->k2_act_spinors) {
        for (int32_t u = 0; u < density->n_k2_act; ++u) is_active[density->k2_act_spinors[u]] = 1;
    }
    for (int32_t p = 0; p < n_spinors; ++p) {
        for (int32_t q = 0; q < n_spinors; ++q) {
            size_t d = (size_t)p * (size_t)n_spinors + (size_t)q;
            if (density->d_re[d] != 0.0 || density->d_im[d] != 0.0) {
                is_active[p] = 1;
                is_active[q] = 1;
                ++n_nz;
            }
        }
    }
    int32_t n_act = 0;
    for (int32_t p = 0; p < n_spinors; ++p) if (is_active[p]) ++n_act;
    density->n_active_spinors = n_act;
    density->n_nz = n_nz;
    density->active_spinors = (int32_t *)malloc((n_act > 0 ? (size_t)n_act : 1u) * sizeof(int32_t));
    density->nz_p = (int32_t *)malloc((n_nz > 0 ? n_nz : 1u) * sizeof(int32_t));
    density->nz_q = (int32_t *)malloc((n_nz > 0 ? n_nz : 1u) * sizeof(int32_t));
    density->nz_ai_p = (int32_t *)malloc((n_nz > 0 ? n_nz : 1u) * sizeof(int32_t));
    density->nz_ai_q = (int32_t *)malloc((n_nz > 0 ? n_nz : 1u) * sizeof(int32_t));
    density->nz_re = (double *)malloc((n_nz > 0 ? n_nz : 1u) * sizeof(double));
    density->nz_im = (double *)malloc((n_nz > 0 ? n_nz : 1u) * sizeof(double));
    const size_t n_ch = n_basis * 2u;
    density->nz_c_off = (size_t *)calloc(n_ch + 1u, sizeof(size_t));
    density->prim_comp_base = (uint8_t *)malloc(n_basis * sizeof(uint8_t));
    qtaim_prim_term *sorted_terms = (qtaim_prim_term *)malloc(n_basis * sizeof(qtaim_prim_term));
    qtaim_wfx_4c_prim_sort *prim_sort = (qtaim_wfx_4c_prim_sort *)malloc(n_basis * sizeof(qtaim_wfx_4c_prim_sort));
    int32_t *spinor_to_act = (int32_t *)malloc((size_t)n_spinors * sizeof(int32_t));
    if (!density->active_spinors || !density->nz_p || !density->nz_q || !density->nz_ai_p || !density->nz_ai_q ||
        !density->nz_re || !density->nz_im || !density->nz_c_off || !density->prim_comp_base ||
        !sorted_terms || !prim_sort || !spinor_to_act) {
        free(sorted_terms);
        free(prim_sort);
        free(is_active);
        free(spinor_to_act);
        status = QTAIM_ERR_NOMEM;
        goto cleanup;
    }
    for (int32_t p = 0, ai = 0; p < n_spinors; ++p) {
        if (is_active[p]) {
            spinor_to_act[p] = ai;
            density->active_spinors[ai++] = p;
        } else {
            spinor_to_act[p] = -1;
        }
    }
    for (int32_t mu = 0; mu < density->n_prims; ++mu) {
        prim_sort[mu].center[0] = density->terms[mu].center[0];
        prim_sort[mu].center[1] = density->terms[mu].center[1];
        prim_sort[mu].center[2] = density->terms[mu].center[2];
        prim_sort[mu].alpha = density->terms[mu].alpha;
        prim_sort[mu].small = (mu >= n_prim_l) ? 1u : 0u;
        prim_sort[mu].orig_idx = mu;
    }
    qsort(prim_sort, n_basis, sizeof(prim_sort[0]), qtaim_wfx_4c_prim_sort_cmp);
    int32_t n_shells = 0;
    for (int32_t mu = 0; mu < density->n_prims; ++mu) {
        int32_t orig = prim_sort[mu].orig_idx;
        sorted_terms[mu] = density->terms[orig];
        density->prim_comp_base[mu] = (orig >= n_prim_l) ? 2u : 0u;
        if (mu == 0 || sorted_terms[mu].alpha != sorted_terms[mu - 1].alpha ||
            sorted_terms[mu].center[0] != sorted_terms[mu - 1].center[0] ||
            sorted_terms[mu].center[1] != sorted_terms[mu - 1].center[1] ||
            sorted_terms[mu].center[2] != sorted_terms[mu - 1].center[2]) {
            ++n_shells;
        }
    }
    free(density->terms);
    density->terms = sorted_terms;
    sorted_terms = NULL;
    density->n_shells = n_shells;
    density->shell_off = (size_t *)malloc(((size_t)n_shells + 1u) * sizeof(size_t));
    if (!density->shell_off) {
        free(prim_sort);
        free(is_active);
        free(spinor_to_act);
        status = QTAIM_ERR_NOMEM;
        goto cleanup;
    }
    {
        int32_t sh = 0;
        for (int32_t mu = 0; mu < density->n_prims; ++mu) {
            if (mu == 0 || density->terms[mu].alpha != density->terms[mu - 1].alpha ||
                density->terms[mu].center[0] != density->terms[mu - 1].center[0] ||
                density->terms[mu].center[1] != density->terms[mu - 1].center[1] ||
                density->terms[mu].center[2] != density->terms[mu - 1].center[2]) {
                density->shell_off[sh++] = (size_t)mu;
            }
        }
        density->shell_off[n_shells] = (size_t)density->n_prims;
    }
    size_t total_nz_c = 0;
    for (int32_t mu = 0; mu < density->n_prims; ++mu) {
        const int32_t orig = prim_sort[mu].orig_idx;
        const int32_t small = orig >= n_prim_l;
        const int32_t local_mu = small ? (orig - n_prim_l) : orig;
        const double *src_re = small ? density->s_re : density->l_re;
        const double *src_im = small ? density->s_im : density->l_im;
        const size_t spinor_span = (size_t)(small ? n_prim_s : n_prim_l) * 2u;
        for (int32_t sp = 0; sp < 2; ++sp) {
            const size_t ch = (size_t)mu * 2u + (size_t)sp;
            density->nz_c_off[ch] = total_nz_c;
            for (int32_t ai = 0; ai < n_act; ++ai) {
                int32_t p = density->active_spinors[ai];
                size_t src = (size_t)p * spinor_span + (size_t)local_mu * 2u + (size_t)sp;
                if (src_re[src] != 0.0 || src_im[src] != 0.0) ++total_nz_c;
            }
        }
    }
    density->nz_c_off[n_ch] = total_nz_c;
    density->nz_c_ai = (int32_t *)malloc((total_nz_c > 0 ? total_nz_c : 1u) * sizeof(int32_t));
    density->nz_c_re = (double *)malloc((total_nz_c > 0 ? total_nz_c : 1u) * sizeof(double));
    density->nz_c_im = (double *)malloc((total_nz_c > 0 ? total_nz_c : 1u) * sizeof(double));
    if (!density->nz_c_ai || !density->nz_c_re || !density->nz_c_im) {
        free(prim_sort);
        free(is_active);
        free(spinor_to_act);
        status = QTAIM_ERR_NOMEM;
        goto cleanup;
    }
    size_t c_pos = 0;
    for (int32_t mu = 0; mu < density->n_prims; ++mu) {
        const int32_t orig = prim_sort[mu].orig_idx;
        const int32_t small = orig >= n_prim_l;
        const int32_t local_mu = small ? (orig - n_prim_l) : orig;
        const double *src_re = small ? density->s_re : density->l_re;
        const double *src_im = small ? density->s_im : density->l_im;
        const size_t spinor_span = (size_t)(small ? n_prim_s : n_prim_l) * 2u;
        for (int32_t sp = 0; sp < 2; ++sp) {
            for (int32_t ai = 0; ai < n_act; ++ai) {
                int32_t p = density->active_spinors[ai];
                size_t src = (size_t)p * spinor_span + (size_t)local_mu * 2u + (size_t)sp;
                if (src_re[src] != 0.0 || src_im[src] != 0.0) {
                    density->nz_c_ai[c_pos] = ai;
                    density->nz_c_re[c_pos] = src_re[src];
                    density->nz_c_im[c_pos] = src_im[src];
                    ++c_pos;
                }
            }
        }
    }
    free(prim_sort);
    free(is_active);
    density->prim_cmax = (double *)calloc(n_basis > 0 ? n_basis : 1u, sizeof(double));
    if (!density->prim_cmax) {
        free(spinor_to_act);
        status = QTAIM_ERR_NOMEM;
        goto cleanup;
    }
    for (int32_t mu = 0; mu < density->n_prims; ++mu) {
        double pmax = 0.0;
        for (int32_t sp = 0; sp < 2; ++sp) {
            const size_t ch = (size_t)mu * 2u + (size_t)sp;
            for (size_t m = density->nz_c_off[ch]; m < density->nz_c_off[ch + 1u]; ++m) {
                double v = fabs(density->nz_c_re[m]) + fabs(density->nz_c_im[m]);
                if (v > pmax) pmax = v;
            }
        }
        density->prim_cmax[mu] = pmax;
    }
    {
        enum { QTAIM_ACC_CHUNK_MAX = 32 };
        int32_t n_chunks = 0;
        for (int32_t sh = 0; sh < n_shells; ++sh) {
            size_t mu = density->shell_off[sh];
            const size_t se = density->shell_off[sh + 1];
            while (mu < se) {
                size_t ce = mu + 1u;
                while (ce < se && density->prim_comp_base[ce] == density->prim_comp_base[mu] &&
                       (ce - mu) < (size_t)QTAIM_ACC_CHUNK_MAX) {
                    ++ce;
                }
                ++n_chunks;
                mu = ce;
            }
        }
        density->n_acc_chunks = n_chunks;
        density->sh_chunk_off = (size_t *)calloc((size_t)n_shells + 1u, sizeof(size_t));
        density->chunk_prim_off = (size_t *)calloc((size_t)n_chunks + 1u, sizeof(size_t));
        density->chunk_comp_base = (uint8_t *)calloc((n_chunks > 0 ? (size_t)n_chunks : 1u), sizeof(uint8_t));
        density->chunk_act_off = (size_t *)calloc((size_t)n_chunks * 2u + 1u, sizeof(size_t));
        density->chunk_data_off = (size_t *)calloc((size_t)n_chunks * 2u + 1u, sizeof(size_t));
        int32_t *seen_ai = (int32_t *)calloc(n_act > 0 ? (size_t)n_act : 1u, sizeof(int32_t));
        int32_t *ai_to_row = (int32_t *)malloc((n_act > 0 ? (size_t)n_act : 1u) * sizeof(int32_t));
        if (!density->sh_chunk_off || !density->chunk_prim_off || !density->chunk_comp_base ||
            !density->chunk_act_off || !density->chunk_data_off || !seen_ai || !ai_to_row) {
            free(seen_ai); free(ai_to_row); free(spinor_to_act);
            status = QTAIM_ERR_NOMEM; goto cleanup;
        }
        for (int32_t ai = 0; ai < n_act; ++ai) ai_to_row[ai] = -1;
        int32_t c_idx = 0;
        for (int32_t sh = 0; sh < n_shells; ++sh) {
            density->sh_chunk_off[sh] = (size_t)c_idx;
            size_t mu = density->shell_off[sh];
            const size_t se = density->shell_off[sh + 1];
            while (mu < se) {
                size_t ce = mu + 1u;
                while (ce < se && density->prim_comp_base[ce] == density->prim_comp_base[mu] &&
                       (ce - mu) < (size_t)QTAIM_ACC_CHUNK_MAX) {
                    ++ce;
                }
                density->chunk_prim_off[c_idx] = mu;
                density->chunk_comp_base[c_idx] = density->prim_comp_base[mu];
                ++c_idx;
                mu = ce;
            }
        }
        density->sh_chunk_off[n_shells] = (size_t)c_idx;
        density->chunk_prim_off[n_chunks] = density->shell_off[n_shells];

        int32_t stamp = 1;
        size_t total_rows = 0, total_data = 0;
        for (int32_t c = 0; c < n_chunks; ++c) {
            const size_t pb = density->chunk_prim_off[c], pe = density->chunk_prim_off[c + 1];
            const size_t k = pe - pb;
            for (int32_t sp = 0; sp < 2; ++sp) {
                const size_t cs = (size_t)c * 2u + (size_t)sp;
                density->chunk_act_off[cs] = total_rows;
                density->chunk_data_off[cs] = total_data;
                size_t n_rows = 0;
                for (size_t mu = pb; mu < pe; ++mu) {
                    const size_t ch = mu * 2u + (size_t)sp;
                    for (size_t m = density->nz_c_off[ch]; m < density->nz_c_off[ch + 1u]; ++m) {
                        int32_t ai = density->nz_c_ai[m];
                        if (seen_ai[ai] != stamp) {
                            seen_ai[ai] = stamp;
                            ++n_rows;
                        }
                    }
                }
                ++stamp;
                total_rows += n_rows;
                total_data += n_rows * k;
            }
        }
        density->chunk_act_off[(size_t)n_chunks * 2u] = total_rows;
        density->chunk_data_off[(size_t)n_chunks * 2u] = total_data;
        density->chunk_ai = (int32_t *)malloc((total_rows > 0 ? total_rows : 1u) * sizeof(int32_t));
        density->chunk_c_re = (double *)calloc((total_data > 0 ? total_data : 1u), sizeof(double));
        density->chunk_c_im = (double *)calloc((total_data > 0 ? total_data : 1u), sizeof(double));
        density->chunk_row_re_max = (double *)calloc((total_rows > 0 ? total_rows : 1u), sizeof(double));
        density->chunk_row_im_max = (double *)calloc((total_rows > 0 ? total_rows : 1u), sizeof(double));
        if (!density->chunk_ai || !density->chunk_c_re || !density->chunk_c_im ||
            !density->chunk_row_re_max || !density->chunk_row_im_max) {
            free(seen_ai); free(ai_to_row); free(spinor_to_act);
            status = QTAIM_ERR_NOMEM; goto cleanup;
        }
        for (int32_t c = 0; c < n_chunks; ++c) {
            const size_t pb = density->chunk_prim_off[c], pe = density->chunk_prim_off[c + 1];
            const size_t k = pe - pb;
            for (int32_t sp = 0; sp < 2; ++sp) {
                const size_t cs = (size_t)c * 2u + (size_t)sp;
                const size_t row_beg = density->chunk_act_off[cs];
                const size_t row_end = density->chunk_act_off[cs + 1u];
                const size_t n_rows = row_end - row_beg;
                if (n_rows == 0) continue;
                const size_t data_beg = density->chunk_data_off[cs];
                size_t pos = 0;
                for (size_t mu = pb; mu < pe; ++mu) {
                    const size_t ch = mu * 2u + (size_t)sp;
                    for (size_t m = density->nz_c_off[ch]; m < density->nz_c_off[ch + 1u]; ++m) {
                        int32_t ai = density->nz_c_ai[m];
                        if (seen_ai[ai] != stamp) {
                            seen_ai[ai] = stamp;
                            density->chunk_ai[row_beg + pos++] = ai;
                        }
                    }
                }
                ++stamp;
                if (n_rows > 1u) {
                    qsort(&density->chunk_ai[row_beg], n_rows, sizeof(int32_t), qtaim_wfx_4c_cmp_i32);
                }
                for (size_t r = 0; r < n_rows; ++r) ai_to_row[density->chunk_ai[row_beg + r]] = (int32_t)r;
                for (size_t mu = pb; mu < pe; ++mu) {
                    const size_t j = mu - pb;
                    const size_t ch = mu * 2u + (size_t)sp;
                    for (size_t m = density->nz_c_off[ch]; m < density->nz_c_off[ch + 1u]; ++m) {
                        int32_t r = ai_to_row[density->nz_c_ai[m]];
                        density->chunk_c_re[data_beg + (size_t)r * k + j] = density->nz_c_re[m];
                        density->chunk_c_im[data_beg + (size_t)r * k + j] = density->nz_c_im[m];
                    }
                }
                for (size_t r = 0; r < n_rows; ++r) ai_to_row[density->chunk_ai[row_beg + r]] = -1;
                for (size_t r = 0; r < n_rows; ++r) {
                    double rm = 0.0, im = 0.0;
                    const double *rr = &density->chunk_c_re[data_beg + r * k];
                    const double *ri = &density->chunk_c_im[data_beg + r * k];
                    for (size_t j = 0; j < k; ++j) {
                        double ar = fabs(rr[j]), ai = fabs(ri[j]);
                        if (ar > rm) rm = ar;
                        if (ai > im) im = ai;
                    }
                    density->chunk_row_re_max[row_beg + r] = rm;
                    density->chunk_row_im_max[row_beg + r] = im;
                }
            }
        }
        free(seen_ai);
        free(ai_to_row);
    }
    size_t nk = 0;
    for (int32_t p = 0; p < n_spinors; ++p) {
        for (int32_t q = 0; q < n_spinors; ++q) {
            size_t d = (size_t)p * (size_t)n_spinors + (size_t)q;
            if (density->d_re[d] != 0.0 || density->d_im[d] != 0.0) {
                density->nz_p[nk] = p;
                density->nz_q[nk] = q;
                density->nz_ai_p[nk] = spinor_to_act[p];
                density->nz_ai_q[nk] = spinor_to_act[q];
                density->nz_re[nk] = density->d_re[d];
                density->nz_im[nk] = density->d_im[d];
                ++nk;
            }
        }
    }
    if (density->has_active_2rdm && density->k2_act_spinors) {
        for (int32_t u = 0; u < density->n_k2_act; ++u) {
            density->k2_act_spinors[u] = spinor_to_act[density->k2_act_spinors[u]];
        }
    }
    free(spinor_to_act);
    {
        qtaim_em_target em = qtaim_wfx_bind_4c_em(density);
        int32_t em_rc = qtaim_wfx_parse_em_extensions(buf, len, &em);
        if (em_rc != QTAIM_OK) {
            status = em_rc;
            goto cleanup;
        }
    }

cleanup:
    free(charges); free(l_exp); free(s_exp);
    free(l_center); free(s_center); free(l_type); free(s_type);
    free(d_re); free(d_im);
    if (status != QTAIM_OK) {
        qtaim_wfx_4c_destroy_members(density);
        density = NULL;
    }
    if (status_out) *status_out = status;
    return density;
}

static qtaim_wfx_4c_density *qtaim_wfx_4c_load_buffer_frame(
    const char *raw_buf, size_t raw_len, int32_t frame_index,
    int32_t wfx_state, const char *density_kind, qtaim_wfx_frame_meta *meta_out, int32_t *status_out)
{
    if (status_out) *status_out = QTAIM_OK;
    if (!qtaim_wfx_is_four_component(raw_buf)) {
        if (status_out) *status_out = QTAIM_ERR_UNSUPPORTED;
        return NULL;
    }
    if (!qtaim_wfx_is_complete(raw_buf)) {
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    char *mat_buf = NULL;
    size_t mat_len = 0;
    const char *buf = raw_buf;
    size_t len = raw_len;
    qtaim_wfx_frame_meta local_meta = {0};
    int has_frames = qtaim_wfx_has_frames(raw_buf);
    if (has_frames) {
        int32_t frc = qtaim_wfx_materialize_frame(raw_buf, raw_len, frame_index, &mat_buf, &mat_len,
                                                  &local_meta, status_out);
        if (frc != QTAIM_OK) return NULL;
        buf = mat_buf;
        len = mat_len;
    } else if (frame_index != 0) {
        if (status_out) *status_out = QTAIM_ERR_RANGE;
        return NULL;
    }
    qtaim_wfx_4c_density *density = qtaim_wfx_4c_parse_file(buf, len, wfx_state, density_kind, status_out);
    if (density) {
        density->em_frame_index = has_frames ? frame_index : 0;
        if (has_frames && !strstr(buf, "<Time Step Index>")) {
            density->em_time_step_index = local_meta.time_step_index;
        }
        if (meta_out) {
            meta_out->frame_index = density->em_frame_index;
            meta_out->time_step_index = density->em_time_step_index;
            meta_out->time_au = density->em_time_au;
            meta_out->has_nuclear_velocities = density->nuclear_vel != NULL;
            meta_out->has_external_field = density->em_has_field_frame;
        }
    }
    free(mat_buf);
    return density;
}

qtaim_wfx_4c_density *qtaim_wfx_4c_density_load_state(
    const char *wfx_path, int32_t wfx_state, const char *density_kind, int32_t *status_out)
{
    if (status_out) *status_out = QTAIM_OK;
    if (!wfx_path || wfx_state < 1 || !density_kind || !*density_kind || strlen(density_kind) >= 64) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    for (const char *p = density_kind; *p; ++p) {
        if (isspace((unsigned char)*p) || *p == '<' || *p == '>') {
            if (status_out) *status_out = QTAIM_ERR_ARG;
            return NULL;
        }
    }
    size_t len = 0;
    char *buf = qtaim_wfx_read_entire_file(wfx_path, &len, status_out);
    if (!buf) return NULL;
    qtaim_wfx_4c_density *density = qtaim_wfx_4c_load_buffer_frame(
        buf, len, 0, wfx_state, density_kind, NULL, status_out);
    free(buf);
    return density;
}

void qtaim_wfx_4c_density_destroy(qtaim_wfx_4c_density *density)
{
    qtaim_wfx_4c_destroy_members(density);
}

int32_t qtaim_wfx_4c_density_get_state(
    const qtaim_wfx_4c_density *density, int32_t *wfx_state_out, char *density_kind_out,
    int32_t density_kind_capacity, int32_t *source_root_out, int32_t *source_symmetry_out,
    double *electron_count_out, double *rdm_trace_out)
{
    if (!density || !wfx_state_out || !density_kind_out || density_kind_capacity < 1 || !source_root_out ||
        !source_symmetry_out || !electron_count_out || !rdm_trace_out) return QTAIM_ERR_ARG;
    size_t kind_len = strlen(density->density_kind) + 1;
    if (kind_len > (size_t)density_kind_capacity) return QTAIM_ERR_RANGE;
    *wfx_state_out = density->wfx_state;
    memcpy(density_kind_out, density->density_kind, kind_len);
    *source_root_out = density->source_root;
    *source_symmetry_out = density->source_symmetry;
    *electron_count_out = density->electron_count;
    *rdm_trace_out = density->rdm_trace;
    return QTAIM_OK;
}

int32_t qtaim_wfx_4c_density_get_rdm(const qtaim_wfx_4c_density *density, int32_t *n_spinors_out, int32_t capacity,
                                     double *re_out, double *im_out)
{
    if (!density || !n_spinors_out || (!re_out != !im_out)) return QTAIM_ERR_ARG;
    *n_spinors_out = density->n_spinors;
    if (!re_out) return QTAIM_OK;
    size_t nn = (size_t)density->n_spinors * (size_t)density->n_spinors;
    if (capacity < 0 || (size_t)capacity < nn) return QTAIM_ERR_RANGE;
    memcpy(re_out, density->d_re, nn * sizeof(double));
    memcpy(im_out, density->d_im, nn * sizeof(double));
    return QTAIM_OK;
}

int32_t qtaim_wfx_4c_density_xc_info(
    const qtaim_wfx_4c_density *density, int32_t *xc_tier_out, double *trunc_residual_out, double *lambda_c_out)
{
    if (!density) return QTAIM_ERR_ARG;
    if (xc_tier_out) *xc_tier_out = density->pair_unavailable ? QTAIM_XC_UNAVAILABLE : density->xc_tier;
    if (trunc_residual_out) *trunc_residual_out = density->pair_unavailable ? NAN : 0.0;
    if (lambda_c_out) *lambda_c_out = 0.0;
    return QTAIM_OK;
}

static void qtaim_wfx_4c_monom_poly1d(int k, double alpha, double x, int32_t deriv_order, double out[3])
{
    double xp = 1.0, xm1 = 0.0, xm2 = 0.0;
    for (int i = 0; i < k; ++i) {
        xm2 = xm1;
        xm1 = xp;
        xp *= x;
    }
    out[0] = xp;
    if (deriv_order >= 1) {
        out[1] = (k > 0 ? (double)k * xm1 : 0.0) - 2.0 * alpha * x * xp;
    }
    if (deriv_order >= 2) {
        out[2] = (k > 1 ? (double)(k * (k - 1)) * xm2 : 0.0)
                 - 2.0 * alpha * (double)(2 * k + 1) * xp
                 + 4.0 * alpha * alpha * x * x * xp;
    }
}

static void qtaim_wfx_4c_fill_poly1d(double x, double alpha, int32_t deriv_order,
                                      double tab[QTAIM_MAX_PRIM_L + 1][3])
{
    const double a2 = 2.0 * alpha;
    const double a4x2 = 4.0 * alpha * alpha * x * x;
    double xm2 = 0.0, xm1 = 0.0, xp = 1.0;
    for (int k = 0; k <= QTAIM_MAX_PRIM_L; ++k) {
        tab[k][0] = xp;
        if (deriv_order >= 1) {
            tab[k][1] = (k > 0 ? (double)k * xm1 : 0.0) - a2 * x * xp;
        }
        if (deriv_order >= 2) {
            tab[k][2] = (k > 1 ? (double)(k * (k - 1)) * xm2 : 0.0)
                        - a2 * (double)(2 * k + 1) * xp
                        + a4x2 * xp;
        }
        xm2 = xm1;
        xm1 = xp;
        xp *= x;
    }
}

static inline size_t qtaim_wfx_4c_act_jet_index(int32_t act_idx, int32_t component, int32_t jet, int32_t n_jets)
{
    return (((size_t)act_idx * 4u + (size_t)component) * (size_t)n_jets + (size_t)jet);
}

/* Return Re[D * conjugate(A) * B] using paired real and imaginary components. */
static inline double qtaim_wfx_4c_density_product(double d_re, double d_im,
                                                    double a_re, double a_im, double b_re, double b_im)
{
    double ab_re = a_re * b_re + a_im * b_im;
    double ab_im = a_re * b_im - a_im * b_re;
    return d_re * ab_re - d_im * ab_im;
}

static int qtaim_wfx_4c_scratch_doubles(const qtaim_wfx_4c_density *density, size_t *scratch_out)
{
    size_t active = 0;
    if (!density || !scratch_out) return 0;
    int32_t n_act = density->n_active_spinors > 0 ? density->n_active_spinors : 1;
    if (!qtaim_wfx_4c_mul_size((size_t)n_act, 80, &active)) return 0;
    *scratch_out = active;
    return 1;
}

static void qtaim_wfx_4c_accum_jets(
    const qtaim_wfx_4c_density *density, const double xyz[3], int32_t deriv_order,
    double *psi_re, double *psi_im)
{
    const int32_t n_shells = density->n_shells;
    const int32_t n_act = density->n_active_spinors;
    const int32_t n_jets = deriv_order == 0 ? 1 : (deriv_order == 1 ? 4 : 10);
    const size_t spinor_stride = (size_t)n_act * 4u * (size_t)n_jets;
    memset(psi_re, 0, spinor_stride * sizeof(double));
    memset(psi_im, 0, spinor_stride * sizeof(double));

    double tx[QTAIM_MAX_PRIM_L + 1][3], ty[QTAIM_MAX_PRIM_L + 1][3], tz[QTAIM_MAX_PRIM_L + 1][3];
    double b_mat[32][10];
    for (int32_t sh = 0; sh < n_shells; ++sh) {
        const size_t sb = density->shell_off[sh];
        const qtaim_prim_term *rep = &density->terms[sb];
        const double last_a = rep->alpha;
        const double dx = xyz[0] - rep->center[0];
        const double dy = xyz[1] - rep->center[1];
        const double dz = xyz[2] - rep->center[2];
        const double r2 = dx * dx + dy * dy + dz * dz;
        if (isfinite(r2) && last_a * r2 > 80.0) continue;
        const double e_env = exp(-last_a * r2);
        if (e_env == 0.0) continue;
        int poly_ready = 0;

        const size_t ch_beg = density->sh_chunk_off[sh];
        const size_t ch_end = density->sh_chunk_off[sh + 1];
        for (size_t c = ch_beg; c < ch_end; ++c) {
            const size_t pb = density->chunk_prim_off[c];
            const size_t pe = density->chunk_prim_off[c + 1];
            const size_t k = pe - pb;
            double bmax_c = 0.0;
            double chunk_bm = 0.0;
            for (size_t j = 0; j < k; ++j) {
                const size_t mu = pb + j;
                const qtaim_prim_term *term = &density->terms[mu];
                const double *px, *py, *pz;
                double jx[3], jy[3], jz[3];
                int32_t lx = term->exp_xyz[0], ly = term->exp_xyz[1], lz = term->exp_xyz[2];
                if (lx <= QTAIM_MAX_PRIM_L && ly <= QTAIM_MAX_PRIM_L && lz <= QTAIM_MAX_PRIM_L) {
                    if (!poly_ready) {
                        qtaim_wfx_4c_fill_poly1d(dx, last_a, deriv_order, tx);
                        qtaim_wfx_4c_fill_poly1d(dy, last_a, deriv_order, ty);
                        qtaim_wfx_4c_fill_poly1d(dz, last_a, deriv_order, tz);
                        poly_ready = 1;
                    }
                    px = tx[lx]; py = ty[ly]; pz = tz[lz];
                } else {
                    qtaim_wfx_4c_monom_poly1d(lx, last_a, dx, deriv_order, jx);
                    qtaim_wfx_4c_monom_poly1d(ly, last_a, dy, deriv_order, jy);
                    qtaim_wfx_4c_monom_poly1d(lz, last_a, dz, deriv_order, jz);
                    px = jx; py = jy; pz = jz;
                }
                double * restrict bv = b_mat[j];
                double bm = 0.0;
                bv[0] = (px[0] * py[0] * pz[0]) * e_env;
                if (fabs(bv[0]) > bm) bm = fabs(bv[0]);
                if (deriv_order >= 1) {
                    bv[1] = (px[1] * py[0] * pz[0]) * e_env;
                    bv[2] = (px[0] * py[1] * pz[0]) * e_env;
                    bv[3] = (px[0] * py[0] * pz[1]) * e_env;
                    for (int q = 1; q < 4; ++q) { double av = fabs(bv[q]); if (av > bm) bm = av; }
                }
                if (deriv_order >= 2) {
                    bv[4] = (px[2] * py[0] * pz[0]) * e_env;
                    bv[5] = (px[1] * py[1] * pz[0]) * e_env;
                    bv[6] = (px[1] * py[0] * pz[1]) * e_env;
                    bv[7] = (px[0] * py[2] * pz[0]) * e_env;
                    bv[8] = (px[0] * py[1] * pz[1]) * e_env;
                    bv[9] = (px[0] * py[0] * pz[2]) * e_env;
                    for (int q = 4; q < 10; ++q) { double av = fabs(bv[q]); if (av > bm) bm = av; }
                }
                if (bm > chunk_bm) chunk_bm = bm;
                const double w = bm * density->prim_cmax[mu];
                if (w > bmax_c) bmax_c = w;
            }
            if (bmax_c <= 1e-18) continue;

            const int32_t comp_base = (int32_t)density->chunk_comp_base[c];
            if (deriv_order == 2) {
                for (int32_t sp = 0; sp < 2; ++sp) {
                    const size_t cs = c * 2u + (size_t)sp;
                    const size_t rb = density->chunk_act_off[cs];
                    const size_t re_idx = density->chunk_act_off[cs + 1u];
                    if (rb == re_idx) continue;
                    const size_t db = density->chunk_data_off[cs];
                    const size_t comp_off = (size_t)(comp_base + sp) * 10u;
                    const double * restrict cr_base = density->chunk_c_re + db;
                    const double * restrict ci_base = density->chunk_c_im + db;
                    const double * restrict rmax_re = density->chunk_row_re_max;
                    const double * restrict rmax_im = density->chunk_row_im_max;
                    if (k == 1u) {
                        const double * restrict bv = b_mat[0];
                        for (size_t r = rb; r < re_idx; ++r) {
                            const int do_re = (chunk_bm * rmax_re[r]) > 1e-19;
                            const int do_im = (chunk_bm * rmax_im[r]) > 1e-19;
                            if (!do_re && !do_im) continue;
                            const size_t base = (size_t)density->chunk_ai[r] * 40u + comp_off;
                            if (do_re) {
                                const double cr0 = cr_base[r - rb];
                                double * restrict dst_re = psi_re + base;
                                for (int32_t q = 0; q < 10; ++q) dst_re[q] += cr0 * bv[q];
                            }
                            if (do_im) {
                                const double ci0 = ci_base[r - rb];
                                double * restrict dst_im = psi_im + base;
                                for (int32_t q = 0; q < 10; ++q) dst_im[q] += ci0 * bv[q];
                            }
                        }
                    } else {
                        for (size_t r = rb; r < re_idx; ++r) {
                            const int do_re = (chunk_bm * rmax_re[r]) > 1e-19;
                            const int do_im = (chunk_bm * rmax_im[r]) > 1e-19;
                            if (!do_re && !do_im) continue;
                            const size_t base = (size_t)density->chunk_ai[r] * 40u + comp_off;
                            if (do_re) {
                                const double * restrict cr = cr_base + (r - rb) * k;
                                double ar0 = 0.0, ar1 = 0.0, ar2 = 0.0, ar3 = 0.0, ar4 = 0.0;
                                double ar5 = 0.0, ar6 = 0.0, ar7 = 0.0, ar8 = 0.0, ar9 = 0.0;
                                for (size_t j = 0; j < k; ++j) {
                                    const double crj = cr[j];
                                    const double * restrict bv = b_mat[j];
                                    ar0 += crj * bv[0]; ar1 += crj * bv[1]; ar2 += crj * bv[2];
                                    ar3 += crj * bv[3]; ar4 += crj * bv[4]; ar5 += crj * bv[5];
                                    ar6 += crj * bv[6]; ar7 += crj * bv[7]; ar8 += crj * bv[8];
                                    ar9 += crj * bv[9];
                                }
                                double * restrict dst_re = psi_re + base;
                                dst_re[0] += ar0; dst_re[1] += ar1; dst_re[2] += ar2; dst_re[3] += ar3; dst_re[4] += ar4;
                                dst_re[5] += ar5; dst_re[6] += ar6; dst_re[7] += ar7; dst_re[8] += ar8; dst_re[9] += ar9;
                            }
                            if (do_im) {
                                const double * restrict ci = ci_base + (r - rb) * k;
                                double ai0 = 0.0, ai1 = 0.0, ai2 = 0.0, ai3 = 0.0, ai4 = 0.0;
                                double ai5 = 0.0, ai6 = 0.0, ai7 = 0.0, ai8 = 0.0, ai9 = 0.0;
                                for (size_t j = 0; j < k; ++j) {
                                    const double cij = ci[j];
                                    const double * restrict bv = b_mat[j];
                                    ai0 += cij * bv[0]; ai1 += cij * bv[1]; ai2 += cij * bv[2];
                                    ai3 += cij * bv[3]; ai4 += cij * bv[4]; ai5 += cij * bv[5];
                                    ai6 += cij * bv[6]; ai7 += cij * bv[7]; ai8 += cij * bv[8];
                                    ai9 += cij * bv[9];
                                }
                                double * restrict dst_im = psi_im + base;
                                dst_im[0] += ai0; dst_im[1] += ai1; dst_im[2] += ai2; dst_im[3] += ai3; dst_im[4] += ai4;
                                dst_im[5] += ai5; dst_im[6] += ai6; dst_im[7] += ai7; dst_im[8] += ai8; dst_im[9] += ai9;
                            }
                        }
                    }
                }
            } else if (deriv_order == 1) {
                for (int32_t sp = 0; sp < 2; ++sp) {
                    const size_t cs = c * 2u + (size_t)sp;
                    const size_t rb = density->chunk_act_off[cs];
                    const size_t re_idx = density->chunk_act_off[cs + 1u];
                    if (rb == re_idx) continue;
                    const size_t db = density->chunk_data_off[cs];
                    const size_t comp_off = (size_t)(comp_base + sp) * 4u;
                    const double * restrict cr_base = density->chunk_c_re + db;
                    const double * restrict ci_base = density->chunk_c_im + db;
                    const double * restrict rmax_re = density->chunk_row_re_max;
                    const double * restrict rmax_im = density->chunk_row_im_max;
                    for (size_t r = rb; r < re_idx; ++r) {
                        const int do_re = (chunk_bm * rmax_re[r]) > 1e-19;
                        const int do_im = (chunk_bm * rmax_im[r]) > 1e-19;
                        if (!do_re && !do_im) continue;
                        const size_t base = (size_t)density->chunk_ai[r] * 16u + comp_off;
                        if (do_re) {
                            const double * restrict cr = cr_base + (r - rb) * k;
                            double ar0 = 0.0, ar1 = 0.0, ar2 = 0.0, ar3 = 0.0;
                            for (size_t j = 0; j < k; ++j) {
                                const double crj = cr[j];
                                const double * restrict bv = b_mat[j];
                                ar0 += crj * bv[0]; ar1 += crj * bv[1];
                                ar2 += crj * bv[2]; ar3 += crj * bv[3];
                            }
                            double * restrict dst_re = psi_re + base;
                            dst_re[0] += ar0; dst_re[1] += ar1; dst_re[2] += ar2; dst_re[3] += ar3;
                        }
                        if (do_im) {
                            const double * restrict ci = ci_base + (r - rb) * k;
                            double ai0 = 0.0, ai1 = 0.0, ai2 = 0.0, ai3 = 0.0;
                            for (size_t j = 0; j < k; ++j) {
                                const double cij = ci[j];
                                const double * restrict bv = b_mat[j];
                                ai0 += cij * bv[0]; ai1 += cij * bv[1];
                                ai2 += cij * bv[2]; ai3 += cij * bv[3];
                            }
                            double * restrict dst_im = psi_im + base;
                            dst_im[0] += ai0; dst_im[1] += ai1; dst_im[2] += ai2; dst_im[3] += ai3;
                        }
                    }
                }
            } else {
                for (int32_t sp = 0; sp < 2; ++sp) {
                    const size_t cs = c * 2u + (size_t)sp;
                    const size_t rb = density->chunk_act_off[cs];
                    const size_t re_idx = density->chunk_act_off[cs + 1u];
                    if (rb == re_idx) continue;
                    const size_t db = density->chunk_data_off[cs];
                    const size_t comp_off = (size_t)(comp_base + sp);
                    const double * restrict cr_base = density->chunk_c_re + db;
                    const double * restrict ci_base = density->chunk_c_im + db;
                    const double * restrict rmax_re = density->chunk_row_re_max;
                    const double * restrict rmax_im = density->chunk_row_im_max;
                    for (size_t r = rb; r < re_idx; ++r) {
                        const int do_re = (chunk_bm * rmax_re[r]) > 1e-19;
                        const int do_im = (chunk_bm * rmax_im[r]) > 1e-19;
                        if (!do_re && !do_im) continue;
                        const size_t base = (size_t)density->chunk_ai[r] * 4u + comp_off;
                        if (do_re) {
                            const double * restrict cr = cr_base + (r - rb) * k;
                            double ar0 = 0.0;
                            for (size_t j = 0; j < k; ++j) ar0 += cr[j] * b_mat[j][0];
                            psi_re[base] += ar0;
                        }
                        if (do_im) {
                            const double * restrict ci = ci_base + (r - rb) * k;
                            double ai0 = 0.0;
                            for (size_t j = 0; j < k; ++j) ai0 += ci[j] * b_mat[j][0];
                            psi_im[base] += ai0;
                        }
                    }
                }
            }
        }
    }
}

QTAIM_INTERNAL int32_t qtaim_wfx_4c_eval_amplitudes(
    const qtaim_wfx_4c_density *density, const double xyz[3],
    double *psi_re_out, double *psi_im_out, double *chi_buf)
{
    (void)chi_buf;
    if (!density || !xyz || !psi_re_out || !psi_im_out) return QTAIM_ERR_ARG;
    if (!qtaim_coords_ok(xyz, 3)) return QTAIM_ERR_RANGE;
    if (density->n_active_spinors <= 0) return QTAIM_OK;
    qtaim_wfx_4c_accum_jets(density, xyz, 0, psi_re_out, psi_im_out);
    return QTAIM_OK;
}

int32_t qtaim_wfx_4c_density_eval_pair_density(
    const qtaim_wfx_4c_density *density, qtaim_int n_pts,
    const double *r1_xyz_bohr, const double *r2_xyz_bohr,
    double *rho2_out, double *rho2_hartree_out, double *rho2_xc_out)
{
    if (!density || n_pts < 0 || (n_pts > 0 && (!r1_xyz_bohr || !r2_xyz_bohr))) return QTAIM_ERR_ARG;
    if (density->pair_unavailable || density->xc_tier == QTAIM_XC_UNAVAILABLE) return QTAIM_ERR_UNSUPPORTED;
    if (n_pts == 0) return QTAIM_OK;
    for (qtaim_int i = 0; i < n_pts; ++i) {
        if (!qtaim_coords_ok(&r1_xyz_bohr[3 * i], 3) || !qtaim_coords_ok(&r2_xyz_bohr[3 * i], 3)) {
            return QTAIM_ERR_RANGE;
        }
    }
    const int32_t n_act = density->n_active_spinors;
    if (n_act <= 0) {
        for (qtaim_int i = 0; i < n_pts; ++i) {
            if (rho2_out) rho2_out[i] = 0.0;
            if (rho2_hartree_out) rho2_hartree_out[i] = 0.0;
            if (rho2_xc_out) rho2_xc_out[i] = 0.0;
        }
        return QTAIM_OK;
    }
    const size_t stride = (size_t)n_act * 4u;
    const size_t nk = density->has_active_2rdm ? (size_t)density->n_k2_act : 0u;
    double *psi1_r = (double *)malloc(stride * sizeof(double));
    double *psi1_i = (double *)malloc(stride * sizeof(double));
    double *psi2_r = (double *)malloc(stride * sizeof(double));
    double *psi2_i = (double *)malloc(stride * sizeof(double));
    double *A_re = nk ? (double *)calloc(nk * nk, sizeof(double)) : NULL;
    double *A_im = nk ? (double *)calloc(nk * nk, sizeof(double)) : NULL;
    double *B_re = nk ? (double *)calloc(nk * nk, sizeof(double)) : NULL;
    double *B_im = nk ? (double *)calloc(nk * nk, sizeof(double)) : NULL;
    if (!psi1_r || !psi1_i || !psi2_r || !psi2_i || (nk && (!A_re || !A_im || !B_re || !B_im))) {
        free(psi1_r); free(psi1_i); free(psi2_r); free(psi2_i);
        free(A_re); free(A_im); free(B_re); free(B_im);
        return QTAIM_ERR_NOMEM;
    }

    for (qtaim_int idx = 0; idx < n_pts; ++idx) {
        qtaim_wfx_4c_accum_jets(density, &r1_xyz_bohr[3 * idx], 0, psi1_r, psi1_i);
        qtaim_wfx_4c_accum_jets(density, &r2_xyz_bohr[3 * idx], 0, psi2_r, psi2_i);
        double rho1 = 0.0, rho2 = 0.0;
        double M_re[4][4] = {{0.0}}, M_im[4][4] = {{0.0}};
        for (size_t k = 0; k < density->n_nz; ++k) {
            int32_t p = density->nz_ai_p[k], q = density->nz_ai_q[k];
            double dr = density->nz_re[k], di = density->nz_im[k];
            const size_t pb = (size_t)p * 4u, qb = (size_t)q * 4u, sb = qb;
            for (int32_t c1 = 0; c1 < 4; ++c1) {
                double p1r = psi1_r[pb + c1], p1i = psi1_i[pb + c1];
                double q1r = psi1_r[qb + c1], q1i = psi1_i[qb + c1];
                double p2r = psi2_r[pb + c1], p2i = psi2_i[pb + c1];
                double q2r = psi2_r[qb + c1], q2i = psi2_i[qb + c1];
                rho1 += qtaim_wfx_4c_density_product(dr, di, p1r, p1i, q1r, q1i);
                rho2 += qtaim_wfx_4c_density_product(dr, di, p2r, p2i, q2r, q2i);
                /* M[c1][c2] += D_{ps} * conj(psi1[p,c1]) * psi2[s,c2] */
                double dp1r = dr * p1r + di * p1i;
                double dp1i = di * p1r - dr * p1i;
                for (int32_t c2 = 0; c2 < 4; ++c2) {
                    double s2r = psi2_r[sb + c2], s2i = psi2_i[sb + c2];
                    M_re[c1][c2] += dp1r * s2r - dp1i * s2i;
                    M_im[c1][c2] += dp1r * s2i + dp1i * s2r;
                }
            }
        }
        double hartree = rho1 * rho2;
        double x_term = 0.0;
        for (int32_t c1 = 0; c1 < 4; ++c1) {
            for (int32_t c2 = 0; c2 < 4; ++c2) {
                x_term -= M_re[c1][c2] * M_re[c1][c2] + M_im[c1][c2] * M_im[c1][c2];
            }
        }
        double cum = 0.0;
        if (nk > 0) {
            for (size_t u = 0; u < nk; ++u) {
                int32_t pu = density->k2_act_spinors[u];
                const double *p1r = psi1_r + (size_t)pu * 4u, *p1i = psi1_i + (size_t)pu * 4u;
                const double *p2r = psi2_r + (size_t)pu * 4u, *p2i = psi2_i + (size_t)pu * 4u;
                for (size_t v = 0; v < nk; ++v) {
                    int32_t pv = density->k2_act_spinors[v];
                    const double *q1r = psi1_r + (size_t)pv * 4u, *q1i = psi1_i + (size_t)pv * 4u;
                    const double *q2r = psi2_r + (size_t)pv * 4u, *q2i = psi2_i + (size_t)pv * 4u;
                    double a_r = 0.0, a_i = 0.0, b_r = 0.0, b_i = 0.0;
                    for (int32_t c = 0; c < 4; ++c) {
                        a_r += p1r[c] * q1r[c] + p1i[c] * q1i[c];
                        a_i += p1r[c] * q1i[c] - p1i[c] * q1r[c];
                        b_r += p2r[c] * q2r[c] + p2i[c] * q2i[c];
                        b_i += p2r[c] * q2i[c] - p2i[c] * q2r[c];
                    }
                    A_re[u * nk + v] = a_r; A_im[u * nk + v] = a_i;
                    B_re[u * nk + v] = b_r; B_im[u * nk + v] = b_i;
                }
            }
            for (size_t x = 0; x < nk; ++x) {
                for (size_t y = 0; y < nk; ++y) {
                    double t_r = 0.0, t_i = 0.0;
                    for (size_t u = 0; u < nk; ++u) {
                        for (size_t v = 0; v < nk; ++v) {
                            size_t uv = u * nk + v;
                            size_t i4 = (uv * nk + x) * nk + y;
                            double lr = density->k2_cum_re[i4], li = density->k2_cum_im[i4];
                            if (lr == 0.0 && li == 0.0) continue;
                            double ar = A_re[uv], ai = A_im[uv];
                            t_r += lr * ar - li * ai;
                            t_i += lr * ai + li * ar;
                        }
                    }
                    size_t xy = x * nk + y;
                    cum += t_r * B_re[xy] - t_i * B_im[xy];
                }
            }
        }
        double xc = x_term + cum;
        if (rho2_hartree_out) rho2_hartree_out[idx] = hartree;
        if (rho2_xc_out) rho2_xc_out[idx] = xc;
        if (rho2_out) rho2_out[idx] = hartree + xc;
    }

    free(psi1_r); free(psi1_i); free(psi2_r); free(psi2_i);
    free(A_re); free(A_im); free(B_re); free(B_im);
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_density_eval_internal(
    const qtaim_wfx_4c_density *density, const double xyz[3], int32_t deriv_order, double *scratch,
    double *rho_out, double grad_out[3], double hess_out[9])
{
    if (!density || !xyz || !scratch || !rho_out || deriv_order < 0 || deriv_order > 2 ||
        (deriv_order >= 1 && !grad_out) || (deriv_order >= 2 && !hess_out)) return QTAIM_ERR_ARG;
    if (!qtaim_coords_ok(xyz, 3)) return QTAIM_ERR_RANGE;
    const int32_t n_act = density->n_active_spinors;
    if (n_act <= 0) {
        *rho_out = 0.0;
        if (grad_out && deriv_order >= 1) memset(grad_out, 0, 3 * sizeof(double));
        if (hess_out && deriv_order >= 2) memset(hess_out, 0, 9 * sizeof(double));
        return QTAIM_OK;
    }

    const int32_t n_jets = deriv_order == 0 ? 1 : (deriv_order == 1 ? 4 : 10);
    const size_t spinor_stride = (size_t)n_act * 4u * (size_t)n_jets;
    double *psi_re = scratch;
    double *psi_im = scratch + spinor_stride;
    qtaim_wfx_4c_accum_jets(density, xyz, deriv_order, psi_re, psi_im);

    static const int32_t second_comp[3][3] = {{4, 5, 6}, {5, 7, 8}, {6, 8, 9}};
    double rho = 0.0, gradient[3] = {0.0, 0.0, 0.0}, hessian[9] = {0.0};
    for (size_t k = 0; k < density->n_nz; ++k) {
        int32_t p = density->nz_ai_p[k];
        int32_t q = density->nz_ai_q[k];
        double d_re = density->nz_re[k];
        double d_im = density->nz_im[k];
        if (p == q && d_im == 0.0) {
            for (int32_t component = 0; component < 4; ++component) {
                size_t p_base = ((size_t)p * 4u + (size_t)component) * (size_t)n_jets;
                const double *pr = psi_re + p_base;
                const double *pi = psi_im + p_base;
                rho += d_re * (pr[0] * pr[0] + pi[0] * pi[0]);
                if (deriv_order >= 1) {
                    const double two_d = 2.0 * d_re;
                    for (int32_t axis = 0; axis < 3; ++axis) {
                        gradient[axis] += two_d * (pr[axis + 1] * pr[0] + pi[axis + 1] * pi[0]);
                    }
                    if (deriv_order >= 2) {
                        for (int32_t i = 0; i < 3; ++i) {
                            for (int32_t j = i; j < 3; ++j) {
                                int32_t s = second_comp[i][j];
                                double contribution = two_d * (pr[s] * pr[0] + pi[s] * pi[0] +
                                                               pr[i + 1] * pr[j + 1] + pi[i + 1] * pi[j + 1]);
                                hessian[3 * i + j] += contribution;
                                if (i != j) hessian[3 * j + i] += contribution;
                            }
                        }
                    }
                }
            }
            continue;
        }
        for (int32_t component = 0; component < 4; ++component) {
            size_t p0 = qtaim_wfx_4c_act_jet_index(p, component, 0, n_jets);
            size_t q0 = qtaim_wfx_4c_act_jet_index(q, component, 0, n_jets);
            rho += qtaim_wfx_4c_density_product(d_re, d_im, psi_re[p0], psi_im[p0], psi_re[q0], psi_im[q0]);
            if (deriv_order >= 1) {
                for (int32_t axis = 0; axis < 3; ++axis) {
                    size_t pi = qtaim_wfx_4c_act_jet_index(p, component, axis + 1, n_jets);
                    size_t qi = qtaim_wfx_4c_act_jet_index(q, component, axis + 1, n_jets);
                    gradient[axis] += qtaim_wfx_4c_density_product(d_re, d_im,
                                                                   psi_re[pi], psi_im[pi], psi_re[q0], psi_im[q0]) +
                                      qtaim_wfx_4c_density_product(d_re, d_im,
                                                                   psi_re[p0], psi_im[p0], psi_re[qi], psi_im[qi]);
                }
            }
            if (deriv_order >= 2) {
                for (int32_t i = 0; i < 3; ++i) {
                    for (int32_t j = i; j < 3; ++j) {
                        size_t pij = qtaim_wfx_4c_act_jet_index(p, component, second_comp[i][j], n_jets);
                        size_t qij = qtaim_wfx_4c_act_jet_index(q, component, second_comp[i][j], n_jets);
                        size_t pi = qtaim_wfx_4c_act_jet_index(p, component, i + 1, n_jets);
                        size_t qi = qtaim_wfx_4c_act_jet_index(q, component, i + 1, n_jets);
                        size_t pj = qtaim_wfx_4c_act_jet_index(p, component, j + 1, n_jets);
                        size_t qj = qtaim_wfx_4c_act_jet_index(q, component, j + 1, n_jets);
                        double contribution =
                            qtaim_wfx_4c_density_product(d_re, d_im,
                                                         psi_re[pij], psi_im[pij], psi_re[q0], psi_im[q0]) +
                            qtaim_wfx_4c_density_product(d_re, d_im,
                                                         psi_re[pi], psi_im[pi], psi_re[qj], psi_im[qj]) +
                            qtaim_wfx_4c_density_product(d_re, d_im,
                                                         psi_re[pj], psi_im[pj], psi_re[qi], psi_im[qi]) +
                            qtaim_wfx_4c_density_product(d_re, d_im,
                                                         psi_re[p0], psi_im[p0], psi_re[qij], psi_im[qij]);
                        hessian[3 * i + j] += contribution;
                        if (i != j) hessian[3 * j + i] += contribution;
                    }
                }
            }
        }
    }
    if (!isfinite(rho) || (deriv_order >= 1 && !qtaim_all_finite(gradient, 3)) ||
        (deriv_order >= 2 && !qtaim_all_finite(hessian, 9))) return QTAIM_ERR_RANGE;
    *rho_out = rho;
    if (grad_out && deriv_order >= 1) memcpy(grad_out, gradient, sizeof(gradient));
    if (hess_out && deriv_order >= 2) memcpy(hess_out, hessian, sizeof(hessian));
    return QTAIM_OK;
}

int32_t qtaim_wfx_4c_density_eval_point(
    const qtaim_wfx_4c_density *density, const double xyz_bohr[3], int32_t deriv_order,
    double *rho_out, double grad_out[3], double hess_out[9])
{
    if (!density || !xyz_bohr || !rho_out || deriv_order < 0 || deriv_order > 2) return QTAIM_ERR_ARG;
    if (deriv_order >= 1 && !grad_out) return QTAIM_ERR_ARG;
    if (deriv_order >= 2 && !hess_out) return QTAIM_ERR_ARG;
    size_t n_scratch = 0;
    if (!qtaim_wfx_4c_scratch_doubles(density, &n_scratch) || n_scratch > SIZE_MAX / sizeof(double)) {
        return QTAIM_ERR_RANGE;
    }
    double *scratch = (double *)malloc(n_scratch * sizeof(double));
    if (!scratch) return QTAIM_ERR_NOMEM;
    int32_t status = qtaim_wfx_4c_density_eval_internal(
        density, xyz_bohr, deriv_order, scratch, rho_out, grad_out, hess_out);
    free(scratch);
    return status;
}

static int32_t qtaim_wfx_4c_density_source_eval(
    void *user, const double xyz[3], int32_t deriv_order, double *scratch,
    double *rho_out, double grad_out[3], double hess_out[9])
{
    return qtaim_wfx_4c_density_eval_internal(
        (const qtaim_wfx_4c_density *)user, xyz, deriv_order, scratch, rho_out, grad_out, hess_out);
}

int32_t qtaim_wfx_4c_density_as_source(
    const qtaim_wfx_4c_density *density, qtaim_density_source *source_out)
{
    if (!density || !source_out) return QTAIM_ERR_ARG;
    size_t scratch = 0;
    if (!qtaim_wfx_4c_scratch_doubles(density, &scratch) || scratch > INT64_MAX) {
        return QTAIM_ERR_RANGE;
    }
    memset(source_out, 0, sizeof(*source_out));
    source_out->eval = qtaim_wfx_4c_density_source_eval;
    source_out->user = (void *)density;
    source_out->n_scratch = (qtaim_int)scratch;
    source_out->n_centers = density->real_n_atoms;
    source_out->center_xyz = density->real_atom_xyz;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_kinetic_from_scratch(
    const qtaim_wfx_4c_density *density, const double *scratch, int32_t n_jets, double *G_out, double *K_out)
{
    const int32_t n_act = density->n_active_spinors;
    const double *psi_re = scratch;
    const double *psi_im = psi_re + (size_t)n_act * 4u * (size_t)n_jets;
    const double c = (density->c_light > 0.0) ? density->c_light : QTAIM_C_AU;
    double t_dirac = 0.0;

    if (density->n_prim_s == 0) {
        /* 2-component X2C: gradient kinetic density G_2c = 1/2 sum D_{pq} (grad psi_p^* . grad psi_q) */
        for (size_t k = 0; k < density->n_nz; ++k) {
            int32_t p = density->nz_ai_p[k], q = density->nz_ai_q[k];
            double d_re = density->nz_re[k], d_im = density->nz_im[k];
            for (int32_t a = 0; a < 2; ++a) {
                for (int32_t axis = 1; axis <= 3; ++axis) {
                    size_t pa = qtaim_wfx_4c_act_jet_index(p, a, axis, n_jets);
                    size_t qa = qtaim_wfx_4c_act_jet_index(q, a, axis, n_jets);
                    t_dirac += 0.5 * qtaim_wfx_4c_density_product(
                        d_re, d_im, psi_re[pa], psi_im[pa], psi_re[qa], psi_im[qa]);
                }
            }
        }
        *G_out = t_dirac;
        *K_out = t_dirac;
        return QTAIM_OK;
    }

    for (size_t k = 0; k < density->n_nz; ++k) {
        int32_t p = density->nz_ai_p[k], q = density->nz_ai_q[k];
        double d_re = density->nz_re[k], d_im = density->nz_im[k];

        /* -2 c^2 (psi_{p,S}^dagger psi_{q,S}) */
        for (int32_t sc = 2; sc < 4; ++sc) {
            size_t p0 = qtaim_wfx_4c_act_jet_index(p, sc, 0, n_jets);
            size_t q0 = qtaim_wfx_4c_act_jet_index(q, sc, 0, n_jets);
            t_dirac -= 2.0 * c * c * qtaim_wfx_4c_density_product(
                d_re, d_im, psi_re[p0], psi_im[p0], psi_re[q0], psi_im[q0]);
        }

        /* Re( -i c D_{pq} psi_p^dagger (alpha . grad psi_q) ) = c Im( D_{pq} psi_p^dagger (alpha . grad psi_q) ) */
        for (int32_t half = 0; half < 2; ++half) {
            int32_t bra_off = half * 2;
            int32_t ket_off = (1 - half) * 2;
            for (int32_t a = 0; a < 2; ++a) {
                size_t pa = qtaim_wfx_4c_act_jet_index(p, bra_off + a, 0, n_jets);
                double p_re = psi_re[pa], p_im = psi_im[pa];
                /* (sigma . grad) psi_q component a:
                 * a=0: (dx - i dy) psi_1 + dz psi_0
                 * a=1: (dx + i dy) psi_0 - dz psi_1 */
                int32_t b_other = 1 - a;
                size_t qx = qtaim_wfx_4c_act_jet_index(q, ket_off + b_other, 1, n_jets);
                size_t qy = qtaim_wfx_4c_act_jet_index(q, ket_off + b_other, 2, n_jets);
                size_t qz = qtaim_wfx_4c_act_jet_index(q, ket_off + a, 3, n_jets);
                double sgn_y = (a == 0) ? 1.0 : -1.0;
                double sgn_z = (a == 0) ? 1.0 : -1.0;
                double k_re = psi_re[qx] + sgn_y * psi_im[qy] + sgn_z * psi_re[qz];
                double k_im = psi_im[qx] - sgn_y * psi_re[qy] + sgn_z * psi_im[qz];
                /* psi_p^dagger * k = (p_re - i p_im)(k_re + i k_im) */
                double pk_re = p_re * k_re + p_im * k_im;
                double pk_im = p_re * k_im - p_im * k_re;
                /* Im( D_{pq} * pk ) = d_re * pk_im + d_im * pk_re */
                t_dirac += c * (d_re * pk_im + d_im * pk_re);
            }
        }
    }
    *G_out = t_dirac;
    *K_out = t_dirac;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_4c_density_kinetic_eval(
    void *user, const double xyz[3], double *scratch, double *G_out, double *K_out)
{
    const qtaim_wfx_4c_density *density = (const qtaim_wfx_4c_density *)user;
    if (!density || !xyz || !scratch || !G_out || !K_out) return QTAIM_ERR_ARG;
    double rho = 0.0, grad[3] = {0.0, 0.0, 0.0};
    int32_t status = qtaim_wfx_4c_density_eval_internal(density, xyz, 1, scratch, &rho, grad, NULL);
    if (status != QTAIM_OK) return status;
    return qtaim_wfx_4c_kinetic_from_scratch(density, scratch, 4, G_out, K_out);
}

int32_t qtaim_wfx_4c_density_as_kinetic_source(
    const qtaim_wfx_4c_density *density, qtaim_kinetic_eval_fn *eval_out, qtaim_int *n_scratch_out)
{
    if (!density || !eval_out || !n_scratch_out) return QTAIM_ERR_ARG;
    size_t scratch = 0;
    if (!qtaim_wfx_4c_scratch_doubles(density, &scratch) || scratch > INT64_MAX) {
        return QTAIM_ERR_RANGE;
    }
    *eval_out = qtaim_wfx_4c_density_kinetic_eval;
    *n_scratch_out = (qtaim_int)scratch;
    return QTAIM_OK;
}

QTAIM_INTERNAL int qtaim_wfx_4c_try_eval_with_kinetic(
    const qtaim_density_source *source, qtaim_kinetic_eval_fn kinetic_eval, void *kinetic_user,
    const double xyz[3], int32_t deriv_order, double *scratch,
    double *rho_out, double grad_out[3], double hess_out[9], double *G_out, double *K_out, int32_t *rc_out)
{
    if (!source || source->eval != qtaim_wfx_4c_density_source_eval ||
        kinetic_eval != qtaim_wfx_4c_density_kinetic_eval ||
        !source->user || source->user != kinetic_user || !scratch || !rho_out) {
        return 0;
    }
    const qtaim_wfx_4c_density *density = (const qtaim_wfx_4c_density *)source->user;
    int32_t need = (deriv_order < 1) ? 1 : deriv_order;
    int32_t n_jets = need == 1 ? 4 : 10;
    double g_tmp[3] = {0.0, 0.0, 0.0};
    double h_tmp[9] = {0.0};
    int32_t rc = qtaim_wfx_4c_density_eval_internal(
        density, xyz, need, scratch, rho_out, grad_out ? grad_out : g_tmp,
        need >= 2 ? (hess_out ? hess_out : h_tmp) : NULL);
    if (rc == QTAIM_OK && (G_out || K_out)) {
        double g_val = 0.0, k_val = 0.0;
        rc = qtaim_wfx_4c_kinetic_from_scratch(density, scratch, n_jets, &g_val, &k_val);
        if (G_out) *G_out = (rc == QTAIM_OK) ? g_val : NAN;
        if (K_out) *K_out = (rc == QTAIM_OK) ? k_val : NAN;
    } else {
        if (G_out) *G_out = NAN;
        if (K_out) *K_out = NAN;
    }
    if (rc_out) *rc_out = rc;
    return 1;
}

static void qtaim_wfx_4c_sigma_dot(
    const double *psi_re, const double *psi_im,
    double d_re, double d_im,
    int32_t p, int32_t q, int32_t bra_off, int32_t ket_off,
    int32_t p_jet, int32_t q_jet, int32_t n_jets, double c,
    double *jx, double *jy, double *jz)
{
    size_t p0 = qtaim_wfx_4c_act_jet_index(p, bra_off + 0, p_jet, n_jets);
    size_t p1 = qtaim_wfx_4c_act_jet_index(p, bra_off + 1, p_jet, n_jets);
    size_t q0 = qtaim_wfx_4c_act_jet_index(q, ket_off + 0, q_jet, n_jets);
    size_t q1 = qtaim_wfx_4c_act_jet_index(q, ket_off + 1, q_jet, n_jets);
    if (jx) {
        *jx += c * (qtaim_wfx_4c_density_product(d_re, d_im, psi_re[p0], psi_im[p0], psi_re[q1], psi_im[q1]) +
                    qtaim_wfx_4c_density_product(d_re, d_im, psi_re[p1], psi_im[p1], psi_re[q0], psi_im[q0]));
    }
    if (jy) {
        *jy += c * (qtaim_wfx_4c_density_product(d_re, d_im, psi_re[p0], psi_im[p0], psi_im[q1], -psi_re[q1]) +
                    qtaim_wfx_4c_density_product(d_re, d_im, psi_re[p1], psi_im[p1], -psi_im[q0], psi_re[q0]));
    }
    if (jz) {
        *jz += c * (qtaim_wfx_4c_density_product(d_re, d_im, psi_re[p0], psi_im[p0], psi_re[q0], psi_im[q0]) -
                    qtaim_wfx_4c_density_product(d_re, d_im, psi_re[p1], psi_im[p1], psi_re[q1], psi_im[q1]));
    }
}

static void qtaim_wfx_4c_current_from_scratch(
    const qtaim_wfx_4c_density *density, const double *scratch, int32_t n_jets, double j_out[3])
{
    const int32_t n_act = density->n_active_spinors;
    const double *psi_re = scratch;
    const double *psi_im = psi_re + (size_t)n_act * 4u * (size_t)n_jets;
    const double c = (density->c_light > 0.0) ? density->c_light : QTAIM_C_AU;
    double j[3] = {0.0, 0.0, 0.0};

    for (size_t k = 0; k < density->n_nz; ++k) {
        int32_t p = density->nz_ai_p[k], q = density->nz_ai_q[k];
        double d_re = density->nz_re[k], d_im = density->nz_im[k];
        for (int32_t half = 0; half < 2; ++half) {
            qtaim_wfx_4c_sigma_dot(
                psi_re, psi_im, d_re, d_im, p, q, half * 2, (1 - half) * 2,
                0, 0, n_jets, c, &j[0], &j[1], &j[2]);
        }
    }
    j_out[0] = j[0];
    j_out[1] = j[1];
    j_out[2] = j[2];
}

int32_t qtaim_wfx_4c_density_eval_current_div(
    const qtaim_wfx_4c_density *density, const double xyz_bohr[3], double j_out[3], double *div_j_out)
{
    if (!density || !xyz_bohr || (!j_out && !div_j_out)) return QTAIM_ERR_ARG;
    size_t n_scratch = 0;
    if (!qtaim_wfx_4c_scratch_doubles(density, &n_scratch) || n_scratch > SIZE_MAX / sizeof(double)) {
        return QTAIM_ERR_RANGE;
    }
    double *scratch = (double *)malloc(n_scratch * sizeof(double));
    if (!scratch) return QTAIM_ERR_NOMEM;

    const int32_t order = div_j_out ? 1 : 0;
    const int32_t n_jets = div_j_out ? 4 : 1;
    double rho = 0.0, g_tmp[3] = {0.0, 0.0, 0.0};
    int32_t status = qtaim_wfx_4c_density_eval_internal(
        density, xyz_bohr, order, scratch, &rho, div_j_out ? g_tmp : NULL, NULL);
    if (status == QTAIM_OK) {
        if (j_out) qtaim_wfx_4c_current_from_scratch(density, scratch, n_jets, j_out);
        if (div_j_out) {
            const int32_t n_act = density->n_active_spinors;
            const double *psi_re = scratch;
            const double *psi_im = psi_re + (size_t)n_act * 4u * (size_t)n_jets;
            const double c = (density->c_light > 0.0) ? density->c_light : QTAIM_C_AU;
            double dj = 0.0;
            for (size_t k = 0; k < density->n_nz; ++k) {
                int32_t p = density->nz_ai_p[k], q = density->nz_ai_q[k];
                double d_re = density->nz_re[k], d_im = density->nz_im[k];
                for (int32_t half = 0; half < 2; ++half) {
                    int32_t bra_off = half * 2, ket_off = (1 - half) * 2;
                    qtaim_wfx_4c_sigma_dot(psi_re, psi_im, d_re, d_im, p, q, bra_off, ket_off, 1, 0, n_jets, c, &dj, NULL, NULL);
                    qtaim_wfx_4c_sigma_dot(psi_re, psi_im, d_re, d_im, p, q, bra_off, ket_off, 0, 1, n_jets, c, &dj, NULL, NULL);
                    qtaim_wfx_4c_sigma_dot(psi_re, psi_im, d_re, d_im, p, q, bra_off, ket_off, 2, 0, n_jets, c, NULL, &dj, NULL);
                    qtaim_wfx_4c_sigma_dot(psi_re, psi_im, d_re, d_im, p, q, bra_off, ket_off, 0, 2, n_jets, c, NULL, &dj, NULL);
                    qtaim_wfx_4c_sigma_dot(psi_re, psi_im, d_re, d_im, p, q, bra_off, ket_off, 3, 0, n_jets, c, NULL, NULL, &dj);
                    qtaim_wfx_4c_sigma_dot(psi_re, psi_im, d_re, d_im, p, q, bra_off, ket_off, 0, 3, n_jets, c, NULL, NULL, &dj);
                }
            }
            *div_j_out = dj;
        }
    }
    free(scratch);
    return status;
}

int32_t qtaim_wfx_4c_density_eval_current(
    const qtaim_wfx_4c_density *density, const double xyz_bohr[3], double j_out[3])
{
    if (!density || !xyz_bohr || !j_out) return QTAIM_ERR_ARG;
    return qtaim_wfx_4c_density_eval_current_div(density, xyz_bohr, j_out, NULL);
}

typedef struct qtaim_wfx_4c_current_job {
    const qtaim_wfx_4c_density *density;
    const double *xyz_bohr;
    size_t n_scratch;
    double *j_out3;
    double *grad_out3;
    void *(*alloc_fn)(size_t);
    int32_t *pt_status;
} qtaim_wfx_4c_current_job;

static void qtaim_wfx_4c_current_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    const qtaim_wfx_4c_current_job *jb = (const qtaim_wfx_4c_current_job *)arg;
    double *scratch = jb->alloc_fn ? (double *)jb->alloc_fn(jb->n_scratch * sizeof(double))
                                   : (double *)malloc(jb->n_scratch * sizeof(double));
    if (!scratch) {
        for (qtaim_int i = begin; i < end; ++i) jb->pt_status[i] = QTAIM_ERR_NOMEM;
        return;
    }
    const int32_t order = jb->grad_out3 ? 1 : 0;
    const int32_t n_jets = jb->grad_out3 ? 4 : 1;
    for (qtaim_int i = begin; i < end; ++i) {
        double rho = 0.0;
        double *g_dst = jb->grad_out3 ? (jb->grad_out3 + 3 * i) : NULL;
        int32_t rc = qtaim_wfx_4c_density_eval_internal(
            jb->density, jb->xyz_bohr + 3 * i, order, scratch, &rho, g_dst, NULL);
        if (rc == QTAIM_OK) {
            qtaim_wfx_4c_current_from_scratch(jb->density, scratch, n_jets, jb->j_out3 + 3 * i);
        }
        jb->pt_status[i] = rc;
    }
    free(scratch);
}

static int32_t qtaim_wfx_4c_current_batch_impl(
    qtaim_ctx *ctx, const qtaim_wfx_4c_density *density, qtaim_int n_pts,
    const double *xyz_bohr, double *j_out3, double *grad_out3)
{
    if (!density || !j_out3 || n_pts < 0 || (n_pts > 0 && !xyz_bohr)) return QTAIM_ERR_ARG;
    if (n_pts == 0) return QTAIM_OK;
    size_t n_scratch = 0;
    if (!qtaim_wfx_4c_scratch_doubles(density, &n_scratch) || n_scratch > SIZE_MAX / sizeof(double)) {
        return QTAIM_ERR_RANGE;
    }
    int32_t *pt_status = (int32_t *)malloc((size_t)n_pts * sizeof(int32_t));
    if (!pt_status) return QTAIM_ERR_NOMEM;
    for (qtaim_int i = 0; i < n_pts; ++i) pt_status[i] = QTAIM_OK;
    qtaim_wfx_4c_current_job jb = {
        density, xyz_bohr, n_scratch, j_out3, grad_out3, ctx ? ctx->scratch_alloc : NULL, pt_status
    };
    qtaim_parallel_for(ctx, n_pts, qtaim_wfx_4c_current_worker, &jb);
    int32_t status = QTAIM_OK;
    for (qtaim_int i = 0; i < n_pts; ++i) {
        if (pt_status[i] != QTAIM_OK) {
            status = pt_status[i];
            break;
        }
    }
    free(pt_status);
    return status;
}

int32_t qtaim_wfx_4c_density_eval_current_batch(
    qtaim_ctx *ctx, const qtaim_wfx_4c_density *density, qtaim_int n_pts,
    const double *xyz_bohr, double *j_out3)
{
    return qtaim_wfx_4c_current_batch_impl(ctx, density, n_pts, xyz_bohr, j_out3, NULL);
}

int32_t qtaim_wfx_4c_ias_current_flux(
    qtaim_ctx *ctx,
    const qtaim_wfx_4c_density *density,
    int32_t center_cup,
    int32_t center_other,
    double r_ball_bohr,
    int32_t n_cheb,
    int32_t m_fourier,
    qtaim_4c_ias_flux_result *res_out)
{
    if (!density || !res_out) return QTAIM_ERR_ARG;
    memset(res_out, 0, sizeof(*res_out));

    qtaim_density_source src;
    int32_t status = qtaim_wfx_4c_density_as_source(density, &src);
    if (status != QTAIM_OK) return status;
    if (center_cup < 0 || center_cup >= src.n_centers || center_other < 0 ||
        center_other >= src.n_centers || center_cup == center_other) {
        return QTAIM_ERR_ARG;
    }

    qtaim_ias_patch_geometry geom;
    status = qtaim_ias_solve_patch_source(
        ctx, &src, center_cup, center_other, r_ball_bohr, n_cheb, m_fourier, &geom);
    if (status != QTAIM_OK) return status;

    const int32_t nq_tot = geom.nq_tot;
    double *Jq = (double *)calloc((size_t)(3 * nq_tot), sizeof(double));
    double *Gq = (double *)calloc((size_t)(3 * nq_tot), sizeof(double));
    if (!Jq || !Gq) {
        free(Jq);
        free(Gq);
        qtaim_ias_patch_geometry_free(&geom);
        return QTAIM_ERR_NOMEM;
    }

    double j_flux_ias = 0.0, j_abs_flux_ias = 0.0, grad_flux_ias = 0.0;
    double j_flux_cap = 0.0, grad_flux_cap = 0.0;

    status = qtaim_wfx_4c_current_batch_impl(ctx, density, (qtaim_int)nq_tot, geom.Pq_ias, Jq, Gq);
    if (status == QTAIM_OK) {
        for (int32_t q = 0; q < nq_tot; ++q) {
            const double *nq = &geom.Nq_ias[3 * q];
            const double *jq = &Jq[3 * q];
            const double *gq = &Gq[3 * q];
            double jn = jq[0] * nq[0] + jq[1] * nq[1] + jq[2] * nq[2];
            double gn = gq[0] * nq[0] + gq[1] * nq[1] + gq[2] * nq[2];
            j_flux_ias += jn;
            j_abs_flux_ias += fabs(jn);
            grad_flux_ias += gn;
        }
        status = qtaim_wfx_4c_current_batch_impl(ctx, density, (qtaim_int)nq_tot, geom.Pq_cap, Jq, Gq);
    }
    if (status == QTAIM_OK) {
        for (int32_t q = 0; q < nq_tot; ++q) {
            const double *nq = &geom.Nq_cap[3 * q];
            const double *jq = &Jq[3 * q];
            const double *gq = &Gq[3 * q];
            j_flux_cap += jq[0] * nq[0] + jq[1] * nq[1] + jq[2] * nq[2];
            grad_flux_cap += gq[0] * nq[0] + gq[1] * nq[1] + gq[2] * nq[2];
        }
        res_out->geom.bcp_xyz[0]        = geom.bcp_xyz[0];
        res_out->geom.bcp_xyz[1]        = geom.bcp_xyz[1];
        res_out->geom.bcp_xyz[2]        = geom.bcp_xyz[2];
        res_out->geom.bcp_rho           = geom.bcp_rho;
        res_out->geom.r0_bcp            = geom.r0_bcp;
        res_out->geom.r_ball            = geom.r_ball;
        res_out->geom.rms_zero_flux_cos = geom.rms_zero_flux_cos;
        res_out->geom.flux_ias          = NAN;
        res_out->geom.flux_cap          = NAN;
        res_out->geom.Q_net             = NAN;
        res_out->geom.N_elec            = NAN;
        res_out->geom.L_defect_2d       = -0.25 * (grad_flux_ias + grad_flux_cap);
        res_out->geom.ias_area          = geom.ias_area;
        res_out->geom.n_iters           = geom.n_iters;
        res_out->geom.mirror_exact      = geom.mirror_exact;
        res_out->j_flux_ias             = j_flux_ias;
        res_out->j_flux_cap             = j_flux_cap;
        res_out->j_flux_total           = j_flux_ias + j_flux_cap;
        res_out->j_abs_flux_ias         = j_abs_flux_ias;
    }

    free(Jq);
    free(Gq);
    qtaim_ias_patch_geometry_free(&geom);
    return status;
}

/* Unfold contracted/spherical AOs into unnormalized Keith Cartesian primitives for Wide-WFN / WFX-3.0 export */
static int32_t qtaim_unfold_raw_primitives_ex(
    const qtaim_wfn *wfn,
    int32_t **ctr_out,
    int32_t **typ_out,
    int32_t **lxyz_out,
    double **exp_out,
    double **mo_prim_out,
    double **mo_prim_im_out)
{
    int32_t n_terms = wfn->ao_term_off[wfn->nao];
    int32_t *ctr = (int32_t *)calloc((size_t)n_terms, sizeof(int32_t));
    int32_t *typ = (int32_t *)calloc((size_t)n_terms, sizeof(int32_t));
    int32_t *lxyz = (int32_t *)calloc((size_t)(3 * n_terms), sizeof(int32_t));
    double  *exps = (double *)calloc((size_t)n_terms, sizeof(double));
    if (!ctr || !typ || !lxyz || !exps) {
        free(ctr); free(typ); free(lxyz); free(exps);
        return -1;
    }

    int32_t n_raw = 0;
    for (int32_t it = 0; it < n_terms; ++it) {
        const qtaim_prim_term *t = &wfn->terms[it];
        int32_t a_match = 0;
        for (int32_t a = 0; a < wfn->n_atoms; ++a) {
            double dx = t->center[0] - wfn->atom_xyz[3 * a + 0];
            double dy = t->center[1] - wfn->atom_xyz[3 * a + 1];
            double dz = t->center[2] - wfn->atom_xyz[3 * a + 2];
            if (dx * dx + dy * dy + dz * dz < 1e-18) { a_match = a; break; }
        }
        int32_t ktype = qtaim_lxyz_to_keith_type(t->exp_xyz[0], t->exp_xyz[1], t->exp_xyz[2]);
        int32_t found = -1;
        for (int32_t r = 0; r < n_raw; ++r) {
            if (ctr[r] == a_match && typ[r] == ktype &&
                fabs(exps[r] - t->alpha) <= 1e-12 * (1.0 + t->alpha)) {
                found = r;
                break;
            }
        }
        if (found < 0) {
            ctr[n_raw] = a_match;
            typ[n_raw] = ktype;
            lxyz[3 * n_raw + 0] = t->exp_xyz[0];
            lxyz[3 * n_raw + 1] = t->exp_xyz[1];
            lxyz[3 * n_raw + 2] = t->exp_xyz[2];
            exps[n_raw] = t->alpha;
            ++n_raw;
        }
    }

    double *mo_p = (double *)calloc((size_t)(wfn->n_no * n_raw), sizeof(double));
    double *mo_p_im = (mo_prim_im_out && wfn->mo_C_im)
        ? (double *)calloc((size_t)(wfn->n_no * n_raw), sizeof(double))
        : NULL;
    if (!mo_p || (mo_prim_im_out && wfn->mo_C_im && !mo_p_im)) {
        free(ctr); free(typ); free(lxyz); free(exps); free(mo_p); free(mo_p_im);
        return -1;
    }
    for (int32_t mu = 0; mu < wfn->nao; ++mu) {
        for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
            const qtaim_prim_term *t = &wfn->terms[it];
            int32_t a_match = 0;
            for (int32_t a = 0; a < wfn->n_atoms; ++a) {
                double dx = t->center[0] - wfn->atom_xyz[3 * a + 0];
                double dy = t->center[1] - wfn->atom_xyz[3 * a + 1];
                double dz = t->center[2] - wfn->atom_xyz[3 * a + 2];
                if (dx * dx + dy * dy + dz * dz < 1e-18) { a_match = a; break; }
            }
            int32_t ktype = qtaim_lxyz_to_keith_type(t->exp_xyz[0], t->exp_xyz[1], t->exp_xyz[2]);
            int32_t r_idx = 0;
            for (int32_t r = 0; r < n_raw; ++r) {
                if (ctr[r] == a_match && typ[r] == ktype &&
                    fabs(exps[r] - t->alpha) <= 1e-12 * (1.0 + t->alpha)) {
                    r_idx = r;
                    break;
                }
            }
            for (int32_t im = 0; im < wfn->n_no; ++im) {
                mo_p[(size_t)im * n_raw + r_idx] += wfn->no_C[(size_t)im * wfn->nao + mu] * t->weight;
                if (mo_p_im) {
                    mo_p_im[(size_t)im * n_raw + r_idx] += wfn->mo_C_im[(size_t)im * wfn->nao + mu] * t->weight;
                }
            }
        }
    }

    *ctr_out = ctr;
    *typ_out = typ;
    *lxyz_out = lxyz;
    *exp_out = exps;
    *mo_prim_out = mo_p;
    if (mo_prim_im_out) *mo_prim_im_out = mo_p_im;
    return n_raw;
}

static int32_t qtaim_unfold_raw_primitives(
    const qtaim_wfn *wfn,
    int32_t **ctr_out,
    int32_t **typ_out,
    int32_t **lxyz_out,
    double **exp_out,
    double **mo_prim_out)
{
    return qtaim_unfold_raw_primitives_ex(wfn, ctr_out, typ_out, lxyz_out, exp_out, mo_prim_out, NULL);
}

/* The files hold orbitals and occupations only. A reader must not derive an exchange number from them if this
 * handle has none, or has a pair density they cannot carry. */
static int qtaim_pair_density_is_lost(const qtaim_wfn *wfn)
{
    return wfn->nelec > 1.0 + 1e-10 &&
           (wfn->pair_unavailable || wfn->no_exchange || wfn->xc_tier == QTAIM_XC_EXACT_2RDM ||
            wfn->xc_tier == QTAIM_XC_LOWRANK_MODES || (wfn->xc_tier == QTAIM_XC_NONE && wfn->n_xc_modes > 0));
}

int32_t qtaim_wfn_write_wide_wfn(const qtaim_wfn *wfn, const char *path)
{
    if (!wfn || !path) return QTAIM_ERR_ARG;
    int32_t *ctr = NULL, *typ = NULL, *lxyz = NULL;
    double *exps = NULL, *mo_p = NULL;
    int32_t n_raw = qtaim_unfold_raw_primitives(wfn, &ctr, &typ, &lxyz, &exps, &mo_p);
    if (n_raw <= 0) return QTAIM_ERR_NOMEM;

    FILE *fp = fopen(path, "wb");
    if (!fp) {
        free(ctr); free(typ); free(lxyz); free(exps); free(mo_p);
        return QTAIM_ERR_IO;
    }
    fprintf(fp, "WIDE WFN — QTAIM Free-Form Arbitrary-Width Wavefunction\n");
    fprintf(fp, "GAUSSIAN %d MOL ORBITALS %d PRIMITIVES %d NUCLEI\n", wfn->n_no, n_raw, wfn->n_atoms);
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        fprintf(fp, "  ATOM %d (CENTRE %d) %.16e %.16e %.16e CHARGE = %.10f\n",
                a + 1, a + 1,
                wfn->atom_xyz[3 * a + 0], wfn->atom_xyz[3 * a + 1], wfn->atom_xyz[3 * a + 2],
                wfn->atomic_Z[a]);
    }
    for (int32_t i = 0; i < n_raw; ++i) {
        if (i % 12 == 0) fprintf(fp, "CENTRE ASSIGNMENTS  ");
        fprintf(fp, " %d", ctr[i] + 1);
        if (i % 12 == 11 || i == n_raw - 1) fprintf(fp, "\n");
    }
    for (int32_t i = 0; i < n_raw; ++i) {
        if (i % 12 == 0) fprintf(fp, "TYPE ASSIGNMENTS    ");
        fprintf(fp, " %d", typ[i]);
        if (i % 12 == 11 || i == n_raw - 1) fprintf(fp, "\n");
    }
    for (int32_t i = 0; i < n_raw; ++i) {
        if (i % 5 == 0) fprintf(fp, "EXPONENTS ");
        fprintf(fp, " %.16e", exps[i]);
        if (i % 5 == 4 || i == n_raw - 1) fprintf(fp, "\n");
    }
    for (int32_t im = 0; im < wfn->n_no; ++im) {
        fprintf(fp, "MO %d    OCC NO = %.16e  ORB. ENERGY = 0.0000000000000000e+00\n",
                im + 1, wfn->no_occ[im]);
        for (int32_t ip = 0; ip < n_raw; ++ip) {
            fprintf(fp, " %.16e", mo_p[(size_t)im * n_raw + ip]);
            if (ip % 5 == 4 || ip == n_raw - 1) fprintf(fp, "\n");
        }
    }
    fprintf(fp, "END DATA\n");
    if (qtaim_pair_density_is_lost(wfn)) fprintf(fp, "QTAIM PAIR_DENSITY UNAVAILABLE\n");
    fclose(fp);
    free(ctr); free(typ); free(lxyz); free(exps); free(mo_p);
    return QTAIM_OK;
}

static const char *qtaim_em_env_name(int32_t env)
{
    switch (env) {
    case QTAIM_EM_ENV_STATIC:      return "STATIC";
    case QTAIM_EM_ENV_CW:          return "CW";
    case QTAIM_EM_ENV_GAUSSIAN:    return "GAUSSIAN";
    case QTAIM_EM_ENV_SIN2:        return "SIN2";
    case QTAIM_EM_ENV_TRAPEZOIDAL: return "TRAPEZOIDAL";
    default:                       return "STATIC";
    }
}

static void qtaim_wfx_write_freq_section(
    FILE *fp, const char *sec_name, const char *blk_name, int is_2rdm, int32_t count, const void *blocks_vp)
{
    if (count <= 0 || !blocks_vp) return;
    const qtaim_freq_rdm_block *blocks = (const qtaim_freq_rdm_block *)blocks_vp;
    fprintf(fp, "<%s>\n", sec_name);
    for (int32_t b = 0; b < count; ++b) {
        const qtaim_freq_rdm_block *blk = &blocks[b];
        size_t d = (size_t)blk->dim;
        size_t n_elems = is_2rdm ? (d * d * d * d) : (d * d);
        fprintf(fp, "<%s>\n %s %.15e %.15e %d %d\n <Real Part>\n",
                blk_name, blk->label[0] ? blk->label : "RESP", blk->omega_au, blk->damping_au,
                blk->is_4c ? 1 : 0, blk->dim);
        for (size_t k = 0; k < n_elems; ++k) {
            fprintf(fp, " %.15e%s", blk->re ? blk->re[k] : 0.0, (k % 5 == 4 || k == n_elems - 1) ? "\n" : "");
        }
        fprintf(fp, " </Real Part>\n");
        if (blk->im) {
            int has_nz = 0;
            for (size_t k = 0; k < n_elems; ++k) {
                if (blk->im[k] != 0.0) { has_nz = 1; break; }
            }
            if (has_nz) {
                fprintf(fp, " <Imag Part>\n");
                for (size_t k = 0; k < n_elems; ++k) {
                    fprintf(fp, " %.15e%s", blk->im[k], (k % 5 == 4 || k == n_elems - 1) ? "\n" : "");
                }
                fprintf(fp, " </Imag Part>\n");
            }
        }
        fprintf(fp, "</%s>\n", blk_name);
    }
    fprintf(fp, "</%s>\n", sec_name);
}

static void qtaim_wfx_write_em_and_meta(FILE *fp, const qtaim_wfn *wfn)
{
    int any_eb = 0;
    for (int k = 0; k < 3; ++k) {
        if (wfn->ext_efield[k] != 0.0 || wfn->ext_bfield[k] != 0.0) any_eb = 1;
    }
    if (wfn->has_ext_field_frame || any_eb) {
        fprintf(fp, "<External Electromagnetic Fields>\n %.15e %.15e %.15e\n %.15e %.15e %.15e\n</External Electromagnetic Fields>\n",
                wfn->ext_efield[0], wfn->ext_efield[1], wfn->ext_efield[2],
                wfn->ext_bfield[0], wfn->ext_bfield[1], wfn->ext_bfield[2]);
    }
    if (wfn->em_has_gauge_origin) {
        fprintf(fp, "<Field Gauge Origin>\n %.15e %.15e %.15e\n</Field Gauge Origin>\n",
                wfn->em_gauge_origin[0], wfn->em_gauge_origin[1], wfn->em_gauge_origin[2]);
    }
    if (wfn->em_has_vec_potential) {
        fprintf(fp, "<External Vector Potential>\n %.15e %.15e %.15e\n</External Vector Potential>\n",
                wfn->em_vec_potential[0], wfn->em_vec_potential[1], wfn->em_vec_potential[2]);
    }
    if (wfn->em_london_giao) {
        fprintf(fp, "<London GIAO Flag>\n %d\n</London GIAO Flag>\n", wfn->em_london_giao ? 1 : 0);
    }
    if (wfn->has_ext_field_frame || wfn->em_time_au != 0.0 || wfn->em_time_step_index != 0) {
        fprintf(fp, "<Time Units>\n AU\n</Time Units>\n<Time Step Index>\n %d\n</Time Step Index>\n<Time>\n %.17e\n</Time>\n",
                wfn->em_time_step_index, wfn->em_time_au);
    }
    if (wfn->nuclear_vel) {
        fprintf(fp, "<Nuclear Velocities>\n");
        for (int32_t a = 0; a < wfn->n_atoms; ++a) {
            fprintf(fp, " %.15e %.15e %.15e\n",
                    wfn->nuclear_vel[3 * a + 0], wfn->nuclear_vel[3 * a + 1], wfn->nuclear_vel[3 * a + 2]);
        }
        fprintf(fp, "</Nuclear Velocities>\n");
    }
    if (wfn->em_n_pulse_modes > 0 && wfn->em_pulse_modes) {
        fprintf(fp, "<Frequency Dependent Electromagnetic Fields>\n %d\n", wfn->em_n_pulse_modes);
        for (int32_t m = 0; m < wfn->em_n_pulse_modes; ++m) {
            const qtaim_em_pulse_mode *pm = &wfn->em_pulse_modes[m];
            fprintf(fp, "<EM Mode>\n %s %.15e %.15e %.15e %.15e %.15e\n",
                    qtaim_em_env_name(pm->envelope),
                    pm->omega_au, pm->damping_au, pm->t0_au, pm->duration_au, pm->phase_rad);
            fprintf(fp, " %.15e %.15e %.15e %.15e %.15e %.15e\n",
                    pm->e_re[0], pm->e_re[1], pm->e_re[2], pm->e_im[0], pm->e_im[1], pm->e_im[2]);
            fprintf(fp, " %.15e %.15e %.15e %.15e %.15e %.15e\n",
                    pm->b_re[0], pm->b_re[1], pm->b_re[2], pm->b_im[0], pm->b_im[1], pm->b_im[2]);
            fprintf(fp, " %.15e %.15e %.15e %.15e %.15e %.15e\n</EM Mode>\n",
                    pm->a_re[0], pm->a_re[1], pm->a_re[2], pm->a_im[0], pm->a_im[1], pm->a_im[2]);
        }
        fprintf(fp, "</Frequency Dependent Electromagnetic Fields>\n");
    }
    qtaim_wfx_write_freq_section(fp, "Frequency Response 1-RDMs", "FRDM1 Block", 0, wfn->n_freq1, wfn->freq1_blocks);
    qtaim_wfx_write_freq_section(fp, "Frequency Response 2-RDMs", "FRDM2 Block", 1, wfn->n_freq2, wfn->freq2_blocks);
}

int32_t qtaim_wfn_write_wfx3(const qtaim_wfn *wfn, const char *path)
{
    if (!wfn || !path) return QTAIM_ERR_ARG;
    int32_t *ctr = NULL, *typ = NULL, *lxyz = NULL;
    double *exps = NULL, *mo_p = NULL, *mo_p_im = NULL;
    int32_t n_raw = qtaim_unfold_raw_primitives_ex(wfn, &ctr, &typ, &lxyz, &exps, &mo_p, &mo_p_im);
    if (n_raw <= 0) return QTAIM_ERR_NOMEM;

    FILE *fp = fopen(path, "wb");
    if (!fp) {
        free(ctr); free(typ); free(lxyz); free(exps); free(mo_p); free(mo_p_im);
        return QTAIM_ERR_IO;
    }
    double z_tot = 0.0;
    for (int32_t a = 0; a < wfn->n_atoms; ++a) z_tot += wfn->atomic_Z[a];

    fprintf(fp, "<Title>\n QTAIM-WFX-3.0 Wavefunction\n</Title>\n");
    fprintf(fp, "<Keywords>\n GTO\n</Keywords>\n");
    fprintf(fp, "<Number of Nuclei>\n %d\n</Number of Nuclei>\n", wfn->n_atoms);
    fprintf(fp, "<Number of Primitives>\n %d\n</Number of Primitives>\n", n_raw);
    fprintf(fp, "<Number of Occupied Molecular Orbitals>\n %d\n</Number of Occupied Molecular Orbitals>\n", wfn->n_no);
    fprintf(fp, "<Net Charge>\n %.15e\n</Net Charge>\n", z_tot - wfn->nelec);
    if (fabs(wfn->nelec) < 1e9 && fabs(wfn->nelec - floor(wfn->nelec + 0.5)) <= 1e-6) {
        fprintf(fp, "<Number of Electrons>\n %d\n</Number of Electrons>\n", (int)(wfn->nelec + 0.5));
    } else {
        fprintf(fp, "<Number of Electrons>\n %.12f\n</Number of Electrons>\n", wfn->nelec);
    }
    if (wfn->no_spin) {
        int n_alpha = 0, n_beta = 0;
        for (int32_t im = 0; im < wfn->n_no; ++im) {
            double occ = wfn->no_occ[im];
            int n = (occ > -0.5 && occ < 2.5) ? (int)(occ + 0.5) : 0; /* any other value is no spin count */
            if (n == 2) { ++n_alpha; ++n_beta; }
            else if (n == 1 && wfn->no_spin[im] == QTAIM_SPIN_BETA) ++n_beta;
            else if (n == 1) ++n_alpha;
        }
        fprintf(fp, "<Number of Alpha Electrons>\n %d\n</Number of Alpha Electrons>\n", n_alpha);
        fprintf(fp, "<Number of Beta Electrons>\n %d\n</Number of Beta Electrons>\n", n_beta);
        fprintf(fp, "<Molecular Orbital Spin Types>\n");
        for (int32_t im = 0; im < wfn->n_no; ++im) {
            fprintf(fp, " %s\n", wfn->no_spin[im] == QTAIM_SPIN_ALPHA  ? "Alpha"
                                  : wfn->no_spin[im] == QTAIM_SPIN_BETA ? "Beta"
                                                                        : "Alpha and Beta");
        }
        fprintf(fp, "</Molecular Orbital Spin Types>\n");
    }
    fprintf(fp, "<Nuclear Charges>\n");
    for (int32_t a = 0; a < wfn->n_atoms; ++a) fprintf(fp, " %.15e\n", wfn->atomic_Z[a]);
    fprintf(fp, "</Nuclear Charges>\n<Nuclear Cartesian Coordinates>\n");
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        fprintf(fp, " %.15e %.15e %.15e\n",
                wfn->atom_xyz[3 * a + 0], wfn->atom_xyz[3 * a + 1], wfn->atom_xyz[3 * a + 2]);
    }
    fprintf(fp, "</Nuclear Cartesian Coordinates>\n<Primitive Centers>\n");
    for (int32_t i = 0; i < n_raw; ++i) {
        fprintf(fp, " %d%s", ctr[i] + 1, (i % 5 == 4 || i == n_raw - 1) ? "\n" : "");
    }
    fprintf(fp, "</Primitive Centers>\n<Primitive Types>\n");
    for (int32_t i = 0; i < n_raw; ++i) {
        fprintf(fp, " %d%s", typ[i], (i % 5 == 4 || i == n_raw - 1) ? "\n" : "");
    }
    fprintf(fp, "</Primitive Types>\n<Primitive Exponents>\n");
    for (int32_t i = 0; i < n_raw; ++i) {
        fprintf(fp, " %.15e%s", exps[i], (i % 5 == 4 || i == n_raw - 1) ? "\n" : "");
    }
    fprintf(fp, "</Primitive Exponents>\n<Molecular Orbital Occupation Numbers>\n");
    for (int32_t im = 0; im < wfn->n_no; ++im) fprintf(fp, " %.15e\n", wfn->no_occ[im]);
    fprintf(fp, "</Molecular Orbital Occupation Numbers>\n<Molecular Orbital Primitive Coefficients>\n");
    for (int32_t im = 0; im < wfn->n_no; ++im) {
        fprintf(fp, "<MO Number>\n %d\n</MO Number>\n", im + 1);
        for (int32_t ip = 0; ip < n_raw; ++ip) {
            fprintf(fp, " %.15e%s", mo_p[(size_t)im * n_raw + ip], (ip % 5 == 4 || ip == n_raw - 1) ? "\n" : "");
        }
    }
    fprintf(fp, "</Molecular Orbital Primitive Coefficients>\n");
    if (mo_p_im) {
        fprintf(fp, "<Molecular Orbital Primitive Coefficients Imag>\n");
        for (int32_t im = 0; im < wfn->n_no; ++im) {
            fprintf(fp, "<MO Number>\n %d\n</MO Number>\n", im + 1);
            for (int32_t ip = 0; ip < n_raw; ++ip) {
                fprintf(fp, " %.15e%s", mo_p_im[(size_t)im * n_raw + ip], (ip % 5 == 4 || ip == n_raw - 1) ? "\n" : "");
            }
        }
        fprintf(fp, "</Molecular Orbital Primitive Coefficients Imag>\n");
    }
    fprintf(fp, "<QTAIM Extended WFX Version>\n QTAIM-WFX-3.0  libqtaim\n</QTAIM Extended WFX Version>\n");
    fprintf(fp, "<Primitive Exponents Lx Ly Lz>\n");
    for (int32_t i = 0; i < n_raw; ++i) {
        fprintf(fp, " %d %d %d\n", lxyz[3 * i + 0], lxyz[3 * i + 1], lxyz[3 * i + 2]);
    }
    fprintf(fp, "</Primitive Exponents Lx Ly Lz>\n");
    if (wfn->n_edf > 0 && wfn->edf_terms) {
        fprintf(fp, "<Number of EDF Primitives>\n %d\n</Number of EDF Primitives>\n", wfn->n_edf);
        fprintf(fp, "<EDF Primitive Centers>\n");
        for (int32_t i = 0; i < wfn->n_edf; ++i) {
            int32_t best_a = 0;
            double best_d2 = 1e300;
            for (int32_t a = 0; a < wfn->n_atoms; ++a) {
                double dx = wfn->edf_terms[i].center[0] - wfn->atom_xyz[3 * a + 0];
                double dy = wfn->edf_terms[i].center[1] - wfn->atom_xyz[3 * a + 1];
                double dz = wfn->edf_terms[i].center[2] - wfn->atom_xyz[3 * a + 2];
                double d2 = dx * dx + dy * dy + dz * dz;
                if (d2 < best_d2) { best_d2 = d2; best_a = a; }
            }
            fprintf(fp, " %d%s", best_a + 1, (i % 5 == 4 || i == wfn->n_edf - 1) ? "\n" : "");
        }
        fprintf(fp, "</EDF Primitive Centers>\n<EDF Primitive Types>\n");
        for (int32_t i = 0; i < wfn->n_edf; ++i) {
            int32_t kt = qtaim_lxyz_to_keith_type(
                wfn->edf_terms[i].exp_xyz[0], wfn->edf_terms[i].exp_xyz[1], wfn->edf_terms[i].exp_xyz[2]);
            if (kt <= 0) kt = 1;
            fprintf(fp, " %d%s", kt, (i % 5 == 4 || i == wfn->n_edf - 1) ? "\n" : "");
        }
        fprintf(fp, "</EDF Primitive Types>\n<EDF Primitive Exponents>\n");
        for (int32_t i = 0; i < wfn->n_edf; ++i) {
            fprintf(fp, " %.15e%s", wfn->edf_terms[i].alpha, (i % 5 == 4 || i == wfn->n_edf - 1) ? "\n" : "");
        }
        fprintf(fp, "</EDF Primitive Exponents>\n<EDF Primitive Coefficients>\n");
        for (int32_t i = 0; i < wfn->n_edf; ++i) {
            fprintf(fp, " %.15e%s", wfn->edf_terms[i].coeff, (i % 5 == 4 || i == wfn->n_edf - 1) ? "\n" : "");
        }
        fprintf(fp, "</EDF Primitive Coefficients>\n");
    }
    qtaim_wfx_write_em_and_meta(fp, wfn);
    if (qtaim_pair_density_is_lost(wfn)) {
        fprintf(fp, "<QTAIM Pair Density Unavailable>\n 1\n</QTAIM Pair Density Unavailable>\n");
    }
    fprintf(fp, "<End of WFX File>\n");
    fclose(fp);
    free(ctr); free(typ); free(lxyz); free(exps); free(mo_p); free(mo_p_im);
    return QTAIM_OK;
}

qtaim_wfn *qtaim_wfn_create_raw_prims(
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t n_prims,
    const int32_t *prim_center_0based,
    const int32_t *prim_keith_type,
    const int32_t *prim_lxyz_explicit,
    const double *prim_exponents,
    int32_t n_mo,
    const double *mo_occ,
    const double *mo_prim_coeffs,
    const double *rdm1_mo_optional,
    int32_t check_unit_mos,
    double *ortho_err_out,
    int32_t *perm_repaired_out,
    int32_t *status_out)
{
    if (n_atoms < 1 || !atomic_Z || !atom_xyz || n_prims < 1 || !prim_center_0based ||
        (!prim_keith_type && !prim_lxyz_explicit) || !prim_exponents ||
        n_mo < 1 || !mo_occ || !mo_prim_coeffs) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    if (n_prims > QTAIM_MAX_SQUARE || n_mo > QTAIM_MAX_SQUARE) { /* the square matrices over them are indexed in 32 bits */
        if (status_out) *status_out = QTAIM_ERR_RANGE;
        return NULL;
    }
    if (!qtaim_all_finite(atomic_Z, (size_t)n_atoms) || !qtaim_coords_ok(atom_xyz, 3 * (size_t)n_atoms) ||
        !qtaim_alphas_ok(prim_exponents, (size_t)n_prims) || !qtaim_all_finite(mo_occ, (size_t)n_mo) ||
        !qtaim_all_finite(mo_prim_coeffs, (size_t)n_mo * (size_t)n_prims) ||
        (rdm1_mo_optional && !qtaim_all_finite(rdm1_mo_optional, (size_t)n_mo * (size_t)n_mo))) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    double *Z   = (double *)malloc((size_t)n_atoms * sizeof(double));
    double *xyz = (double *)malloc((size_t)(3 * n_atoms) * sizeof(double));
    double *occ = (double *)malloc((size_t)n_mo * sizeof(double));
    double *C   = (double *)malloc((size_t)n_mo * (size_t)n_prims * sizeof(double));
    if (!Z || !xyz || !occ || !C) {
        free(Z); free(xyz); free(occ); free(C);
        if (status_out) *status_out = QTAIM_ERR_NOMEM;
        return NULL;
    }
    memcpy(Z,   atomic_Z,       (size_t)n_atoms * sizeof(double));
    memcpy(xyz, atom_xyz,       (size_t)(3 * n_atoms) * sizeof(double));
    memcpy(occ, mo_occ,         (size_t)n_mo * sizeof(double));
    memcpy(C,   mo_prim_coeffs, (size_t)n_mo * (size_t)n_prims * sizeof(double));

    qtaim_wfn *wfn = qtaim_finalize_raw_prim_wfn(
        n_atoms, Z, xyz, n_prims, prim_center_0based, prim_keith_type, prim_lxyz_explicit,
        prim_exponents, n_mo, occ, C, NULL, rdm1_mo_optional, check_unit_mos, NULL,
        ortho_err_out, perm_repaired_out, status_out);
    if (wfn && !check_unit_mos && ortho_err_out) {
        /* Report |Tr(D_AO S_prim) - nelec| for multi-channel 2c/4c spinor expansions */
        double *S = (double *)calloc((size_t)n_prims * (size_t)n_prims, sizeof(double));
        if (S && qtaim_md_int1e(wfn, S, NULL, NULL) == QTAIM_OK) {
            double tr = 0.0;
            for (size_t k = 0; k < (size_t)n_prims * (size_t)n_prims; ++k) {
                tr += wfn->dm1_ao[k] * S[k];
            }
            *ortho_err_out = fabs(tr - wfn->nelec);
        }
        free(S);
    }
    return wfn;
}

/* -------------------------------------------------------------------------
 * Restricted (open-shell) Hartree-Fock for the geometry-only constructor
 * ------------------------------------------------------------------------- */

#define QCAVE_DIIS 8

/* Gaussian elimination with partial pivoting; returns 0 for a numerically singular system */
static int qcave_solve(int n, double *A, double *b)
{
    for (int k = 0; k < n; ++k) {
        int piv = k;
        for (int i = k + 1; i < n; ++i) {
            if (fabs(A[i * n + k]) > fabs(A[piv * n + k])) piv = i;
        }
        if (!(fabs(A[piv * n + k]) > 1e-14)) return 0;
        for (int j = 0; j < n; ++j) {
            double t = A[k * n + j]; A[k * n + j] = A[piv * n + j]; A[piv * n + j] = t;
        }
        double t = b[k]; b[k] = b[piv]; b[piv] = t;
        for (int i = k + 1; i < n; ++i) {
            double f = A[i * n + k] / A[k * n + k];
            for (int j = k; j < n; ++j) A[i * n + j] -= f * A[k * n + j];
            b[i] -= f * b[k];
        }
    }
    for (int k = n - 1; k >= 0; --k) {
        for (int j = k + 1; j < n; ++j) b[k] -= A[k * n + j] * b[j];
        b[k] /= A[k * n + k];
    }
    return 1;
}

/* out = op(A) B op(C) for square m x m matrices */
static void qcave_triple(int m, int ta, const double *A, const double *B, int tc, const double *C, double *tmp,
                         double *out)
{
    qtaim_dgemm(0, tc, m, m, m, 1.0, B, C, 0.0, tmp);
    qtaim_dgemm(ta, 0, m, m, m, 1.0, A, tmp, 0.0, out);
}

/* RHF / ROHF (Roothaan effective Fock operator) with direct J and K and DIIS. ints may be NULL for one electron.
 * C_out[nao * nao]: orbitals in columns, occupied first. e_out: electronic energy. Returns 1 only if the orbital
 * gradient fell below 1e-7 and the energy change below 1e-10. */
static int qtaim_geometry_scf(
    qtaim_ctx *ctx,
    const qtaim_ints *ints,
    int32_t nao,
    int32_t n_closed,
    int32_t n_open,
    const double *S,
    const double *H,
    double level_shift,
    int damped_start,
    int max_iter,
    double *C_out,
    double *e_out)
{
    size_t n = (size_t)nao, nn = n * n;
    int32_t n_occ = n_closed + n_open, n_dm = (n_open > 0) ? 2 : 1;
    double *work = (double *)calloc((size_t)(20 + 2 * QCAVE_DIIS) * nn + 2 * n, sizeof(double));
    if (!work) return 0;
    double *Us = work, *X = Us + nn, *U = X + nn, *C = U + nn, *D = C + nn, *J = D + 2 * nn, *K = J + 2 * nn;
    double *Fa = K + 2 * nn, *Fb = Fa + nn, *fa = Fb + nn, *fb = fa + nn, *Feff = fb + nn, *G = Feff + nn;
    double *T1 = G + nn, *T2 = T1 + nn, *Fx = T2 + nn, *hist_F = Fx + nn, *hist_e = hist_F + QCAVE_DIIS * nn;
    double *Fdamp = hist_e + QCAVE_DIIS * nn, *ev = Fdamp + nn, *s_ev = ev + n;
    int done = 0;

    /* canonical orthogonalisation, dropping eigenvalues below 1e-9 of the largest (Principle 6) */
    qtaim_dsyev(nao, S, s_ev, Us);
    double s_max = (s_ev[nao - 1] > 0.0) ? s_ev[nao - 1] : 1.0;
    int m = 0;
    for (int32_t i = 0; i < nao; ++i) m += (s_ev[i] > 1e-9 * s_max);
    if (m < n_occ) goto out;
    for (int32_t i = 0, k = 0; i < nao; ++i) {
        if (!(s_ev[i] > 1e-9 * s_max)) continue;
        for (int32_t mu = 0; mu < nao; ++mu) X[(size_t)mu * m + k] = Us[(size_t)mu * n + i] / sqrt(s_ev[i]);
        ++k;
    }
    /* core-Hamiltonian guess */
    qtaim_dgemm(0, 0, nao, m, nao, 1.0, H, X, 0.0, T1);
    qtaim_dgemm(1, 0, m, m, nao, 1.0, X, T1, 0.0, Fx);
    qtaim_dsyev(m, Fx, ev, U);
    qtaim_dgemm(0, 0, nao, m, m, 1.0, X, U, 0.0, C);
    if (!ints) {
        *e_out = ev[0];
        for (int32_t mu = 0; mu < nao; ++mu) {
            for (int k = 0; k < m; ++k) C_out[(size_t)mu * n + k] = C[(size_t)mu * m + k];
        }
        done = 1;
        goto out;
    }

    double e_prev = 0.0;
    int n_hist = 0, next = 0;
    for (int iter = 0; iter < max_iter; ++iter) {
        qtaim_dgemm(0, 0, nao, m, m, 1.0, X, U, 0.0, C);
        for (size_t mu = 0; mu < n; ++mu) {
            for (size_t nu = 0; nu < n; ++nu) {
                double dc = 0.0, dop = 0.0;
                for (int32_t k = 0; k < n_closed; ++k) dc += C[mu * m + k] * C[nu * m + k];
                for (int32_t k = n_closed; k < n_occ; ++k) dop += C[mu * m + k] * C[nu * m + k];
                D[mu * n + nu] = dc + dop;                       /* alpha */
                if (n_dm == 2) D[nn + mu * n + nu] = dc;         /* beta */
            }
        }
        if (qtaim_ints_jk(ctx, ints, n_dm, D, QTAIM_INTS_TAU_DEFAULT, J, K, NULL) != QTAIM_OK) goto out;
        const double *Db = (n_dm == 2) ? D + nn : D;
        double e = 0.0;
        for (size_t k = 0; k < nn; ++k) {
            double j_tot = (n_dm == 2) ? J[k] + J[nn + k] : 2.0 * J[k];
            Fa[k] = H[k] + j_tot - K[k];
            Fb[k] = H[k] + j_tot - ((n_dm == 2) ? K[nn + k] : K[k]);
            e += 0.5 * (D[k] * (H[k] + Fa[k]) + Db[k] * (H[k] + Fb[k]));
        }
        qtaim_dgemm(0, 0, nao, m, nao, 1.0, Fa, C, 0.0, T1);
        qtaim_dgemm(1, 0, m, m, nao, 1.0, C, T1, 0.0, fa);
        qtaim_dgemm(0, 0, nao, m, nao, 1.0, Fb, C, 0.0, T1);
        qtaim_dgemm(1, 0, m, m, nao, 1.0, C, T1, 0.0, fb);
        double g_max = 0.0;
        for (int a = 0; a < m; ++a) {
            int ca = (a < n_closed) ? 0 : ((a < n_occ) ? 1 : 2);
            for (int b = 0; b < m; ++b) {
                int cb = (b < n_closed) ? 0 : ((b < n_occ) ? 1 : 2);
                double avg = 0.5 * (fa[a * m + b] + fb[a * m + b]);
                double v = avg;
                if (ca + cb == 1) v = fb[a * m + b];        /* closed-open */
                else if (ca + cb == 3) v = fa[a * m + b];   /* open-virtual */
                Feff[a * m + b] = v;
                G[a * m + b] = (ca == cb) ? 0.0 : ((ca < cb) ? v : -v);
                if (ca != cb) g_max = fmax(g_max, fabs(v));
            }
        }
        if (iter > 0 && g_max < 1e-7 && fabs(e - e_prev) < 1e-10) {
            *e_out = e;
            for (int32_t mu = 0; mu < nao; ++mu) {
                for (int k = 0; k < m; ++k) C_out[(size_t)mu * n + k] = C[(size_t)mu * m + k];
            }
            done = 1;
            goto out;
        }
        e_prev = e;
        qcave_triple(m, 0, U, Feff, 1, U, T1, Fx);
        if (damped_start && g_max > 0.1 && iter < 40 && n_hist == 0) {
            /* average with the previous operator until the gradient is small enough for extrapolation */
            if (iter > 0) {
                for (size_t k = 0; k < (size_t)m * m; ++k) Fx[k] = 0.7 * Fx[k] + 0.3 * Fdamp[k];
            }
            memcpy(Fdamp, Fx, (size_t)m * m * sizeof(double));
            memcpy(T2, Fx, (size_t)m * m * sizeof(double));
            qtaim_dsyev(m, T2, ev, U);
            continue;
        }
        /* DIIS in the orthonormal basis X */
        memcpy(hist_F + (size_t)next * nn, Fx, (size_t)m * m * sizeof(double));
        qcave_triple(m, 0, U, G, 1, U, T1, hist_e + (size_t)next * nn);
        next = (next + 1) % QCAVE_DIIS;
        if (n_hist < QCAVE_DIIS) ++n_hist;
        int last = (next + QCAVE_DIIS - 1) % QCAVE_DIIS;
        memcpy(Fx, hist_F + (size_t)last * nn, (size_t)m * m * sizeof(double));
        for (int used = n_hist; used >= 2; --used) {
            double B[(QCAVE_DIIS + 1) * (QCAVE_DIIS + 1)], rhs[QCAVE_DIIS + 1];
            int dim = used + 1, slot[QCAVE_DIIS];
            for (int i = 0; i < used; ++i) slot[i] = (next + QCAVE_DIIS - 1 - i) % QCAVE_DIIS;
            double scale = 0.0;
            for (int i = 0; i < used; ++i) {
                for (int j = 0; j < used; ++j) {
                    double v = 0.0;
                    for (size_t k = 0; k < (size_t)m * m; ++k) {
                        v += hist_e[(size_t)slot[i] * nn + k] * hist_e[(size_t)slot[j] * nn + k];
                    }
                    B[i * dim + j] = v;
                    scale = fmax(scale, fabs(v));
                }
            }
            if (!(scale > 0.0)) break;
            for (int i = 0; i < used; ++i) {
                for (int j = 0; j < used; ++j) B[i * dim + j] /= scale;
                B[i * dim + used] = B[used * dim + i] = 1.0;
                rhs[i] = 0.0;
            }
            B[used * dim + used] = 0.0;
            rhs[used] = 1.0;
            if (!qcave_solve(dim, B, rhs)) continue;
            memset(Fx, 0, (size_t)m * m * sizeof(double));
            for (int i = 0; i < used; ++i) {
                for (size_t k = 0; k < (size_t)m * m; ++k) Fx[k] += rhs[i] * hist_F[(size_t)slot[i] * nn + k];
            }
            break;
        }
        if (level_shift > 0.0) {
            for (int a = 0; a < m; ++a) {
                for (int b = 0; b < m; ++b) {
                    double v = 0.0;
                    for (int k = n_closed; k < m; ++k) v += ((k < n_occ) ? 0.5 : 1.0) * U[a * m + k] * U[b * m + k];
                    Fx[a * m + b] += level_shift * v;
                }
            }
        }
        memcpy(T2, Fx, (size_t)m * m * sizeof(double));
        qtaim_dsyev(m, T2, ev, U);
    }
out:
    free(work);
    return done;
}

qtaim_wfn *qtaim_wfn_from_geometry(
    qtaim_ctx *ctx,
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t net_charge,
    int32_t multiplicity,
    double *scf_energy_out)
{
    if (n_atoms < 1 || !atomic_Z || !atom_xyz) return NULL;
    int32_t z_sum = 0;
    for (int32_t a = 0; a < n_atoms; ++a) z_sum += (int32_t)llround(atomic_Z[a]);
    int32_t nelec = z_sum - net_charge;
    if (nelec < 1) return NULL;
    int32_t mult = (multiplicity >= 1) ? multiplicity : ((nelec & 1) ? 2 : 1);
    int32_t n_open = mult - 1;
    if (n_open < 0 || n_open > nelec || ((nelec - n_open) & 1) != 0) {
        n_open = (nelec & 1);
    }
    int32_t n_closed = (nelec - n_open) / 2;
    int32_t n_occ = n_closed + n_open;

    /* Build compact Jensen-style tight-nucleus Spherical-Harmonic GTO basis per atom */
    int32_t max_sh = 12 * n_atoms;
    int32_t *sh_a = (int32_t *)calloc((size_t)max_sh, sizeof(int32_t));
    int32_t *sh_l = (int32_t *)calloc((size_t)max_sh, sizeof(int32_t));
    int32_t *sh_n = (int32_t *)calloc((size_t)max_sh, sizeof(int32_t));
    double  *exps = (double *)calloc((size_t)(max_sh * 4), sizeof(double));
    double  *cfs  = (double *)calloc((size_t)(max_sh * 4), sizeof(double));
    if (!sh_a || !sh_l || !sh_n || !exps || !cfs) {
        free(sh_a); free(sh_l); free(sh_n); free(exps); free(cfs);
        return NULL;
    }

    int32_t n_sh = 0, ip = 0, nao = 0;
    for (int32_t a = 0; a < n_atoms; ++a) {
        double z = atomic_Z[a];
        if (z <= 2.5) {
            /* H, He: tight Fermi-contact contracted core + 3 split valence s + 1p polarization */
            double z2 = z * z;
            sh_a[n_sh] = a; sh_l[n_sh] = 0; sh_n[n_sh] = 3;
            exps[ip] = 260.0 * z2; cfs[ip++] = 0.0062;
            exps[ip] =  39.0 * z2; cfs[ip++] = 0.0460;
            exps[ip] =   8.8 * z2; cfs[ip++] = 0.2200;
            ++n_sh; nao += 1;
            const double val_s[3] = {2.10 * z2, 0.58 * z2, 0.165 * z2};
            for (int k = 0; k < 3; ++k) {
                sh_a[n_sh] = a; sh_l[n_sh] = 0; sh_n[n_sh] = 1;
                exps[ip] = val_s[k]; cfs[ip++] = 1.0;
                ++n_sh; nao += 1;
            }
            sh_a[n_sh] = a; sh_l[n_sh] = 1; sh_n[n_sh] = 1;
            exps[ip] = 0.85 * z2; cfs[ip++] = 1.0;
            ++n_sh; nao += 3;
        } else {
            /* Z >= 3 (Li..): tight 1s core + 2s/2p split valence + Spherical 5d polarization */
            double z2 = z * z;
            double zeff = (z > 2.0) ? (0.35 * (z - 2.0) + 0.65) : 1.0;
            double zv2 = zeff * zeff;
            sh_a[n_sh] = a; sh_l[n_sh] = 0; sh_n[n_sh] = 4;
            exps[ip] = 180.0 * z2; cfs[ip++] = 0.0045;
            exps[ip] =  27.0 * z2; cfs[ip++] = 0.0340;
            exps[ip] =   5.8 * z2; cfs[ip++] = 0.1850;
            exps[ip] =   1.4 * z2; cfs[ip++] = 0.5600;
            ++n_sh; nao += 1;

            sh_a[n_sh] = a; sh_l[n_sh] = 0; sh_n[n_sh] = 1;
            exps[ip] = 0.45 * z2; cfs[ip++] = 1.0;
            ++n_sh; nao += 1;

            const double vs2[2] = {0.52 * zv2, 0.14 * zv2};
            for (int k = 0; k < 2; ++k) {
                sh_a[n_sh] = a; sh_l[n_sh] = 0; sh_n[n_sh] = 1;
                exps[ip] = vs2[k]; cfs[ip++] = 1.0;
                ++n_sh; nao += 1;
            }
            const double vp2[2] = {1.15 * zv2, 0.26 * zv2};
            for (int k = 0; k < 2; ++k) {
                sh_a[n_sh] = a; sh_l[n_sh] = 1; sh_n[n_sh] = 1;
                exps[ip] = vp2[k]; cfs[ip++] = 1.0;
                ++n_sh; nao += 3;
            }
            sh_a[n_sh] = a; sh_l[n_sh] = 2; sh_n[n_sh] = 1;
            exps[ip] = 0.55 * zv2; cfs[ip++] = 1.0;
            ++n_sh; nao += 5;
        }
    }

    double dummy_occ[1] = {1.0};
    double *dummy_C = (double *)calloc((size_t)nao, sizeof(double));
    dummy_C[0] = 1.0;
    qtaim_wfn *seed = qtaim_wfn_create_gto(
        n_atoms, atomic_Z, atom_xyz, n_sh, sh_a, sh_l, sh_n, exps, cfs, 0, 1, 1, dummy_occ, dummy_C);
    free(dummy_C);
    if (!seed || n_occ > nao) {
        qtaim_wfn_destroy(seed);
        free(sh_a); free(sh_l); free(sh_n); free(exps); free(cfs);
        return NULL;
    }

    size_t nn = (size_t)nao * (size_t)nao;
    double *S = (double *)calloc(nn, sizeof(double));
    double *H = (double *)calloc(nn, sizeof(double));
    double *V = (double *)calloc(nn, sizeof(double));
    double *C_orb = (double *)calloc(nn, sizeof(double));

    double v_nn = 0.0;
    for (int32_t a = 0; a < n_atoms; ++a) {
        for (int32_t b = a + 1; b < n_atoms; ++b) {
            double dx = atom_xyz[3*a+0] - atom_xyz[3*b+0];
            double dy = atom_xyz[3*a+1] - atom_xyz[3*b+1];
            double dz = atom_xyz[3*a+2] - atom_xyz[3*b+2];
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            if (r > 1e-12) v_nn += atomic_Z[a] * atomic_Z[b] / r;
        }
    }

    double e_scf = 0.0;
    int converged = 0;
    if (S && H && V && C_orb && qtaim_md_int1e(seed, S, H, V) == QTAIM_OK) {
        for (size_t k = 0; k < nn; ++k) H[k] += V[k];
        qtaim_ints *ints = (nelec >= 2) ? qtaim_ints_create(seed) : NULL;
        if (nelec < 2 || ints) {
            /* Hartree-Fock has several stationary points: DIIS is started both from damped iterations and
             * directly, and the lowest converged energy is kept; level shifts only if neither converges */
            static const double shift[4] = {0.0, 0.0, 0.3, 1.0};
            static const int damped[4] = {1, 0, 1, 1};
            static const int max_iter[4] = {120, 60, 200, 400};
            double *C_try = (double *)malloc(nn * sizeof(double));
            for (int attempt = 0; C_try && attempt < 4 && !(converged && (attempt >= 2 || !ints)); ++attempt) {
                double e_try = 0.0;
                if (!qtaim_geometry_scf(ctx, ints, nao, n_closed, n_open, S, H, shift[attempt], damped[attempt],
                                       max_iter[attempt], C_try, &e_try)) {
                    continue;
                }
                if (!converged || e_try < e_scf - 1e-9) {
                    e_scf = e_try;
                    memcpy(C_orb, C_try, nn * sizeof(double));
                }
                converged = 1;
            }
            free(C_try);
        }
        qtaim_ints_destroy(ints);
    }
    free(S); free(H); free(V);
    if (!converged) {
        qtaim_wfn_destroy(seed);
        free(C_orb); free(sh_a); free(sh_l); free(sh_n); free(exps); free(cfs);
        return NULL;
    }
    e_scf += v_nn;

    double *occ_out = (double *)calloc((size_t)n_occ, sizeof(double));
    double *no_C    = (double *)calloc((size_t)(n_occ * nao), sizeof(double));
    for (int32_t k = 0; k < n_occ; ++k) {
        occ_out[k] = (k < n_closed) ? 2.0 : 1.0;
        for (int32_t mu = 0; mu < nao; ++mu) {
            no_C[k * nao + mu] = C_orb[mu * nao + k];
        }
    }
    qtaim_wfn *res = qtaim_wfn_create_gto(
        n_atoms, atomic_Z, atom_xyz, n_sh, sh_a, sh_l, sh_n, exps, cfs, 0, 1, n_occ, occ_out, no_C);
    if (res && nelec >= 2) {
        if (n_open > 0) {
            /* high-spin restricted open shell: every singly occupied orbital is alpha */
            res->no_spin = (uint8_t *)calloc((size_t)n_occ, sizeof(uint8_t));
            for (int32_t k = n_closed; res->no_spin && k < n_occ; ++k) res->no_spin[k] = QTAIM_SPIN_ALPHA;
        }
        res->pair_unavailable = 1;
        if (n_open > 0 && !res->no_spin) qtaim_wfn_mark_pair_unavailable(res);
        else (void)qtaim_wfn_set_rhf_exchange_cumulant(res);
    }
    if (scf_energy_out) *scf_energy_out = e_scf;

    qtaim_wfn_destroy(seed);
    free(occ_out); free(no_C); free(C_orb);
    free(sh_a); free(sh_l); free(sh_n); free(exps); free(cfs);
    return res;
}

qtaim_wfn *qtaim_wfn_from_caveman(
    qtaim_ctx *ctx,
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t net_charge,
    int32_t multiplicity,
    double *scf_energy_out)
{
    return qtaim_wfn_from_geometry(ctx, n_atoms, atomic_Z, atom_xyz, net_charge, multiplicity, scf_energy_out);
}

/* -------------------------------------------------------------------------
 * Expanded QTAIM-WFX-3.0: File I/O, EM / Pulse / GIAO, Frequency Response,
 * Nuclear Velocities & Multi-Frame Time Trajectories
 * ------------------------------------------------------------------------- */

static char *qtaim_wfx_read_entire_file(const char *path, size_t *len_out, int32_t *status_out)
{
    if (len_out) *len_out = 0;
    if (status_out) *status_out = QTAIM_OK;
    if (!path) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        if (status_out) *status_out = QTAIM_ERR_IO;
        return NULL;
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        if (status_out) *status_out = QTAIM_ERR_IO;
        return NULL;
    }
    long file_size = ftell(fp);
    int too_large = 0;
#if ULONG_MAX >= SIZE_MAX
    too_large = (unsigned long)file_size > SIZE_MAX - 1;
#endif
    if (file_size <= 0 || fseek(fp, 0, SEEK_SET) != 0 || too_large) {
        fclose(fp);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return NULL;
    }
    size_t capacity = (size_t)file_size;
    char *buf = (char *)malloc(capacity + 1);
    if (!buf) {
        fclose(fp);
        if (status_out) *status_out = QTAIM_ERR_NOMEM;
        return NULL;
    }
    size_t nread = fread(buf, 1, capacity, fp);
    int io_error = ferror(fp);
    fclose(fp);
    if (io_error || nread != capacity) {
        free(buf);
        if (status_out) *status_out = QTAIM_ERR_IO;
        return NULL;
    }
    buf[nread] = '\0';
    if (len_out) *len_out = nread;
    return buf;
}

static int qtaim_wfx_strieq(const char *a, const char *b)
{
    if (!a || !b) return 0;
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return 0;
        ++a; ++b;
    }
    return *a == '\0' && *b == '\0';
}

typedef struct qtaim_strbuf {
    char *data;
    size_t len;
    size_t cap;
} qtaim_strbuf;

static int qtaim_sb_ensure(qtaim_strbuf *sb, size_t need)
{
    if (need >= SIZE_MAX / 2) return 0;
    if (need + 1 <= sb->cap) return 1;
    size_t ncap = sb->cap ? sb->cap : 1024;
    while (ncap < need + 1) {
        if (ncap > SIZE_MAX / 2) return 0;
        ncap *= 2;
    }
    char *nd = (char *)realloc(sb->data, ncap);
    if (!nd) return 0;
    sb->data = nd;
    sb->cap = ncap;
    return 1;
}

static int qtaim_sb_append_n(qtaim_strbuf *sb, const char *s, size_t n)
{
    if (n > SIZE_MAX / 2 || sb->len > SIZE_MAX / 2 - n) return 0;
    if (!qtaim_sb_ensure(sb, sb->len + n)) return 0;
    if (n > 0) memcpy(sb->data + sb->len, s, n);
    sb->len += n;
    sb->data[sb->len] = '\0';
    return 1;
}

static void qtaim_sb_erase_tag(qtaim_strbuf *sb, const char *tag_name)
{
    char open[96], close[96];
    if (!sb->data ||
        snprintf(open, sizeof(open), "<%s>", tag_name) >= (int)sizeof(open) ||
        snprintf(close, sizeof(close), "</%s>", tag_name) >= (int)sizeof(close)) return;
    char *po = strstr(sb->data, open);
    if (!po) return;
    char *pc = strstr(po + strlen(open), close);
    if (!pc) return;
    size_t start = (size_t)(po - sb->data);
    size_t end = (size_t)(pc - sb->data) + strlen(close);
    while (end < sb->len && (sb->data[end] == '\r' || sb->data[end] == '\n')) ++end;
    memmove(sb->data + start, sb->data + end, sb->len - end + 1);
    sb->len -= (end - start);
}

static int qtaim_sb_upsert_tag(qtaim_strbuf *sb, const char *tag_name, const char *elem, size_t elem_len)
{
    char open[96], close[96];
    if (snprintf(open, sizeof(open), "<%s>", tag_name) >= (int)sizeof(open) ||
        snprintf(close, sizeof(close), "</%s>", tag_name) >= (int)sizeof(close)) return 0;
    char *po = sb->data ? strstr(sb->data, open) : NULL;
    if (po) {
        char *pc = strstr(po + strlen(open), close);
        if (pc) {
            size_t start = (size_t)(po - sb->data);
            size_t old_end = (size_t)(pc - sb->data) + strlen(close);
            size_t old_len = old_end - start;
            if (elem_len > old_len && !qtaim_sb_ensure(sb, sb->len + (elem_len - old_len))) return 0;
            po = sb->data + start;
            memmove(po + elem_len, sb->data + old_end, sb->len - old_end + 1);
            memcpy(po, elem, elem_len);
            sb->len = sb->len - old_len + elem_len;
            return 1;
        }
    }
    char *eof_tag = sb->data ? strstr(sb->data, "<End of WFX File>") : NULL;
    size_t ins = eof_tag ? (size_t)(eof_tag - sb->data) : sb->len;
    if (!qtaim_sb_ensure(sb, sb->len + elem_len + 2)) return 0;
    memmove(sb->data + ins + elem_len + 1, sb->data + ins, sb->len - ins + 1);
    memcpy(sb->data + ins, elem, elem_len);
    sb->data[ins + elem_len] = '\n';
    sb->len += elem_len + 1;
    return 1;
}

static int qtaim_wfx_has_frames(const char *buf)
{
    return buf && (strstr(buf, "<Time-Dependent Wavefunction Frames>") != NULL ||
                   strstr(buf, "<Frame>") != NULL);
}

static int32_t qtaim_wfx_collect_frames(
    const char *buf,
    const char ***opens_out,
    const char ***closes_out,
    const char **sec_open_out,
    const char **sec_close_end_out,
    int32_t *count_out)
{
    if (opens_out) *opens_out = NULL;
    if (closes_out) *closes_out = NULL;
    if (sec_open_out) *sec_open_out = NULL;
    if (sec_close_end_out) *sec_close_end_out = NULL;
    if (count_out) *count_out = 0;
    if (!buf) return QTAIM_ERR_ARG;

    const char *sec_open = strstr(buf, "<Time-Dependent Wavefunction Frames>");
    const char *scan_begin = buf;
    const char *scan_end = buf + strlen(buf);
    if (sec_open) {
        const char sec_open_tag[] = "<Time-Dependent Wavefunction Frames>";
        const char sec_close_tag[] = "</Time-Dependent Wavefunction Frames>";
        const char *sec_close = strstr(sec_open + sizeof(sec_open_tag) - 1, sec_close_tag);
        if (!sec_close) return QTAIM_ERR_PARSE;
        scan_begin = sec_open + sizeof(sec_open_tag) - 1;
        scan_end = sec_close;
        const char *outer_f = strstr(buf, "<Frame>");
        if (outer_f && outer_f < sec_open) return QTAIM_ERR_PARSE;
        const char *tail_f = strstr(sec_close + sizeof(sec_close_tag) - 1, "<Frame>");
        if (tail_f) return QTAIM_ERR_PARSE;
        if (sec_open_out) *sec_open_out = sec_open;
        if (sec_close_end_out) *sec_close_end_out = sec_close + sizeof(sec_close_tag) - 1;
    }

    size_t cap = 8;
    int32_t count = 0;
    const char **opens = opens_out ? (const char **)malloc(cap * sizeof(*opens)) : NULL;
    const char **closes = closes_out ? (const char **)malloc(cap * sizeof(*closes)) : NULL;
    if ((opens_out && !opens) || (closes_out && !closes)) {
        free((void *)opens);
        free((void *)closes);
        return QTAIM_ERR_NOMEM;
    }

    const char *cur = scan_begin;
    const char open_tag[] = "<Frame>";
    const char close_tag[] = "</Frame>";
    while (cur < scan_end) {
        const char *f_open = strstr(cur, open_tag);
        if (!f_open || f_open >= scan_end) break;
        const char *f_close = strstr(f_open + sizeof(open_tag) - 1, close_tag);
        if (!f_close || f_close >= scan_end) {
            free((void *)opens);
            free((void *)closes);
            return QTAIM_ERR_PARSE;
        }
        const char *nested = strstr(f_open + sizeof(open_tag) - 1, open_tag);
        if (nested && nested < f_close) {
            free((void *)opens);
            free((void *)closes);
            return QTAIM_ERR_PARSE;
        }
        if ((opens_out || closes_out) && (size_t)count == cap) {
            if (cap > SIZE_MAX / 2) {
                free((void *)opens);
                free((void *)closes);
                return QTAIM_ERR_NOMEM;
            }
            cap *= 2;
            if (opens_out) {
                const char **no = (const char **)realloc((void *)opens, cap * sizeof(*opens));
                if (!no) { free((void *)opens); free((void *)closes); return QTAIM_ERR_NOMEM; }
                opens = no;
            }
            if (closes_out) {
                const char **nc = (const char **)realloc((void *)closes, cap * sizeof(*closes));
                if (!nc) { free((void *)opens); free((void *)closes); return QTAIM_ERR_NOMEM; }
                closes = nc;
            }
        }
        if (opens_out) opens[count] = f_open;
        if (closes_out) closes[count] = f_close;
        ++count;
        cur = f_close + sizeof(close_tag) - 1;
    }

    const char *nf_tag = qtaim_find_xml_tag(buf, "<Number of Frames>");
    if (nf_tag) {
        int32_t declared = 0;
        if (!qtaim_read_ints(&nf_tag, 1, &declared) || !qtaim_expect(&nf_tag, "</Number of Frames>") ||
            declared < 1 || declared != count) {
            free((void *)opens);
            free((void *)closes);
            return QTAIM_ERR_PARSE;
        }
    } else if (sec_open && count < 1) {
        free((void *)opens);
        free((void *)closes);
        return QTAIM_ERR_PARSE;
    }

    if (count_out) *count_out = count;
    if (opens_out) *opens_out = opens;
    else free((void *)opens);
    if (closes_out) *closes_out = closes;
    else free((void *)closes);
    return QTAIM_OK;
}

static int32_t qtaim_wfx_materialize_frame(
    const char *buf,
    size_t len,
    int32_t frame_index,
    char **mat_buf_out,
    size_t *mat_len_out,
    qtaim_wfx_frame_meta *meta_out,
    int32_t *status_out)
{
    if (mat_buf_out) *mat_buf_out = NULL;
    if (mat_len_out) *mat_len_out = 0;
    const char **opens = NULL, **closes = NULL;
    const char *sec_open = NULL, *sec_close_end = NULL;
    int32_t count = 0;
    int32_t rc = qtaim_wfx_collect_frames(buf, &opens, &closes, &sec_open, &sec_close_end, &count);
    if (rc != QTAIM_OK) {
        if (status_out) *status_out = rc;
        return rc;
    }
    if (frame_index < 0 || frame_index >= count) {
        free((void *)opens);
        free((void *)closes);
        if (status_out) *status_out = QTAIM_ERR_RANGE;
        return QTAIM_ERR_RANGE;
    }

    qtaim_strbuf sb = {0};
    if (sec_open && sec_close_end) {
        if (sec_open < buf || sec_close_end < sec_open ||
            (size_t)(sec_close_end - buf) > len) {
            free((void *)opens); free((void *)closes);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return QTAIM_ERR_PARSE;
        }
        size_t pre = (size_t)(sec_open - buf);
        size_t post = len - (size_t)(sec_close_end - buf);
        if (!qtaim_sb_append_n(&sb, buf, pre) ||
            !qtaim_sb_append_n(&sb, sec_close_end, post)) {
            free(sb.data); free((void *)opens); free((void *)closes);
            if (status_out) *status_out = QTAIM_ERR_NOMEM;
            return QTAIM_ERR_NOMEM;
        }
    } else {
        size_t pos = 0;
        const size_t close_len = strlen("</Frame>");
        for (int32_t i = 0; i < count; ++i) {
            if (opens[i] < buf || closes[i] < opens[i] ||
                (size_t)(closes[i] - buf) + close_len > len ||
                (size_t)(opens[i] - buf) < pos) {
                free(sb.data); free((void *)opens); free((void *)closes);
                if (status_out) *status_out = QTAIM_ERR_PARSE;
                return QTAIM_ERR_PARSE;
            }
            size_t f_start = (size_t)(opens[i] - buf);
            if (!qtaim_sb_append_n(&sb, buf + pos, f_start - pos)) {
                free(sb.data); free((void *)opens); free((void *)closes);
                if (status_out) *status_out = QTAIM_ERR_NOMEM;
                return QTAIM_ERR_NOMEM;
            }
            pos = (size_t)(closes[i] - buf) + close_len;
        }
        if (pos > len || !qtaim_sb_append_n(&sb, buf + pos, len - pos)) {
            free(sb.data); free((void *)opens); free((void *)closes);
            if (status_out) *status_out = QTAIM_ERR_NOMEM;
            return QTAIM_ERR_NOMEM;
        }
    }

    const char *p = opens[frame_index] + strlen("<Frame>");
    const char *f_end = closes[frame_index];
    free((void *)opens);
    free((void *)closes);

    while (p < f_end) {
        while (p < f_end && isspace((unsigned char)*p)) ++p;
        if (p >= f_end) break;
        if (*p != '<') {
            free(sb.data);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return QTAIM_ERR_PARSE;
        }
        const char *gt = (const char *)memchr(p + 1, '>', (size_t)(f_end - (p + 1)));
        if (!gt || gt == p + 1 || p[1] == '/') {
            free(sb.data);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return QTAIM_ERR_PARSE;
        }
        size_t name_len = (size_t)(gt - (p + 1));
        if (name_len >= 90) {
            free(sb.data);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return QTAIM_ERR_PARSE;
        }
        char tag_name[92], close_tag[96];
        memcpy(tag_name, p + 1, name_len);
        tag_name[name_len] = '\0';
        snprintf(close_tag, sizeof(close_tag), "</%s>", tag_name);
        size_t close_len = strlen(close_tag);
        const char *close_pos = strstr(gt + 1, close_tag);
        if (!close_pos || close_pos >= f_end) {
            free(sb.data);
            if (status_out) *status_out = QTAIM_ERR_PARSE;
            return QTAIM_ERR_PARSE;
        }
        const char *elem_end = close_pos + close_len;
        if (strcmp(tag_name, "Frame Index") == 0) {
            const char *vp = gt + 1;
            int32_t fi = 0;
            if (!qtaim_read_ints(&vp, 1, &fi) || !qtaim_expect(&vp, close_tag)) {
                free(sb.data);
                if (status_out) *status_out = QTAIM_ERR_PARSE;
                return QTAIM_ERR_PARSE;
            }
        } else {
            if (strcmp(tag_name, "External Field") == 0) qtaim_sb_erase_tag(&sb, "External Electromagnetic Fields");
            else if (strcmp(tag_name, "External Electromagnetic Fields") == 0) qtaim_sb_erase_tag(&sb, "External Field");
            if (!qtaim_sb_upsert_tag(&sb, tag_name, p, (size_t)(elem_end - p))) {
                free(sb.data);
                if (status_out) *status_out = QTAIM_ERR_NOMEM;
                return QTAIM_ERR_NOMEM;
            }
        }
        p = elem_end;
    }

    if (meta_out) {
        memset(meta_out, 0, sizeof(*meta_out));
        meta_out->frame_index = frame_index;
        meta_out->time_step_index = frame_index;
    }
    *mat_buf_out = sb.data;
    *mat_len_out = sb.len;
    if (status_out) *status_out = QTAIM_OK;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_parse_em_mode_tok(const char *tok, int32_t *env_out)
{
    if (!tok || !env_out) return 0;
    if (qtaim_wfx_strieq(tok, "STATIC") || strcmp(tok, "0") == 0) { *env_out = QTAIM_EM_ENV_STATIC; return 1; }
    if (qtaim_wfx_strieq(tok, "CW") || strcmp(tok, "1") == 0) { *env_out = QTAIM_EM_ENV_CW; return 1; }
    if (qtaim_wfx_strieq(tok, "GAUSSIAN") || strcmp(tok, "2") == 0) { *env_out = QTAIM_EM_ENV_GAUSSIAN; return 1; }
    if (qtaim_wfx_strieq(tok, "SIN2") || strcmp(tok, "3") == 0) { *env_out = QTAIM_EM_ENV_SIN2; return 1; }
    if (qtaim_wfx_strieq(tok, "TRAPEZOIDAL") || strcmp(tok, "4") == 0) { *env_out = QTAIM_EM_ENV_TRAPEZOIDAL; return 1; }
    return 0;
}

static int32_t qtaim_wfx_parse_freq_blocks(
    const char *buf,
    size_t len,
    const char *sec_name,
    const char *blk_name,
    int is_2rdm,
    int32_t *count_out,
    void **blocks_out)
{
    char sec_open[80], sec_close[80], blk_open[64], blk_close[64];
    if (snprintf(sec_open, sizeof(sec_open), "<%s>", sec_name) >= (int)sizeof(sec_open) ||
        snprintf(sec_close, sizeof(sec_close), "</%s>", sec_name) >= (int)sizeof(sec_close) ||
        snprintf(blk_open, sizeof(blk_open), "<%s>", blk_name) >= (int)sizeof(blk_open) ||
        snprintf(blk_close, sizeof(blk_close), "</%s>", blk_name) >= (int)sizeof(blk_close)) {
        return QTAIM_ERR_PARSE;
    }
    const char *sec = qtaim_find_xml_tag(buf, sec_open);
    if (!sec) return QTAIM_OK;
    const char *sec_end = strstr(sec, sec_close);
    if (!sec_end) return QTAIM_ERR_PARSE;

    size_t blk_open_len = strlen(blk_open), blk_close_len = strlen(blk_close);
    int32_t n_blocks = 0;
    const char *scan = sec;
    while (scan < sec_end) {
        const char *bo = strstr(scan, blk_open);
        if (!bo || bo >= sec_end) break;
        const char *bc = strstr(bo + blk_open_len, blk_close);
        if (!bc || bc >= sec_end) return QTAIM_ERR_PARSE;
        ++n_blocks;
        scan = bc + blk_close_len;
    }
    if (n_blocks == 0) return QTAIM_OK;

    qtaim_freq_rdm_block *blocks = (qtaim_freq_rdm_block *)calloc((size_t)n_blocks, sizeof(*blocks));
    if (!blocks) return QTAIM_ERR_NOMEM;

    const char *cur = sec;
    int32_t idx = 0;
    while (cur < sec_end && idx < n_blocks) {
        const char *bo = strstr(cur, blk_open);
        if (!bo || bo >= sec_end) break;
        const char *body = bo + blk_open_len;
        const char *bc = strstr(body, blk_close);
        if (!bc || bc >= sec_end) {
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_PARSE;
        }
        while (body < bc && isspace((unsigned char)*body)) ++body;
        const char *line_end = (const char *)memchr(body, '\n', (size_t)(bc - body));
        if (!line_end) {
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_PARSE;
        }
        char label[64];
        double hdr_d[2] = {0.0, 0.0};
        int32_t hdr_i[2] = {0, 0};
        const char *bcur = body;
        if (!qtaim_wfx_4c_read_token(&bcur, line_end, label, sizeof(label)) ||
            !qtaim_read_reals(&bcur, 2, hdr_d) || bcur > line_end ||
            !qtaim_read_ints(&bcur, 2, hdr_i) || bcur > line_end ||
            (hdr_i[0] != 0 && hdr_i[0] != 1) || hdr_i[1] < 1) {
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_PARSE;
        }
        while (bcur < line_end && isspace((unsigned char)*bcur)) ++bcur;
        if (bcur != line_end) {
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_PARSE;
        }

        size_t d2 = 0, n_elems = 0;
        int ok_sz = qtaim_wfx_4c_mul_size((size_t)hdr_i[1], (size_t)hdr_i[1], &d2);
        if (ok_sz && is_2rdm) ok_sz = qtaim_wfx_4c_mul_size(d2, d2, &n_elems);
        else if (ok_sz) n_elems = d2;
        if (!ok_sz || n_elems == 0 || n_elems > (size_t)INT32_MAX || n_elems > len) {
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_PARSE;
        }

        double *re = (double *)calloc(n_elems, sizeof(double));
        double *im = (double *)calloc(n_elems, sizeof(double));
        if (!re || !im) {
            free(re); free(im);
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_NOMEM;
        }
        const char *rbody = line_end + 1;
        if (!qtaim_wfx_4c_read_span_reals(rbody, bc, "Real Part", n_elems, re)) {
            free(re); free(im);
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_PARSE;
        }
        const char *im_open = strstr(rbody, "<Imag Part>");
        if (im_open && im_open < bc &&
            !qtaim_wfx_4c_read_span_reals(rbody, bc, "Imag Part", n_elems, im)) {
            free(re); free(im);
            qtaim_freq_rdm_blocks_free(blocks, n_blocks);
            return QTAIM_ERR_PARSE;
        }

        blocks[idx].block_index = idx;
        snprintf(blocks[idx].label, sizeof(blocks[idx].label), "%s", label);
        blocks[idx].omega_au = hdr_d[0];
        blocks[idx].damping_au = hdr_d[1];
        blocks[idx].is_4c = hdr_i[0];
        blocks[idx].dim = hdr_i[1];
        blocks[idx].re = re;
        blocks[idx].im = im;
        ++idx;
        cur = bc + blk_close_len;
    }

    qtaim_freq_rdm_blocks_free(*blocks_out, *count_out);
    *blocks_out = blocks;
    *count_out = n_blocks;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_parse_em_extensions(const char *buf, size_t len, qtaim_em_target *tgt)
{
    if (!buf || !tgt) return QTAIM_ERR_ARG;

    /* 1. Static E/B/(A/gauge_origin) via <External Electromagnetic Fields> or <External Field> */
    const char *s_fld = qtaim_find_xml_tag(buf, "<External Electromagnetic Fields>");
    const char *close_fld = "</External Electromagnetic Fields>";
    if (!s_fld) {
        s_fld = qtaim_find_xml_tag(buf, "<External Field>");
        close_fld = "</External Field>";
    }
    if (s_fld) {
        double f[12] = {0.0};
        int n_f = 0;
        int closed = 0;
        while (n_f < 12) {
            if (qtaim_expect(&s_fld, close_fld)) { closed = 1; break; }
            if (!qtaim_read_reals(&s_fld, 1, &f[n_f])) break;
            ++n_f;
        }
        if (!closed && n_f == 12 && qtaim_expect(&s_fld, close_fld)) closed = 1;
        if (!closed || (n_f != 6 && n_f != 9 && n_f != 12)) return QTAIM_ERR_PARSE;
        for (int k = 0; k < 3; ++k) {
            tgt->efield[k] = f[k];
            tgt->bfield[k] = f[3 + k];
        }
        if (n_f >= 9) {
            for (int k = 0; k < 3; ++k) tgt->vec_potential[k] = f[6 + k];
            *tgt->has_vec_potential = 1;
        }
        if (n_f == 12) {
            for (int k = 0; k < 3; ++k) tgt->gauge_origin[k] = f[9 + k];
            *tgt->has_gauge_origin = 1;
        }
        *tgt->has_ext_field_frame = 1;
    }

    if (strstr(buf, "<Field Gauge Origin>")) {
        double g[3] = {0.0};
        if (!qtaim_block_reals(buf, "<Field Gauge Origin>", "</Field Gauge Origin>", 3, g)) return QTAIM_ERR_PARSE;
        for (int k = 0; k < 3; ++k) tgt->gauge_origin[k] = g[k];
        *tgt->has_gauge_origin = 1;
    }
    if (strstr(buf, "<External Vector Potential>")) {
        double a[3] = {0.0};
        if (!qtaim_block_reals(buf, "<External Vector Potential>", "</External Vector Potential>", 3, a)) {
            return QTAIM_ERR_PARSE;
        }
        for (int k = 0; k < 3; ++k) tgt->vec_potential[k] = a[k];
        *tgt->has_vec_potential = 1;
        *tgt->has_ext_field_frame = 1;
    }
    if (strstr(buf, "<London GIAO Flag>")) {
        int32_t flag = 0;
        if (!qtaim_block_ints(buf, "<London GIAO Flag>", "</London GIAO Flag>", 1, &flag) ||
            (flag != 0 && flag != 1)) {
            return QTAIM_ERR_PARSE;
        }
        *tgt->london_giao = flag;
    }

    /* 2. Time units, time value, time step index, nuclear velocities */
    double time_scale = 1.0;
    const char *tu = qtaim_find_xml_tag(buf, "<Time Units>");
    if (tu) {
        const char *tu_close = strstr(tu, "</Time Units>");
        char tok[32];
        if (!tu_close || !qtaim_wfx_4c_read_token(&tu, tu_close, tok, sizeof(tok))) return QTAIM_ERR_PARSE;
        while (tu < tu_close && isspace((unsigned char)*tu)) ++tu;
        if (tu != tu_close) return QTAIM_ERR_PARSE;
        if (qtaim_wfx_strieq(tok, "AU")) time_scale = 1.0;
        else if (qtaim_wfx_strieq(tok, "FS")) time_scale = 1.0 / QTAIM_FS_PER_AU;
        else if (qtaim_wfx_strieq(tok, "AS")) time_scale = 1.0 / (1000.0 * QTAIM_FS_PER_AU);
        else return QTAIM_ERR_PARSE;
    }
    if (strstr(buf, "<Time Step Index>")) {
        int32_t idx = 0;
        if (!qtaim_block_ints(buf, "<Time Step Index>", "</Time Step Index>", 1, &idx)) return QTAIM_ERR_PARSE;
        *tgt->time_step_index = idx;
    }
    if (strstr(buf, "<Time>")) {
        double t = 0.0;
        if (!qtaim_block_reals(buf, "<Time>", "</Time>", 1, &t)) return QTAIM_ERR_PARSE;
        *tgt->time_au = t * time_scale;
    }
    if (strstr(buf, "<Nuclear Velocities>")) {
        if (tgt->n_atoms < 1) return QTAIM_ERR_PARSE;
        size_t n_vel = 3u * (size_t)tgt->n_atoms;
        if (n_vel > len) return QTAIM_ERR_PARSE;
        double *vel = (double *)calloc(n_vel, sizeof(double));
        if (!vel) return QTAIM_ERR_NOMEM;
        if (!qtaim_block_reals(buf, "<Nuclear Velocities>", "</Nuclear Velocities>", n_vel, vel)) {
            free(vel);
            return QTAIM_ERR_PARSE;
        }
        free(*tgt->nuclear_vel);
        *tgt->nuclear_vel = vel;
    }

    /* 3. Frequency-dependent EM pulse modes */
    const char *p_fdep = qtaim_find_xml_tag(buf, "<Frequency Dependent Electromagnetic Fields>");
    if (p_fdep) {
        const char *fdep_close = strstr(p_fdep, "</Frequency Dependent Electromagnetic Fields>");
        if (!fdep_close) return QTAIM_ERR_PARSE;
        int has_declared = 0;
        int32_t declared = 0;
        const char *p_lead = p_fdep;
        while (p_lead < fdep_close && isspace((unsigned char)*p_lead)) ++p_lead;
        if (p_lead < fdep_close && *p_lead != '<') {
            if (!qtaim_read_ints(&p_lead, 1, &declared) || declared < 0) return QTAIM_ERR_PARSE;
            has_declared = 1;
        }
        int32_t n_modes = 0;
        const char *scan = p_lead;
        while (scan < fdep_close) {
            const char *mo = strstr(scan, "<EM Mode>");
            if (!mo || mo >= fdep_close) break;
            const char *mc = strstr(mo + 9, "</EM Mode>");
            if (!mc || mc >= fdep_close) return QTAIM_ERR_PARSE;
            ++n_modes;
            scan = mc + 10;
        }
        if (has_declared && declared != n_modes) return QTAIM_ERR_PARSE;
        if (n_modes > 0) {
            qtaim_em_pulse_mode *modes = (qtaim_em_pulse_mode *)calloc((size_t)n_modes, sizeof(*modes));
            if (!modes) return QTAIM_ERR_NOMEM;
            const char *cur = p_lead;
            for (int32_t m = 0; m < n_modes; ++m) {
                const char *mo = strstr(cur, "<EM Mode>");
                const char *body = mo + 9;
                const char *mc = strstr(body, "</EM Mode>");
                char env_tok[32];
                int32_t env = QTAIM_EM_ENV_STATIC;
                double vals[23] = {0.0};
                if (!qtaim_wfx_4c_read_token(&body, mc, env_tok, sizeof(env_tok)) ||
                    !qtaim_wfx_parse_em_mode_tok(env_tok, &env) ||
                    !qtaim_read_reals(&body, 23, vals) || !qtaim_expect(&body, "</EM Mode>") ||
                    body != mc + 10 || vals[1] < 0.0 || (env >= 2 && !(vals[3] > 0.0))) {
                    free(modes);
                    return QTAIM_ERR_PARSE;
                }
                modes[m].envelope = env;
                modes[m].omega_au = vals[0];
                modes[m].damping_au = vals[1];
                modes[m].t0_au = vals[2];
                modes[m].duration_au = vals[3];
                modes[m].phase_rad = vals[4];
                for (int k = 0; k < 3; ++k) {
                    modes[m].e_re[k] = vals[5 + k];
                    modes[m].e_im[k] = vals[8 + k];
                    modes[m].b_re[k] = vals[11 + k];
                    modes[m].b_im[k] = vals[14 + k];
                    modes[m].a_re[k] = vals[17 + k];
                    modes[m].a_im[k] = vals[20 + k];
                }
                cur = mc + 10;
            }
            free(*tgt->pulse_modes);
            *tgt->pulse_modes = modes;
            *tgt->n_pulse_modes = n_modes;
            *tgt->has_ext_field_frame = 1;
        }
    }

    /* 4. Frequency response 1-RDMs & 2-RDMs */
    int32_t rc = qtaim_wfx_parse_freq_blocks(
        buf, len, "Frequency Response 1-RDMs", "FRDM1 Block", 0, tgt->n_freq1, tgt->freq1_blocks);
    if (rc != QTAIM_OK) return rc;
    return qtaim_wfx_parse_freq_blocks(
        buf, len, "Frequency Response 2-RDMs", "FRDM2 Block", 1, tgt->n_freq2, tgt->freq2_blocks);
}

static int32_t qtaim_wfx_em_fill_spec(
    const double efield[3], const double bfield[3], const double gauge_origin[3], int32_t has_gauge_origin,
    const double vec_potential[3], int32_t has_vec_potential, int32_t london_giao,
    double time_au, int32_t time_step_index, int32_t n_pulse_modes, qtaim_em_field_spec *spec_out)
{
    if (!spec_out) return QTAIM_ERR_ARG;
    for (int k = 0; k < 3; ++k) {
        spec_out->efield[k] = efield[k];
        spec_out->bfield[k] = bfield[k];
        spec_out->gauge_origin[k] = gauge_origin[k];
        spec_out->vec_potential[k] = vec_potential[k];
    }
    spec_out->has_gauge_origin = has_gauge_origin;
    spec_out->has_vec_potential = has_vec_potential;
    spec_out->london_giao = london_giao;
    spec_out->time_au = time_au;
    spec_out->time_step_index = time_step_index;
    spec_out->n_pulse_modes = n_pulse_modes;
    return QTAIM_OK;
}

static int32_t qtaim_wfx_em_copy_modes(
    int32_t n_modes, const qtaim_em_pulse_mode *src,
    int32_t *n_modes_out, int32_t capacity, qtaim_em_pulse_mode *modes_out)
{
    if (n_modes_out) *n_modes_out = n_modes;
    if (!modes_out) return QTAIM_OK;
    if (capacity < n_modes) return QTAIM_ERR_RANGE;
    if (n_modes > 0) {
        if (!src) return QTAIM_ERR_ARG;
        memcpy(modes_out, src, (size_t)n_modes * sizeof(*modes_out));
    }
    return QTAIM_OK;
}

static int32_t qtaim_wfx_freq_rdm_fetch(
    const void *blocks_vp, int32_t count, int is_2rdm, int32_t index,
    qtaim_freq_response_meta *meta_out, int32_t capacity, double *re_out, double *im_out)
{
    if (index < 0 || index >= count) return QTAIM_ERR_RANGE;
    if (!blocks_vp) return QTAIM_ERR_PARSE;
    const qtaim_freq_rdm_block *blk = &((const qtaim_freq_rdm_block *)blocks_vp)[index];
    size_t d = (size_t)blk->dim;
    size_t n_elems = is_2rdm ? (d * d * d * d) : (d * d);
    if (meta_out) {
        meta_out->block_index = blk->block_index;
        snprintf(meta_out->label, sizeof(meta_out->label), "%s", blk->label);
        meta_out->omega_au = blk->omega_au;
        meta_out->damping_au = blk->damping_au;
        meta_out->is_4c = blk->is_4c;
        meta_out->dim = blk->dim;
    }
    if (re_out || im_out) {
        if (capacity < 0 || (size_t)capacity < n_elems) return QTAIM_ERR_RANGE;
        if (re_out && blk->re) memcpy(re_out, blk->re, n_elems * sizeof(double));
        if (im_out && blk->im) memcpy(im_out, blk->im, n_elems * sizeof(double));
    }
    return QTAIM_OK;
}

int32_t qtaim_wfn_get_em_field(const qtaim_wfn *wfn, qtaim_em_field_spec *spec_out)
{
    if (!wfn || !spec_out) return QTAIM_ERR_ARG;
    return qtaim_wfx_em_fill_spec(
        wfn->ext_efield, wfn->ext_bfield, wfn->em_gauge_origin, wfn->em_has_gauge_origin,
        wfn->em_vec_potential, wfn->em_has_vec_potential, wfn->em_london_giao,
        wfn->em_time_au, wfn->em_time_step_index, wfn->em_n_pulse_modes, spec_out);
}

int32_t qtaim_wfn_set_em_field(qtaim_wfn *wfn, const qtaim_em_field_spec *spec)
{
    if (!wfn || !spec || !qtaim_all_finite(spec->efield, 3) || !qtaim_all_finite(spec->bfield, 3) ||
        !qtaim_all_finite(spec->gauge_origin, 3) || !qtaim_all_finite(spec->vec_potential, 3) ||
        !isfinite(spec->time_au)) {
        return QTAIM_ERR_ARG;
    }
    for (int k = 0; k < 3; ++k) {
        wfn->ext_efield[k] = spec->efield[k];
        wfn->ext_bfield[k] = spec->bfield[k];
        wfn->em_gauge_origin[k] = spec->gauge_origin[k];
        wfn->em_vec_potential[k] = spec->vec_potential[k];
    }
    wfn->em_has_gauge_origin = spec->has_gauge_origin ? 1 : 0;
    wfn->em_has_vec_potential = spec->has_vec_potential ? 1 : 0;
    wfn->em_london_giao = spec->london_giao ? 1 : 0;
    wfn->em_time_au = spec->time_au;
    wfn->em_time_step_index = spec->time_step_index;
    wfn->has_ext_field_frame = 1;
    return QTAIM_OK;
}

int32_t qtaim_wfn_get_em_pulse_modes(
    const qtaim_wfn *wfn, int32_t *n_modes_out, int32_t capacity, qtaim_em_pulse_mode *modes_out)
{
    if (!wfn) return QTAIM_ERR_ARG;
    return qtaim_wfx_em_copy_modes(wfn->em_n_pulse_modes, wfn->em_pulse_modes, n_modes_out, capacity, modes_out);
}

int32_t qtaim_wfn_set_em_pulse_modes(
    qtaim_wfn *wfn, int32_t n_modes, const qtaim_em_pulse_mode *modes)
{
    if (!wfn || n_modes < 0 || (n_modes > 0 && !modes)) return QTAIM_ERR_ARG;
    for (int32_t m = 0; m < n_modes; ++m) {
        const qtaim_em_pulse_mode *pm = &modes[m];
        if (pm->envelope < QTAIM_EM_ENV_STATIC || pm->envelope > QTAIM_EM_ENV_TRAPEZOIDAL ||
            !isfinite(pm->omega_au) || !isfinite(pm->damping_au) || pm->damping_au < 0.0 ||
            !isfinite(pm->t0_au) || !isfinite(pm->duration_au) || !isfinite(pm->phase_rad) ||
            (pm->envelope >= QTAIM_EM_ENV_GAUSSIAN && !(pm->duration_au > 0.0)) ||
            !qtaim_all_finite(pm->e_re, 3) || !qtaim_all_finite(pm->e_im, 3) ||
            !qtaim_all_finite(pm->b_re, 3) || !qtaim_all_finite(pm->b_im, 3) ||
            !qtaim_all_finite(pm->a_re, 3) || !qtaim_all_finite(pm->a_im, 3)) {
            return QTAIM_ERR_ARG;
        }
    }
    qtaim_em_pulse_mode *copy = NULL;
    if (n_modes > 0) {
        copy = (qtaim_em_pulse_mode *)malloc((size_t)n_modes * sizeof(*copy));
        if (!copy) return QTAIM_ERR_NOMEM;
        memcpy(copy, modes, (size_t)n_modes * sizeof(*copy));
    }
    free(wfn->em_pulse_modes);
    wfn->em_pulse_modes = copy;
    wfn->em_n_pulse_modes = n_modes;
    if (n_modes > 0) wfn->has_ext_field_frame = 1;
    return QTAIM_OK;
}

int32_t qtaim_wfx_4c_density_get_em_field(
    const qtaim_wfx_4c_density *density, qtaim_em_field_spec *spec_out)
{
    if (!density || !spec_out) return QTAIM_ERR_ARG;
    return qtaim_wfx_em_fill_spec(
        density->em_efield, density->em_bfield, density->em_gauge_origin, density->em_has_gauge_origin,
        density->em_vec_potential, density->em_has_vec_potential, density->em_london_giao,
        density->em_time_au, density->em_time_step_index, density->em_n_pulse_modes, spec_out);
}

int32_t qtaim_wfx_4c_density_get_em_pulse_modes(
    const qtaim_wfx_4c_density *density, int32_t *n_modes_out, int32_t capacity, qtaim_em_pulse_mode *modes_out)
{
    if (!density) return QTAIM_ERR_ARG;
    return qtaim_wfx_em_copy_modes(
        density->em_n_pulse_modes, density->em_pulse_modes, n_modes_out, capacity, modes_out);
}

int32_t qtaim_em_field_eval_point(
    const qtaim_em_field_spec *spec,
    int32_t n_modes,
    const qtaim_em_pulse_mode *modes,
    double time_au,
    const double xyz_bohr[3],
    double e_out3[3],
    double b_out3[3],
    double a_out3[3])
{
    if (n_modes < 0 || (n_modes > 0 && !modes) || !isfinite(time_au) ||
        (xyz_bohr && !qtaim_all_finite(xyz_bohr, 3))) {
        return QTAIM_ERR_ARG;
    }
    double e[3] = {0.0, 0.0, 0.0};
    double b[3] = {0.0, 0.0, 0.0};
    double a[3] = {0.0, 0.0, 0.0};
    if (spec) {
        if (!qtaim_all_finite(spec->efield, 3) || !qtaim_all_finite(spec->bfield, 3) ||
            !qtaim_all_finite(spec->gauge_origin, 3) || !qtaim_all_finite(spec->vec_potential, 3)) {
            return QTAIM_ERR_ARG;
        }
        for (int k = 0; k < 3; ++k) {
            e[k] = spec->efield[k];
            b[k] = spec->bfield[k];
            if (spec->has_vec_potential) a[k] = spec->vec_potential[k];
        }
    }
    for (int32_t m = 0; m < n_modes; ++m) {
        const qtaim_em_pulse_mode *pm = &modes[m];
        if (pm->envelope < QTAIM_EM_ENV_STATIC || pm->envelope > QTAIM_EM_ENV_TRAPEZOIDAL ||
            !isfinite(pm->omega_au) || !isfinite(pm->damping_au) || pm->damping_au < 0.0 ||
            !isfinite(pm->t0_au) || !isfinite(pm->duration_au) || !isfinite(pm->phase_rad) ||
            (pm->envelope >= QTAIM_EM_ENV_GAUSSIAN && !(pm->duration_au > 0.0)) ||
            !qtaim_all_finite(pm->e_re, 3) || !qtaim_all_finite(pm->e_im, 3) ||
            !qtaim_all_finite(pm->b_re, 3) || !qtaim_all_finite(pm->b_im, 3) ||
            !qtaim_all_finite(pm->a_re, 3) || !qtaim_all_finite(pm->a_im, 3)) {
            return QTAIM_ERR_ARG;
        }
        double tau = time_au - pm->t0_au;
        double env = 1.0;
        if (pm->envelope == QTAIM_EM_ENV_GAUSSIAN) {
            double z = tau / pm->duration_au;
            env = exp(-0.5 * z * z);
        } else if (pm->envelope == QTAIM_EM_ENV_SIN2) {
            if (tau >= 0.0 && tau <= pm->duration_au) {
                double s = sin(QTAIM_WFX_PI * tau / pm->duration_au);
                env = s * s;
            } else {
                env = 0.0;
            }
        } else if (pm->envelope == QTAIM_EM_ENV_TRAPEZOIDAL) {
            double u = tau / pm->duration_au;
            if (u < 0.0 || u > 1.0) env = 0.0;
            else if (u < 0.25) env = u / 0.25;
            else if (u <= 0.75) env = 1.0;
            else env = (1.0 - u) / 0.25;
        }
        if (pm->damping_au > 0.0) env *= exp(-pm->damping_au * fabs(tau));
        double theta = pm->omega_au * tau + pm->phase_rad;
        double c = cos(theta), s = sin(theta);
        for (int k = 0; k < 3; ++k) {
            e[k] += env * (pm->e_re[k] * c + pm->e_im[k] * s);
            b[k] += env * (pm->b_re[k] * c + pm->b_im[k] * s);
            a[k] += env * (pm->a_re[k] * c + pm->a_im[k] * s);
        }
    }
    if (xyz_bohr) {
        double rx = xyz_bohr[0] - (spec && spec->has_gauge_origin ? spec->gauge_origin[0] : 0.0);
        double ry = xyz_bohr[1] - (spec && spec->has_gauge_origin ? spec->gauge_origin[1] : 0.0);
        double rz = xyz_bohr[2] - (spec && spec->has_gauge_origin ? spec->gauge_origin[2] : 0.0);
        a[0] += 0.5 * (b[1] * rz - b[2] * ry);
        a[1] += 0.5 * (b[2] * rx - b[0] * rz);
        a[2] += 0.5 * (b[0] * ry - b[1] * rx);
    }
    if (e_out3) { e_out3[0] = e[0]; e_out3[1] = e[1]; e_out3[2] = e[2]; }
    if (b_out3) { b_out3[0] = b[0]; b_out3[1] = b[1]; b_out3[2] = b[2]; }
    if (a_out3) { a_out3[0] = a[0]; a_out3[1] = a[1]; a_out3[2] = a[2]; }
    return QTAIM_OK;
}

int32_t qtaim_wfn_freq_response_1rdm_count(const qtaim_wfn *wfn)
{
    return wfn ? wfn->n_freq1 : -1;
}

int32_t qtaim_wfn_get_freq_response_1rdm(
    const qtaim_wfn *wfn, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out)
{
    if (!wfn) return QTAIM_ERR_ARG;
    return qtaim_wfx_freq_rdm_fetch(wfn->freq1_blocks, wfn->n_freq1, 0, index, meta_out, capacity, re_out, im_out);
}

int32_t qtaim_wfn_freq_response_2rdm_count(const qtaim_wfn *wfn)
{
    return wfn ? wfn->n_freq2 : -1;
}

int32_t qtaim_wfn_get_freq_response_2rdm(
    const qtaim_wfn *wfn, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out)
{
    if (!wfn) return QTAIM_ERR_ARG;
    return qtaim_wfx_freq_rdm_fetch(wfn->freq2_blocks, wfn->n_freq2, 1, index, meta_out, capacity, re_out, im_out);
}

int32_t qtaim_wfx_4c_density_freq_response_1rdm_count(const qtaim_wfx_4c_density *density)
{
    return density ? density->n_freq1 : -1;
}

int32_t qtaim_wfx_4c_density_get_freq_response_1rdm(
    const qtaim_wfx_4c_density *density, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out)
{
    if (!density) return QTAIM_ERR_ARG;
    return qtaim_wfx_freq_rdm_fetch(
        density->freq1_blocks, density->n_freq1, 0, index, meta_out, capacity, re_out, im_out);
}

int32_t qtaim_wfx_4c_density_freq_response_2rdm_count(const qtaim_wfx_4c_density *density)
{
    return density ? density->n_freq2 : -1;
}

int32_t qtaim_wfx_4c_density_get_freq_response_2rdm(
    const qtaim_wfx_4c_density *density, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out)
{
    if (!density) return QTAIM_ERR_ARG;
    return qtaim_wfx_freq_rdm_fetch(
        density->freq2_blocks, density->n_freq2, 1, index, meta_out, capacity, re_out, im_out);
}

int32_t qtaim_wfn_get_frame_meta(
    const qtaim_wfn *wfn, qtaim_wfx_frame_meta *meta_out, double *vel_out3n)
{
    if (!wfn || !meta_out) return QTAIM_ERR_ARG;
    meta_out->frame_index = wfn->em_frame_index;
    meta_out->time_step_index = wfn->em_time_step_index;
    meta_out->time_au = wfn->em_time_au;
    meta_out->has_nuclear_velocities = wfn->nuclear_vel != NULL;
    meta_out->has_external_field = wfn->has_ext_field_frame;
    if (vel_out3n && wfn->n_atoms > 0) {
        size_t n_vel = 3u * (size_t)wfn->n_atoms;
        if (wfn->nuclear_vel) memcpy(vel_out3n, wfn->nuclear_vel, n_vel * sizeof(double));
        else memset(vel_out3n, 0, n_vel * sizeof(double));
    }
    return QTAIM_OK;
}

int32_t qtaim_wfn_set_nuclear_velocities(qtaim_wfn *wfn, const double *vel_3n)
{
    if (!wfn || wfn->n_atoms < 1) return QTAIM_ERR_ARG;
    if (!vel_3n) {
        free(wfn->nuclear_vel);
        wfn->nuclear_vel = NULL;
        return QTAIM_OK;
    }
    size_t n_vel = 3u * (size_t)wfn->n_atoms;
    if (!qtaim_all_finite(vel_3n, n_vel)) return QTAIM_ERR_ARG;
    double *copy = (double *)malloc(n_vel * sizeof(double));
    if (!copy) return QTAIM_ERR_NOMEM;
    memcpy(copy, vel_3n, n_vel * sizeof(double));
    free(wfn->nuclear_vel);
    wfn->nuclear_vel = copy;
    return QTAIM_OK;
}

int32_t qtaim_wfx_frame_count(const char *wfx_path, int32_t *status_out)
{
    if (status_out) *status_out = QTAIM_OK;
    size_t len = 0;
    char *buf = qtaim_wfx_read_entire_file(wfx_path, &len, status_out);
    if (!buf) return -1;
    (void)len;
    if (!strstr(buf, "<Number of Nuclei>") || !qtaim_wfx_is_complete(buf)) {
        free(buf);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return -1;
    }
    int32_t count = 1;
    if (qtaim_wfx_has_frames(buf)) {
        int32_t rc = qtaim_wfx_collect_frames(buf, NULL, NULL, NULL, NULL, &count);
        if (rc != QTAIM_OK) {
            free(buf);
            if (status_out) *status_out = rc;
            return -1;
        }
    }
    free(buf);
    return count;
}

qtaim_wfn *qtaim_wfx_load_frame(
    const char *wfx_path, int32_t frame_index, qtaim_wfx_frame_meta *meta_out, int32_t *status_out)
{
    if (status_out) *status_out = QTAIM_OK;
    if (frame_index < 0) {
        if (status_out) *status_out = QTAIM_ERR_RANGE;
        return NULL;
    }
    size_t len = 0;
    char *buf = qtaim_wfx_read_entire_file(wfx_path, &len, status_out);
    if (!buf) return NULL;
    qtaim_wfn *wfn = qtaim_wfn_load_buffer_selected(
        buf, len, NULL, NULL, NULL, 0, 0, frame_index, meta_out, status_out);
    free(buf);
    return wfn;
}

int32_t qtaim_wfx_4c_frame_count(const char *wfx_path, int32_t *status_out)
{
    if (status_out) *status_out = QTAIM_OK;
    size_t len = 0;
    char *buf = qtaim_wfx_read_entire_file(wfx_path, &len, status_out);
    if (!buf) return -1;
    (void)len;
    if (!qtaim_wfx_is_four_component(buf)) {
        free(buf);
        if (status_out) *status_out = QTAIM_ERR_UNSUPPORTED;
        return -1;
    }
    if (!qtaim_wfx_is_complete(buf)) {
        free(buf);
        if (status_out) *status_out = QTAIM_ERR_PARSE;
        return -1;
    }
    int32_t count = 1;
    if (qtaim_wfx_has_frames(buf)) {
        int32_t rc = qtaim_wfx_collect_frames(buf, NULL, NULL, NULL, NULL, &count);
        if (rc != QTAIM_OK) {
            free(buf);
            if (status_out) *status_out = rc;
            return -1;
        }
    }
    free(buf);
    return count;
}

qtaim_wfx_4c_density *qtaim_wfx_4c_load_frame(
    const char *wfx_path, int32_t frame_index, int32_t wfx_state, const char *density_kind,
    qtaim_wfx_frame_meta *meta_out, int32_t *status_out)
{
    if (status_out) *status_out = QTAIM_OK;
    if (!wfx_path || wfx_state < 1 || !density_kind || !*density_kind || strlen(density_kind) >= 64) {
        if (status_out) *status_out = QTAIM_ERR_ARG;
        return NULL;
    }
    if (frame_index < 0) {
        if (status_out) *status_out = QTAIM_ERR_RANGE;
        return NULL;
    }
    for (const char *p = density_kind; *p; ++p) {
        if (isspace((unsigned char)*p) || *p == '<' || *p == '>') {
            if (status_out) *status_out = QTAIM_ERR_ARG;
            return NULL;
        }
    }
    size_t len = 0;
    char *buf = qtaim_wfx_read_entire_file(wfx_path, &len, status_out);
    if (!buf) return NULL;
    qtaim_wfx_4c_density *density = qtaim_wfx_4c_load_buffer_frame(
        buf, len, frame_index, wfx_state, density_kind, meta_out, status_out);
    free(buf);
    return density;
}

static void qtaim_wfx_write_frame_block(
    FILE *fp, const qtaim_wfn *fw, const qtaim_wfx_frame_meta *meta, int32_t default_step,
    int32_t n_raw, const double *mo_p, const double *mo_p_im)
{
    int32_t step = meta ? meta->time_step_index
                        : (fw->em_time_step_index ? fw->em_time_step_index : default_step);
    double time_au = meta ? meta->time_au : fw->em_time_au;
    fprintf(fp, "<Frame>\n<Time Step Index>\n %d\n</Time Step Index>\n<Time Units>\n AU\n</Time Units>\n<Time>\n %.17e\n</Time>\n",
            step, time_au);
    fprintf(fp, "<Nuclear Cartesian Coordinates>\n");
    for (int32_t a = 0; a < fw->n_atoms; ++a) {
        fprintf(fp, " %.15e %.15e %.15e\n",
                fw->atom_xyz[3 * a + 0], fw->atom_xyz[3 * a + 1], fw->atom_xyz[3 * a + 2]);
    }
    fprintf(fp, "</Nuclear Cartesian Coordinates>\n");
    if (fw->nuclear_vel) {
        fprintf(fp, "<Nuclear Velocities>\n");
        for (int32_t a = 0; a < fw->n_atoms; ++a) {
            fprintf(fp, " %.15e %.15e %.15e\n",
                    fw->nuclear_vel[3 * a + 0], fw->nuclear_vel[3 * a + 1], fw->nuclear_vel[3 * a + 2]);
        }
        fprintf(fp, "</Nuclear Velocities>\n");
    }
    int write_field = fw->has_ext_field_frame || (meta && meta->has_external_field);
    for (int k = 0; k < 3; ++k) {
        if (fw->ext_efield[k] != 0.0 || fw->ext_bfield[k] != 0.0) write_field = 1;
    }
    if (write_field) {
        fprintf(fp, "<External Field>\n %.15e %.15e %.15e\n %.15e %.15e %.15e\n</External Field>\n",
                fw->ext_efield[0], fw->ext_efield[1], fw->ext_efield[2],
                fw->ext_bfield[0], fw->ext_bfield[1], fw->ext_bfield[2]);
    }
    if (fw->em_has_gauge_origin) {
        fprintf(fp, "<Field Gauge Origin>\n %.15e %.15e %.15e\n</Field Gauge Origin>\n",
                fw->em_gauge_origin[0], fw->em_gauge_origin[1], fw->em_gauge_origin[2]);
    }
    if (fw->em_has_vec_potential) {
        fprintf(fp, "<External Vector Potential>\n %.15e %.15e %.15e\n</External Vector Potential>\n",
                fw->em_vec_potential[0], fw->em_vec_potential[1], fw->em_vec_potential[2]);
    }
    if (fw->em_london_giao) {
        fprintf(fp, "<London GIAO Flag>\n 1\n</London GIAO Flag>\n");
    }
    fprintf(fp, "<Molecular Orbital Occupation Numbers>\n");
    for (int32_t im = 0; im < fw->n_no; ++im) fprintf(fp, " %.15e\n", fw->no_occ[im]);
    fprintf(fp, "</Molecular Orbital Occupation Numbers>\n<Molecular Orbital Primitive Coefficients>\n");
    for (int32_t im = 0; im < fw->n_no; ++im) {
        fprintf(fp, "<MO Number>\n %d\n</MO Number>\n", im + 1);
        for (int32_t ip = 0; ip < n_raw; ++ip) {
            fprintf(fp, " %.15e%s", mo_p[(size_t)im * n_raw + ip], (ip % 5 == 4 || ip == n_raw - 1) ? "\n" : "");
        }
    }
    fprintf(fp, "</Molecular Orbital Primitive Coefficients>\n");
    if (mo_p_im) {
        fprintf(fp, "<Molecular Orbital Primitive Coefficients Imag>\n");
        for (int32_t im = 0; im < fw->n_no; ++im) {
            fprintf(fp, "<MO Number>\n %d\n</MO Number>\n", im + 1);
            for (int32_t ip = 0; ip < n_raw; ++ip) {
                fprintf(fp, " %.15e%s", mo_p_im[(size_t)im * n_raw + ip], (ip % 5 == 4 || ip == n_raw - 1) ? "\n" : "");
            }
        }
        fprintf(fp, "</Molecular Orbital Primitive Coefficients Imag>\n");
    }
    fprintf(fp, "</Frame>\n");
}

int32_t qtaim_wfx_append_frame(
    const char *wfx_path, const qtaim_wfn *frame_wfn, const qtaim_wfx_frame_meta *meta)
{
    if (!wfx_path || !frame_wfn) return QTAIM_ERR_ARG;

    int32_t *ctr = NULL, *typ = NULL, *lxyz = NULL;
    double *exps = NULL, *mo_p = NULL, *mo_p_im = NULL;
    int32_t n_raw = qtaim_unfold_raw_primitives_ex(frame_wfn, &ctr, &typ, &lxyz, &exps, &mo_p, &mo_p_im);
    free(ctr); free(typ); free(lxyz); free(exps);
    if (n_raw <= 0) {
        free(mo_p); free(mo_p_im);
        return QTAIM_ERR_NOMEM;
    }

    FILE *probe = fopen(wfx_path, "rb");
    if (!probe) {
        int32_t rc = qtaim_wfn_write_wfx3(frame_wfn, wfx_path);
        if (rc != QTAIM_OK) { free(mo_p); free(mo_p_im); return rc; }
        size_t len = 0;
        char *buf = qtaim_wfx_read_entire_file(wfx_path, &len, &rc);
        if (!buf) { free(mo_p); free(mo_p_im); return rc; }
        const char *eof_tag = strstr(buf, "<End of WFX File>");
        size_t head_len = eof_tag ? (size_t)(eof_tag - buf) : len;
        FILE *fp = fopen(wfx_path, "wb");
        if (!fp) { free(buf); free(mo_p); free(mo_p_im); return QTAIM_ERR_IO; }
        fwrite(buf, 1, head_len, fp);
        fprintf(fp, "<Time-Dependent Wavefunction Frames>\n<Number of Frames>\n 1\n</Number of Frames>\n");
        qtaim_wfx_write_frame_block(fp, frame_wfn, meta, 0, n_raw, mo_p, mo_p_im);
        fprintf(fp, "</Time-Dependent Wavefunction Frames>\n<End of WFX File>\n");
        fclose(fp);
        free(buf); free(mo_p); free(mo_p_im);
        return QTAIM_OK;
    }
    fclose(probe);

    size_t len = 0;
    int32_t st = QTAIM_OK;
    char *buf = qtaim_wfx_read_entire_file(wfx_path, &len, &st);
    if (!buf) { free(mo_p); free(mo_p_im); return st; }
    if (!strstr(buf, "<Number of Nuclei>") || !qtaim_wfx_is_complete(buf)) {
        free(buf); free(mo_p); free(mo_p_im);
        return QTAIM_ERR_PARSE;
    }
    const char *p_nat = qtaim_find_xml_tag(buf, "<Number of Nuclei>");
    const char *p_npr = qtaim_find_xml_tag(buf, "<Number of Primitives>");
    if (!p_nat || !p_npr ||
        (int32_t)strtol(p_nat, NULL, 10) != frame_wfn->n_atoms ||
        (int32_t)strtol(p_npr, NULL, 10) != n_raw) {
        free(buf); free(mo_p); free(mo_p_im);
        return QTAIM_ERR_ARG;
    }

    if (!qtaim_wfx_has_frames(buf)) {
        qtaim_wfn *base = qtaim_wfn_load_buffer_selected(buf, len, NULL, NULL, NULL, 0, 0, 0, NULL, &st);
        if (!base) { free(buf); free(mo_p); free(mo_p_im); return st; }
        int32_t *bctr = NULL, *btyp = NULL, *blxyz = NULL;
        double *bexps = NULL, *bmo_p = NULL, *bmo_p_im = NULL;
        int32_t bn_raw = qtaim_unfold_raw_primitives_ex(base, &bctr, &btyp, &blxyz, &bexps, &bmo_p, &bmo_p_im);
        free(bctr); free(btyp); free(blxyz); free(bexps);
        if (bn_raw <= 0) {
            qtaim_wfn_destroy(base);
            free(buf); free(mo_p); free(mo_p_im); free(bmo_p); free(bmo_p_im);
            return QTAIM_ERR_NOMEM;
        }
        const char *eof_tag = strstr(buf, "<End of WFX File>");
        size_t head_len = eof_tag ? (size_t)(eof_tag - buf) : len;
        FILE *fp = fopen(wfx_path, "wb");
        if (!fp) {
            qtaim_wfn_destroy(base);
            free(buf); free(mo_p); free(mo_p_im); free(bmo_p); free(bmo_p_im);
            return QTAIM_ERR_IO;
        }
        fwrite(buf, 1, head_len, fp);
        fprintf(fp, "<Time-Dependent Wavefunction Frames>\n<Number of Frames>\n 2\n</Number of Frames>\n");
        qtaim_wfx_write_frame_block(fp, base, NULL, 0, bn_raw, bmo_p, bmo_p_im);
        qtaim_wfx_write_frame_block(fp, frame_wfn, meta, 1, n_raw, mo_p, mo_p_im);
        fprintf(fp, "</Time-Dependent Wavefunction Frames>\n<End of WFX File>\n");
        fclose(fp);
        qtaim_wfn_destroy(base);
        free(bmo_p); free(bmo_p_im); free(buf); free(mo_p); free(mo_p_im);
        return QTAIM_OK;
    }

    int32_t old_count = 0;
    const char *sec_open = NULL, *sec_close_end = NULL;
    st = qtaim_wfx_collect_frames(buf, NULL, NULL, &sec_open, &sec_close_end, &old_count);
    if (st != QTAIM_OK) { free(buf); free(mo_p); free(mo_p_im); return st; }

    const char *close_wrap = strstr(buf, "</Time-Dependent Wavefunction Frames>");
    if (!close_wrap) { free(buf); free(mo_p); free(mo_p_im); return QTAIM_ERR_UNSUPPORTED; }

    qtaim_strbuf sb = {0};
    if (!qtaim_sb_append_n(&sb, buf, (size_t)(close_wrap - buf))) {
        free(sb.data); free(buf); free(mo_p); free(mo_p_im);
        return QTAIM_ERR_NOMEM;
    }
    char nf_elem[96];
    int nf_len = snprintf(nf_elem, sizeof(nf_elem), "<Number of Frames>\n %d\n</Number of Frames>", old_count + 1);
    if (strstr(sb.data, "<Number of Frames>")) {
        if (!qtaim_sb_upsert_tag(&sb, "Number of Frames", nf_elem, (size_t)nf_len)) {
            free(sb.data); free(buf); free(mo_p); free(mo_p_im);
            return QTAIM_ERR_NOMEM;
        }
    }

    FILE *fp = fopen(wfx_path, "wb");
    if (!fp) {
        free(sb.data); free(buf); free(mo_p); free(mo_p_im);
        return QTAIM_ERR_IO;
    }
    fwrite(sb.data, 1, sb.len, fp);
    qtaim_wfx_write_frame_block(fp, frame_wfn, meta, old_count, n_raw, mo_p, mo_p_im);
    fwrite(close_wrap, 1, len - (size_t)(close_wrap - buf), fp);
    fclose(fp);
    free(sb.data); free(buf); free(mo_p); free(mo_p_im);
    return QTAIM_OK;
}
