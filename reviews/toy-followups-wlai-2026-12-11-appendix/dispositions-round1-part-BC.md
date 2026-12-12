## What the author did about each finding (round 1, parts B and C)

- The verdict line said PASS while F1 and F2 were marked MEDIUM; the rule of the prompt is that PASS needs no HIGH or MEDIUM finding.
  The author treated the review as CHANGES REQUIRED until F1 and F2 were judged.

- F1 [MEDIUM] tw_exact.c, the qualifier of `tables`: **right, and fixed** (commit 18ec38f). `double(*const tables[8])[2]` is not the
  same type as `const double(*tables[8])[2]`: the elements were const before and are not in the new declaration. The replacement that
  the review proposes, `const double (*const tables[8])[2] = {v0.obs, v.obs, ...}` with the plain initializers, does not compile at
  -Wpedantic: GCC says "invalid use of pointers to arrays with different qualifiers in ISO C before C23", because C17 has no implicit
  conversion from `double(*)[2]` to `const double(*)[2]`, and that refusal was the reason for the change. The declaration is now
  `const double(*const tables[8])[2]` and each of the eight initializers is cast to `const double(*)[2]`. It builds at
  `-Wall -Wextra -Wpedantic -Wshadow -Wcast-qual -Werror` under gcc and clang, and for wasm32. The WebAssembly module is byte for byte
  the same as before (same size and sha256), so toylc-wasm.js and toylc-native.js are unchanged; only the hash of tw_exact.c in
  PROVENANCE.txt differs, as build.sh wrote it.

- F2 [MEDIUM] page-check.js, "a held view caused a TypeError": **not a finding.** It quotes the old code and the console line that the
  author put in results.txt to show the defect that the change fixes, and concludes: "The committed change is the correct minimal fix
  ... No further change needed."

- F3 [LOW] page-check.js, the comment about the first `size` bytes: **accepted.** The comment now says that build.sh links the module with
  --stack-first and that the check of where the static data end (`dataAbove`) tests that layout.

- F4 [LOW] PROVENANCE.txt, NOTICE.txt, build.sh, generated assets: the review finds them consistent ("None required"); **no change.**
