## What the author did about each finding (round 1, part D)

No change was made to dev/toylc: the author judged F1 to F4 not to be defects, and F5 not a defect of the code. The excerpts of the
unchanged lines that the answers rely on are in evidence-excerpts.txt (E1 to E4).

- F1 [MEDIUM] toylc_build.c, the drive-width guard `!(q.width * q.width > 0.0) || !isfinite(q.width * q.width)`: **not a defect; the
  guard is the point.** The drive squares its width and divides by the square: toylc_drive.c has `double w2 = q->width * q->width;`
  and then `tj_axpy(&e, -1.0 / w2, &r2, n);` (E2b). If w2 underflowed to 0.0 the exponent would be -inf, or NaN at the center where
  r2 is 0, and the drive would give NaN densities. Before this change such a width (below about 1e-162) was accepted and gave NaN;
  it is now refused with TOYLC_EINVAL, as the commit message of 08fe79e says: "guards against non-finite and out-of-range inputs".
  No result that was finite is refused. The relaxation that the review proposes (drop the squared test) would bring back the division
  by zero, and its other proposal (`q.width > DBL_MIN`) would still let a width whose square underflows through.

- F2 [MEDIUM] toylc_build.c, the quadrupole axis: **unfounded.** The review says that qlen "uses the squared-sum norm" and underflows.
  `norm3` is `hypot(hypot(v[0], v[1]), v[2])` (E1), which does not underflow for small components: hypot(1e-200, 0) is 1e-200.
  `qlen > 0.0` is false only for the zero vector, which the old code also refused (the removed line compared the three
  components with zero), and non-finite components were already refused by `finite3(p->quad_axis[n])`, an unchanged line. The only
  new refusal is of a finite axis whose length overflows (components near 1e308); the axis is then divided by that length to make
  the unit vector `u` (`len = norm3(a), u[3] = {a[0] / len, ...}`, toylc_build.c line 196), which would give a zero vector.

- F3 [MEDIUM] toylc_build_delta, "keeps heap pointers across calls that may allocate": **unfounded.** In WebAssembly, memory.grow keeps
  every address valid and every byte in place; what is replaced is the JavaScript object memory.buffer, so only JavaScript views
  (the page-check.js change of part B) are affected. A C pointer into a malloc'd block stays valid across later allocations and
  across a memory growth, as in any other C environment, and the review itself says so ("In typical C environments that is safe").
  `work` is not freed, moved or reallocated while build_delta runs; toylc_build_delta frees it once, after build_delta returns (E4).
  The question D6 of the prompt was worded in a way that invited this reading; it is reworded in this round.

- F4 [LOW] toylc_build.c, add_source `!(s0 * s0 > 0.0) || !isfinite(s0 * s0)`: **not a defect, same as F1.** A source uses the square of
  its smoothing length in `s2.c[0] += q->s0 * q->s0;` followed by `tj_powr(&w, &s2, -0.5, n);` (E3b): at the source's center s2 is s0
  squared, and a zero would make the field infinite there. A source whose smoothing length is so small that its square underflows
  has no finite field at its center, so refusing it is what the guard is for.

- F5 [LOW] "Results are unchanged." in the message of e14cdfe: **noted; not a defect of the code, and not changed here.** The sentence
  is in a commit of the toy's development branch, which is not part of this repository's history. The facts are stated where they
  are used: native-values-old-new.txt, and the Realignment entry of the page's review record, say that 9 numbers of one case differ in
  their last digits by at most 3.65e-15 relative.
