/*
 * qtaim_aimh5_internal.h — Shared Private Helpers for aimh5 v1.0 HDF5 Codec
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_AIMH5_INTERNAL_H
#define QTAIM_AIMH5_INTERNAL_H

#include "qtaim_internal.h"

#include <errno.h>
#include <stdarg.h>
#include <time.h>

/* Split "path/to/file.aimh5#mol_id" -> file_path_out + nullable mol_id_out (caller frees both).
 * Only splits on '#' when mol_id is a valid non-empty identifier without '/' or '\\' and the prefix
 * ends with .aimh5 / .h5 (case-insensitive) or names an existing HDF5 file on disk. */
QTAIM_INTERNAL int32_t aimh5_split_path_target(
    const char *spec, char **file_path_out, char **mol_id_out);

#ifdef QTAIM_HAVE_HDF5
#  include <hdf5.h>
#  if defined(H5_VERS_MAJOR) && defined(H5_VERS_MINOR)
#    if (H5_VERS_MAJOR > 1) || (H5_VERS_MAJOR == 1 && H5_VERS_MINOR >= 12)
#      define QTAIM_H5_HAS_RECLAIM 1
#    else
#      define QTAIM_H5_HAS_RECLAIM 0
#    endif
#  else
#    define QTAIM_H5_HAS_RECLAIM 1
#  endif

typedef struct aimh5_sbuf {
    char  *data;
    size_t len;
    size_t cap;
    int    oom;
} aimh5_sbuf;

QTAIM_INTERNAL int aimh5_pid(void);
QTAIM_INTERNAL void aimh5_sbuf_free(aimh5_sbuf *sb);
QTAIM_INTERNAL void aimh5_sbuf_append_n(aimh5_sbuf *sb, const char *s, size_t n);
QTAIM_INTERNAL void aimh5_sbuf_printf(aimh5_sbuf *sb, const char *fmt, ...);
QTAIM_INTERNAL const char *aimh5_find_tag_span(
    const char *buf, const char *end, const char *tag, const char **end_out);
QTAIM_INTERNAL int aimh5_copy_trimmed_tag(
    const char *buf, const char *end, const char *tag, char *out, size_t cap);
QTAIM_INTERNAL int aimh5_read_ints_cur(const char **cur, const char *end, size_t n, int32_t *out);
QTAIM_INTERNAL int aimh5_read_reals_cur(const char **cur, const char *end, size_t n, double *out);
QTAIM_INTERNAL int aimh5_read_reals_allow_unavail_cur(
    const char **cur, const char *end, size_t n, double *out);
QTAIM_INTERNAL int aimh5_read_token_cur(const char **cur, const char *end, char *tok, size_t cap);
QTAIM_INTERNAL int aimh5_block_ints_span(
    const char *buf, const char *end, const char *tag, size_t n, int32_t *out);
QTAIM_INTERNAL int aimh5_block_reals_span(
    const char *buf, const char *end, const char *tag, size_t n, double *out);

QTAIM_INTERNAL hid_t aimh5_make_fapl(int for_write);
QTAIM_INTERNAL hid_t aimh5_make_fcpl(void);
QTAIM_INTERNAL hid_t aimh5_make_gcpl(void);
QTAIM_INTERNAL const char *aimh5_libver_tag(int32_t lv);
QTAIM_INTERNAL void aimh5_silence_h5_errors_begin(H5E_auto2_t *old_func, void **old_client);
QTAIM_INTERNAL void aimh5_silence_h5_errors_end(H5E_auto2_t old_func, void *old_client);

QTAIM_INTERNAL hid_t aimh5_h5_group_create(hid_t loc, const char *name);
QTAIM_INTERNAL hid_t aimh5_h5_group_open_opt(hid_t loc, const char *name);
QTAIM_INTERNAL hid_t aimh5_h5_ensure_group(hid_t loc, const char *name);
QTAIM_INTERNAL void  aimh5_h5_delete_if_exists(hid_t loc, const char *name);
QTAIM_INTERNAL int   aimh5_h5_link_exists(hid_t loc, const char *name);

QTAIM_INTERNAL int aimh5_h5_put_str_attr(hid_t loc, const char *name, const char *val);
QTAIM_INTERNAL int aimh5_h5_replace_str_attr(hid_t loc, const char *name, const char *val);
QTAIM_INTERNAL int aimh5_h5_put_i32_attr(hid_t loc, const char *name, int32_t val);
QTAIM_INTERNAL int aimh5_h5_replace_i32_attr(hid_t loc, const char *name, int32_t val);
QTAIM_INTERNAL int aimh5_h5_put_i64_attr(hid_t loc, const char *name, int64_t val);
QTAIM_INTERNAL int aimh5_h5_put_f64_attr(hid_t loc, const char *name, double val);
QTAIM_INTERNAL int aimh5_h5_put_i32_scalar(hid_t loc, const char *name, int32_t val);
QTAIM_INTERNAL int aimh5_h5_put_f64_scalar(hid_t loc, const char *name, double val);
QTAIM_INTERNAL int aimh5_h5_put_str_scalar(hid_t loc, const char *name, const char *val);
QTAIM_INTERNAL int aimh5_h5_put_i32_arr(hid_t loc, const char *name, int rank, const hsize_t *dims, const int32_t *buf);
QTAIM_INTERNAL int aimh5_h5_put_u8_arr(hid_t loc, const char *name, int rank, const hsize_t *dims, const uint8_t *buf);
QTAIM_INTERNAL int aimh5_h5_put_f64_arr(hid_t loc, const char *name, int rank, const hsize_t *dims, const double *buf);
QTAIM_INTERNAL int aimh5_h5_put_str_arr(hid_t loc, const char *name, size_t n, size_t stride, const char *fixed_buf);

QTAIM_INTERNAL int aimh5_h5_replace_i32_scalar(hid_t loc, const char *name, int32_t val);
QTAIM_INTERNAL int aimh5_h5_replace_i64_scalar(hid_t loc, const char *name, int64_t val);
QTAIM_INTERNAL int aimh5_h5_replace_f64_scalar(hid_t loc, const char *name, double val);
QTAIM_INTERNAL int aimh5_h5_replace_str_scalar(hid_t loc, const char *name, const char *val);
QTAIM_INTERNAL int aimh5_h5_replace_i32_arr(hid_t loc, const char *name, int rank, const hsize_t *dims, const int32_t *buf);
QTAIM_INTERNAL int aimh5_h5_replace_i64_arr(hid_t loc, const char *name, int rank, const hsize_t *dims, const int64_t *buf);
QTAIM_INTERNAL int aimh5_h5_replace_f64_arr(hid_t loc, const char *name, int rank, const hsize_t *dims, const double *buf);

QTAIM_INTERNAL int aimh5_h5_get_str_attr(hid_t loc, const char *name, char *out, size_t cap);
QTAIM_INTERNAL int aimh5_h5_get_i32_attr(hid_t loc, const char *name, int32_t *out);
QTAIM_INTERNAL int aimh5_h5_get_i64_attr(hid_t loc, const char *name, int64_t *out);
QTAIM_INTERNAL int aimh5_h5_get_f64_attr(hid_t loc, const char *name, double *out);
QTAIM_INTERNAL int aimh5_h5_get_str_scalar(hid_t loc, const char *name, char *out, size_t cap);
QTAIM_INTERNAL int aimh5_h5_get_i32_scalar(hid_t loc, const char *name, int32_t *out);
QTAIM_INTERNAL int aimh5_h5_get_i64_scalar(hid_t loc, const char *name, int64_t *out);
QTAIM_INTERNAL int aimh5_h5_get_f64_scalar(hid_t loc, const char *name, double *out);
QTAIM_INTERNAL int aimh5_h5_get_dset_dims(
    hid_t loc, const char *name, int *rank_out, hsize_t dims_out[8], size_t *total_out);
QTAIM_INTERNAL int32_t *aimh5_h5_read_i32_all(
    hid_t loc, const char *name, int *rank_out, hsize_t dims_out[8], size_t *n_out);
QTAIM_INTERNAL int64_t *aimh5_h5_read_i64_all(
    hid_t loc, const char *name, int *rank_out, hsize_t dims_out[8], size_t *n_out);
QTAIM_INTERNAL double *aimh5_h5_read_f64_all(
    hid_t loc, const char *name, int *rank_out, hsize_t dims_out[8], size_t *n_out);
QTAIM_INTERNAL uint8_t *aimh5_h5_read_u8_all(hid_t loc, const char *name, size_t *n_out);
QTAIM_INTERNAL char *aimh5_h5_read_str_arr(hid_t loc, const char *name, size_t *n_out, size_t *stride_out);

QTAIM_INTERNAL const char *aimh5_envelope_name(int32_t env);
QTAIM_INTERNAL int32_t aimh5_parse_envelope_name(const char *s);
QTAIM_INTERNAL int aimh5_write_wfn_fields(hid_t gf, const qtaim_wfn *wfn);

QTAIM_INTERNAL int32_t aimh5_init_project_root_nolock(hid_t fid, const char *title_opt);
QTAIM_INTERNAL int32_t aimh5_is_root_single_mol_nolock(hid_t fid);
QTAIM_INTERNAL int32_t aimh5_list_molecules_nolock(hid_t fid, char ***ids_out, int32_t *count_out);
QTAIM_INTERNAL void    aimh5_free_molecule_list(char **ids, int32_t count);
QTAIM_INTERNAL hid_t   aimh5_open_mol_root_ro_nolock(
    hid_t fid, const char *mol_id_opt, int *close_mol_out, int32_t *status_out);
QTAIM_INTERNAL hid_t   aimh5_open_mol_subgroup_ro_locked(
    const char *aimh5_spec, const char *subgroup,
    hid_t *fid_out, hid_t *mol_out, int *close_mol_out, int32_t *status_out);
QTAIM_INTERNAL hid_t   aimh5_open_mol_subgroup_rw_locked(
    const char *aimh5_spec, const char *subgroup,
    hid_t *fid_out, hid_t *mol_out, int *close_mol_out, int32_t *status_out);
QTAIM_INTERNAL void    aimh5_close_mol_handles(
    hid_t fid, hid_t mol, int close_mol, hid_t sub);

QTAIM_INTERNAL int32_t aimh5_write_approx_density_gid(
    hid_t mol_root, const qtaim_multipole_approx_density *approx,
    const qtaim_multipole_approx_density_report *report_opt,
    int32_t n_cartoon_cps, const qtaim_cp *cartoon_cps_opt);
QTAIM_INTERNAL int32_t aimh5_write_persistence_tree_gid(
    hid_t mol_root, int32_t n_peaks, const qtaim_persistence_peak *peaks,
    const qtaim_persistence_report *report_opt);
#endif /* QTAIM_HAVE_HDF5 */

#endif /* QTAIM_AIMH5_INTERNAL_H */
