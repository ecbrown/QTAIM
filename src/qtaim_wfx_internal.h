/*
 * qtaim_wfx_internal.h — Shared WFN / WFX / 4C-Spinor / EM-Frame Parsing Declarations
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_WFX_INTERNAL_H
#define QTAIM_WFX_INTERNAL_H

#include "qtaim_internal.h"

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

typedef struct qtaim_wfx_4c_prim_sort {
    double center[3];
    double alpha;
    uint8_t small;
    int32_t orig_idx;
} qtaim_wfx_4c_prim_sort;

QTAIM_INTERNAL double qtaim_strtod_fortran(const char *s, char **endptr);
QTAIM_INTERNAL const char *qtaim_find_xml_tag(const char *buf, const char *tag);
QTAIM_INTERNAL int qtaim_read_reals(const char **pp, size_t n, double *out);
QTAIM_INTERNAL int qtaim_read_ints(const char **pp, size_t n, int32_t *out);
QTAIM_INTERNAL int qtaim_expect(const char **pp, const char *text);
QTAIM_INTERNAL int qtaim_block_reals(const char *buf, const char *open, const char *close, size_t n, double *out);
QTAIM_INTERNAL int qtaim_block_ints(const char *buf, const char *open, const char *close, size_t n, int32_t *out);
QTAIM_INTERNAL int qtaim_wfx_is_complete(const char *buf);
QTAIM_INTERNAL qtaim_wfn *qtaim_finalize_raw_prim_wfn(
    int32_t n_atoms, double *Z, double *xyz, int32_t n_prims,
    const int32_t *p_ctr, const int32_t *p_typ, const int32_t *p_lxyz_explicit, const double *p_exp,
    int32_t n_mo, double *occ, double *mo_C, double *mo_C_im, const double *rdm1_mo_override,
    int32_t check_unit_mos, uint8_t *mo_spin,
    double *ortho_err_out, int32_t *perm_repaired_out, int32_t *status_out);
QTAIM_INTERNAL double qtaim_wfx_hamiltonian_c_light(const char *buf);
QTAIM_INTERNAL int qtaim_wfx_is_four_component(const char *buf);
QTAIM_INTERNAL qtaim_em_target qtaim_wfx_bind_4c_em(qtaim_wfx_4c_density *density);
QTAIM_INTERNAL qtaim_wfn *qtaim_wfn_load_buffer_selected(
    const char *raw_buf, size_t raw_len, int32_t *format_out, double *ortho_err_out,
    int32_t *perm_repaired_out, int32_t want_state, int32_t want_kind, int32_t frame_index,
    qtaim_wfx_frame_meta *meta_out, int32_t *status_out);

QTAIM_INTERNAL int qtaim_wfx_4c_mul_size(size_t a, size_t b, size_t *out);
QTAIM_INTERNAL int qtaim_wfx_4c_read_span_reals(
    const char *begin, const char *end, const char *tag, size_t n, double *out);
QTAIM_INTERNAL int qtaim_wfx_4c_read_token(const char **pp, const char *end, char *out, size_t cap);
QTAIM_INTERNAL qtaim_wfx_4c_density *qtaim_wfx_4c_load_buffer_frame(
    const char *raw_buf, size_t raw_len, int32_t frame_index,
    int32_t wfx_state, const char *density_kind, qtaim_wfx_frame_meta *meta_out, int32_t *status_out);

QTAIM_INTERNAL int32_t qtaim_unfold_raw_primitives_ex(
    const qtaim_wfn *wfn, int32_t **ctr_out, int32_t **typ_out, int32_t **lxyz_out,
    double **exp_out, double **mo_prim_out, double **mo_prim_im_out);

QTAIM_INTERNAL char *qtaim_wfx_read_entire_file(const char *path, size_t *len_out, int32_t *status_out);
QTAIM_INTERNAL int qtaim_wfx_has_frames(const char *buf);
QTAIM_INTERNAL int32_t qtaim_wfx_materialize_frame(
    const char *buf, size_t len, int32_t frame_index,
    char **mat_buf_out, size_t *mat_len_out, qtaim_wfx_frame_meta *meta_out, int32_t *status_out);
QTAIM_INTERNAL int32_t qtaim_wfx_parse_em_extensions(const char *buf, size_t len, qtaim_em_target *tgt);

#endif /* QTAIM_WFX_INTERNAL_H */
