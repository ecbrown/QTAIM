# Native integrals engine: bringing it up to scratch (maintainer request, 2026-12-04)

Today: src/qtaim_ints_md.c (McMurchie-Davidson, S/T/V and a dense n^4 ERI array, per contracted AO term pairs, no
shell-quartet screening, no on-the-fly J/K, no fitting; Wolfram bridge exposes 1e only).

Work in order; each stage is committed only when its gate passes.
1. Reference harness: element-wise comparison of S, T, V, ERI with an independent engine (libcint through PySCF used
   only to generate stored reference data) for s..i, spherical and Cartesian, contracted, several geometries,
   including tight heavy-atom exponents. Report the current errors first. Gate: |diff| <= 1e-11 relative-or-absolute.
2. Shell-based evaluation with shared primitive-pair data; rigorous Cauchy-Schwarz and density-weighted screening
   with a stated threshold and measured error; deterministic OpenMP. Gate: same accuracy; report speedups.
3. Direct J and K builds (no n^4 storage); molecular Auto mode (`qtaim_wfn_from_geometry`) uses them. Gate: J, K and SCF
   energies against dense results and the reference; peak memory O(n^2) plus threads x batch.
4. Density fitting (3c and 2c integrals, metric by Cholesky with reported linear dependence). Gate: fitting error
   measured, never hidden.
5. Faster kernels where profiling says (Rys or Head-Gordon-Pople), adaptive Boys evaluation with stated accuracy.
6. Triple stack: every public routine in C, the Wolfram C bridge and native Wolfram (or say precisely what is not
   mirrored). Header stays the contract; breaking changes are not allowed.
Out of scope unless asked: small-component/Breit integrals, derivative integrals (list them as next steps).
Rules: C17, no VLAs, reentrant, no globals, no external integral library in the product, MIT.
