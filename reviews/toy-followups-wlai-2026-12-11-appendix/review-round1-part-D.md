# Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5-mini, review server)
Run 2026-12-11T22:01:48 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 80 s.
Inlined files and SHA-256:
```
./prompt.md  91eb517575c383b4cc8fa55e1b2a1833c8dde49b8725ef3c5361500d800ccc09
./native-values-old-new.txt  9608fd3063c7e4c75e73afeb8f9bf63da9eb0c648e665c302ccefb41d3eba284
./toy-tests-and-cmake.diff  bc88c651f9274f1ef5d928d459e0e064de15a3bf8cc8edba02b58baac206f8dc
./toy-module-sources.diff  5ee498a9c943f533729b4c67e2d99dd6b520ff99b7ae7bd6878add5a715643dc
./toy-commit-messages.txt  fc0d50b0e47040c00889070693347e584f88ff10fef15c1e6b7076725176c6dc
./results.txt  b59aff27e983202724ada3bf0e5d228b91bebdf53c8650e2feec6cb27a2cf644
./AGENTS.md  eab9227a5928132e536f831b70a471da747adc523882eca306132c03b18b6bdc
```


VERDICT: CHANGES REQUIRED

F1. [MEDIUM] dev/toylc/toylc_build.c: drive-width squaring rejects tiny but valid widths
- Exact text it concerns (from toylc_build.c):
  ```
  if (q.kind != TOYLC_DRIVE_ROTATE && isfinite(q.width) && (!(q.width * q.width > 0.0) || !isfinite(q.width * q.width)))
      return TOYLC_EINVAL;
  ```
- What is wrong, and for which input or path:
  - This guard rejects finite q.width > 0 which nonetheless has q.width * q.width rounded to 0.0 (underflowed to zero) or otherwise not finite. That will reject extremely small positive widths (subnormal values whose square underflows) even though the prior code accepted any q.width > 0.0. The change thus refuses inputs that were valid before (very small positive width), violating backward compatibility of the API and the stated intent to reject only non-finite or out-of-range inputs.
- Smallest change that fixes it:
  - Remove the extra squared check and rely on the existing positivity and isfinite(q.width) checks. For example:
    ```
    if (q.kind != TOYLC_DRIVE_ROTATE && !isfinite(q.width)) return TOYLC_EINVAL;
    ```
    or, if a stronger check is truly required, test the width itself for a practical minimum instead of squaring it:
    ```
    if (q.kind != TOYLC_DRIVE_ROTATE && !(q.width > DBL_MIN) ) return TOYLC_EINVAL;
    ```

F2. [MEDIUM] dev/toylc/toylc_build.c: quad_axis length check rejects very-small (nonzero) axes
- Exact text it concerns (from toylc_build.c):
  ```
  if (p->quad[n] != 0.0) {
      double qlen = norm3(p->quad_axis[n]);
      if (!(qlen > 0.0) || !isfinite(qlen)) return TOYLC_EINVAL;
  }
  ```
- What is wrong, and for which input or path:
  - Previously the code rejected only the exact zero vector for quad_axis (memcmp check). The new qlen > 0.0 test uses the squared-sum norm and will treat very-small nonzero components whose squared sum underflows to zero as invalid. That again rejects finite but extremely small quad_axis vectors which earlier were accepted. This is a change in accepted inputs and may break callers using tiny but meaningful axes.
- Smallest change that fixes it:
  - Replace the qlen test by the original intent: check that at least one component is nonzero and all components are finite. For example:
    ```
    if (p->quad[n] != 0.0) {
        if (!nonzero3(p->quad_axis[n]) || !finite3(p->quad_axis[n])) return TOYLC_EINVAL;
    }
    ```
    (nonzero3 already exists and treats signed zeros properly.)

F3. [MEDIUM] dev/toylc/toylc_build.c: toylc_build_delta keeps heap pointers across calls that may allocate
- Exact text it concerns (from toylc_build.c):
  ```
  toylc_state *work = malloc(3 * sizeof *work);
  if (!work) return TOYLC_ENOMEM;
  int32_t st = build_delta(full, base, &work[0], &work[1], &work[2], s);
  free(work);
  return st;
  ```
- What is wrong, and for which input or path:
  - The wrapper allocates a single heap block "work" and passes pointers into it (work[0], work[1], work[2]) to build_delta. Inside build_delta, calls such as toylc_normalize_numeric (called when the base build lacks a closed-form norm) lead to toylc_quadrature, which itself mallocs. That means the code retains pointers to the earlier malloc'd "work" while performing further allocations. In some WebAssembly allocation/configurations a memory grow/allocation can interact with the allocator in ways that make retaining pointers across allocations fragile (the prompt explicitly warns of this scenario). Even if most conventional C allocators keep previously returned pointers valid across other allocations, passing pointers to a heap block around while invoking additional allocations increases the risk of subtle portability issues in constrained environments like some WebAssembly toolchains.
- Smallest change that fixes it:
  - Avoid holding pointers into a working heap block across calls that may themselves allocate. One straightforward minimal fix is a two-phase approach: first perform any calls that may allocate (e.g. toylc_build, toylc_normalize_numeric) into temporary (stack or separately-allocated) states; only after those calls complete, malloc the working array and copy the prepared states into it. Concretely, move the allocation of the final "work" block to after any normalization/quadrature calls on the temporary states, then proceed. This guarantees that no pointer into "work" exists while code that may allocate is running.

F4. [LOW] dev/toylc/toylc_build.c: add_source checks s0*s0 > 0.0 and s0*s0 finiteness
- Exact text it concerns (from toylc_build.c):
  ```
  if (!isfinite(scale) || !(s0 > 0.0) || !(s0 * s0 > 0.0) || !isfinite(s0 * s0) || s->n_src >= TOYLC_MAX_SOURCE)
      return TOYLC_EINVAL;
  ```
- What is wrong, and for which input or path:
  - Checking !(s0 * s0 > 0.0) or !isfinite(s0 * s0) can reject tiny positive s0 whose square underflows to 0. This again tightens acceptance compared with a simple "s0 > 0.0 && isfinite(s0)" test and may refuse otherwise valid tiny smoothing lengths.
- Smallest change that fixes it:
  - Replace the squared tests with explicit checks on s0 itself:
    ```
    if (!isfinite(scale) || !(s0 > 0.0) || !isfinite(s0) || s->n_src >= TOYLC_MAX_SOURCE) return TOYLC_EINVAL;
    ```

F5. [LOW] docs / commit message vs tiny numeric differences
- Exact texts it concerns:
  - From toy-commit-messages.txt (commit e14cdfe):
    ```
    toylc: build_delta and the quadrature keep working states on the heap
    ...
    Results are unchanged.
    ```
  - From native-values-old-new.txt (example lines):
    ```
    v differs: critical points: every setting on index 30 old -0.02472309135989853 new -0.02472309135989844 rel 3.65e-15
    values compared 11365 differing v: 6
    ```
- What is wrong, and for which input or path:
  - The commit message asserts "Results are unchanged." In the measured native-values comparison nine entries differ in their last digits up to about 3.65e-15 relative. These tiny numeric differences are expected from benign reordering/algorithmic changes (hypot vs sqrt, different reduction order, and heap vs stack placement can change rounding), but the statement "Results are unchanged." is strictly inaccurate. This is a documentation/commit-text inaccuracy rather than a numeric defect.
- Smallest change that fixes it:
  - Amend the commit message or surrounding documentation to say results agree within floating-point rounding, e.g. "Results agree within rounding; max observed relative difference ~3.7e-15" or similar.

Checked and found sound:
- D1 (mallocs freed / TOYLC_ENOMEM and state unchanged): I inspected all added mallocs (toylc_build_delta wrapper in toylc_build.c and the temporary state allocation in toylc_quadnorm.c). Each allocation has an immediate null check returning TOYLC_ENOMEM. The wrappers always free the allocated block before returning; the API contract that *s is left unchanged on error is implemented for toylc_build_delta because the heavy work is performed on the working states and *s is only assigned on success. I found no path where an allocation failure would leave *s partially modified.
- D2 (guards against non-finite / out-of-range inputs): I read the added isfinite/nonzero checks across toylc_build, toylc_eval, toylc_flow_map, toylc_convective_flow_map, toylc_gsum_newton, toylc_quadrature, etc. The guards generally return TOYLC_EINVAL for non-finite inputs and TOYLC_ENOMEM where an allocation failed. The error codes used appear consistent with the header comments. However several newly stricter checks (squaring/qlen tests) may refuse inputs that were accepted before (see F1 and F2).
- D3 (reentrancy / globals): I inspected the diffs and found no new mutable static or file-scope state introduced. New helper functions are static inline and there are no new global variables. The library remains reentrant in the reviewed units.
- D4 (VLAs/_Complex/threads.h/UB/warnings): The changes adhere to C17 conventions: no VLAs or _Complex or threads.h were introduced. I searched for obvious UB patterns (out-of-range shifts, signed overflow, uninitialized reads) in the changed code and found none. The code introduces a few defensive isfinite/hypot/hypot-style rewrites to avoid overflow/underflow; these are reasonable. I cannot compile here to check for new warnings at -Wall -Wextra -Wpedantic -Werror, but the author reported a pedantic build with no warnings (results.txt shows cmake with -Wpedantic -Werror passed).
- D5 (commit e14cdfe "Results are unchanged" vs tiny differences): The diffs introduce small arithmetic reordering (hypot use, guarded branches, different reductions and the move of working states to heap). The tiny last-digit differences shown in native-values-old-new.txt are consistent with expected floating-point roundoff from these changes; they are not evidence of a correctness defect in the algorithm. The commit message claiming "Results are unchanged." is slightly inaccurate; the code changes explain the tiny differences.
- D6 (Wasm pointer retention across allocation): I inspected the allocation pattern. The new toylc_build_delta wrapper allocates a single work block and passes its elements to build_delta; build_delta may call toylc_normalize_numeric / toylc_quadrature, which itself mallocs. Thus the code does hold pointers into the heap across calls that allocate. In typical C environments that is safe (malloc generally does not move already-allocated blocks), but the prompt's wasm-specific warning is relevant: the pattern retains pointers to a malloc'd block while calling other code that may allocate, which is a fragile pattern for environments with unusual allocator semantics (WebAssembly toolchains / memory growth considerations). I point this out in F3 and propose a safe two-phase construction as the minimal change.

Not checkable here:
- I cannot run the test suite or reproduce whether any of the newly stricter guards (squaring checks, qlen checks) actually reject realistic inputs used by callers in your environment; that requires running tests and feeding borderline subnormal inputs.
- I cannot verify WebAssembly-specific allocator behavior (whether an allocator used at runtime can relocate heap allocations or otherwise invalidate pointers during memory growth). Confirming whether the pointer-across-allocation pattern is actually problematic in your WASM toolchain requires running the module in the intended WASM environment or inspecting the allocator details used at link/run time.
- I cannot compile here to confirm the code is free of warnings at -Wall -Wextra -Wpedantic -Werror on all supported compilers/platforms; the author's reported pedantic build passed, but I did not reproduce it.

Summary / recommended actions
- Relax the extra squared checks that can reject very small-but-finite inputs (F1, F2, F4): prefer direct checks on the original quantity (isfinite and > 0), or test components with nonzero3, rather than squaring and testing the result. This restores acceptance of subnormal-but-valid inputs while keeping protections against NaN/inf.
- For the heap-work pattern in toylc_build_delta (F3), redesign the sequence so that any calls that may allocate (normalize/quadrature) are performed before allocating the shared work block, or else perform the potentially-allocating work on temporaries and only allocate the final work block afterwards and copy into it. This avoids holding pointers into the work allocation across further allocations, which reduces the risk in some WebAssembly toolchains.
- Update commit message/documentation wording that claims "Results are unchanged" to acknowledge tiny floating-point differences within rounding error (F5).