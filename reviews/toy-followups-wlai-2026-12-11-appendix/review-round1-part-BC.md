# Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5-mini, review server)
Run 2026-12-11T22:01:48 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 80 s.
Inlined files and SHA-256:
```
./prompt.md  c1340eb282fdf6e35d3a99b1861971e15e0be03429fc5caa772c6eb342afb098
./page-check.js.diff  25e3e634542314cba2bfb6f27553c1630c647a21965d1479e6709b872ca69245
./build-and-sources.diff  b98274c3912b8079c1c943e4a2727bad09beb39bdb23b8ec7e31f57b30064dd7
./provenance-and-notice.diff  225fbca66adf632d95e3036234e58030b188cccca1374020f77097cc3b4f8017
./generated-assets-heads.txt  f227fcf02e85485197e0cfffb9015bef4ff25ab690bba38fe9c6c2aef66b7edf
./page-core-excerpt.txt  4910020074b07381f0d37fee2b5234ff65416e6a8328a12d4e91e62ae5d67106
./results.txt  3596079d26d01ecedac1ec24d4603bb285b1e71d4c205ba24a1e52b39d0c1892
./build.sh.txt  4d6765269b2ff51d927c2797dd3d9e79f7358bcd51220d707a4042a2a93ba68f
./page-check.js.txt  993327746f6d8a2221861f12f0e114fd335b74bc1a814ee7b3937d6b1a75653c
./AGENTS.md  eab9227a5928132e536f831b70a471da747adc523882eca306132c03b18b6bdc
```


VERDICT: PASS

F1. [MEDIUM] dev/toyweb/tw_exact.c: changed qualifier position alters meaning
Quote:
> -    const double(*tables[8])[2] = {v0.obs, v.obs, d.d, d.fixed, d.shift, d.lin, d.lin_fixed, d.lin_shift};
> +    double(*const tables[8])[2] = {v0.obs, v.obs, d.d, d.fixed, d.shift, d.lin, d.lin_fixed, d.lin_shift};

What is wrong and for which path:
- Both forms are valid C17, but they mean different things. The original declaration
  "const double (*tables[8])[2]" declares tables as an array of pointers to arrays of 2 const double (the pointed-to doubles are const).
  The new declaration "double (*const tables[8])[2]" declares tables as an array of const pointers to arrays of 2 double (the pointers are const; the pointees are non-const).
- This is a semantic change in qualifiers. It may be harmless in practice if the code only reads through those pointers, but it is not the same declaration and could allow (or disallow) different operations depending on the surrounding code and types. The review rules ask whether the new declaration is "the same in meaning as the declaration it replaces" — it is not.

Smallest change that fixes it:
- If the original intent was to have both the pointees const and the pointers themselves const (safe and most restrictive), declare:
  const double (*const tables[8])[2] = { ... };
- If the original intent truly was pointers-to-nonconst, keep the new declaration but note that semantics changed. The safest single-line fix (preserving the original pointee constness while also making pointers const) is:
  const double (*const tables[8])[2] = {v0.obs, v.obs, d.d, d.fixed, d.shift, d.lin, d.lin_fixed, d.lin_shift};

F2. [MEDIUM] site/assets/research-toy-lchem/page-check.js: a held view over ex.memory.buffer caused a runtime TypeError
Quote (old code from the diff):
> -  const rows = [], stack = new Uint8Array(ex.memory.buffer, 0, size);

Quote (from results.txt console):
> [69430:69430:1211/184343.392055:INFO:CONSOLE:183] "agreement check TypeError: Cannot perform %TypedArray%.prototype.fill on a detached or out-of-bounds ArrayBuffer", source: http://127.0.0.1:55951/assets/research-toy-lchem/page-core.js (183)

What is wrong and for which path:
- Holding a typed-array view (Uint8Array) created over ex.memory.buffer across a call into the WebAssembly module that can grow memory is unsafe: if the module grows memory the previous ArrayBuffer becomes detached and operations like .fill throw a TypeError. The repository's own results (results.txt) show exactly this failure when the older code held the view across ex.w_check_run(i).
- The change in the reviewed diff replaces the persistent view with a factory (stackView = () => new Uint8Array(...)) and uses fresh views at each use site; that prevents the detached-buffer error.

Smallest change that fixes it:
- The committed change is the correct minimal fix: replace the persistent view with a function creating a new Uint8Array(ex.memory.buffer, 0, size) and make every use call that function (as done in the diff). No further change needed.

F3. [LOW] site/assets/research-toy-lchem/page-check.js: comment "the stack is the first `size` bytes" — check of truth conditions
Quote (page-check.js):
> /* the stack is the first `size` bytes of the module's memory; the view is made anew where it is used, because the toy
>  * allocates and the memory can grow in a case, which detaches the buffer and leaves an older view empty */

What I read and what is wrong / note:
- Given the build flags in build.sh (the script uses linker flags: -Wl,--stack-first -Wl,-z,stack-size=1048576 and the BUILD sets STACK=1048576), the stack is placed first and its size is the value exported as __stack_pointer; the code reads size = ex.__stack_pointer.value and then uses that for the low-memory range. With --stack-first, it is correct to treat the first `size` bytes as the shadow stack region and to form a Uint8Array(ex.memory.buffer, 0, size) over it.
- The comment is therefore accurate for the project's build configuration. If the build flags changed, this assumption would need revisiting; the code nevertheless checks ex.__data_end.value > size (dataAbove) which documents and tests the memory layout at runtime.

Smallest change (optional):
- Add a short runtime assertion or a comment referring to the linker flags (e.g. "assumes --stack-first and -z,stack-size=$STACK") to make the dependency explicit. This is optional; current state is correct for the repository's build.

F4. [LOW] PROVENANCE.txt, NOTICE.txt, build.sh and generated asset headers: consistent rewording about source publicity and compiler versions
Quote (PROVENANCE.txt):
> Built on 2026-12-12 (UTC) from the C source of the toy, at commit ca9a063, and of its page interface.
> The source of the toy and of its page interface was made public on 2026-12-11 by the maintainer's decision.
> WebAssembly: clang version 23.1.5; LLD 23.1.5; wasi-libc 1:0+659+2e6fb9d8-2 wasi-compiler-rt 23.1.5-1; flags --target=wasm32-wasip1 -std=c17 -O2 -ffp-contract=off;
>   module: 309684 bytes, sha256 7417436779307efb7c060ef2b04ce4b5949e94a2af844c9289aa20c55327fd19; it imports nothing

Quote (build.sh):
> # The source was made public on 2026-12-11 by the maintainer's decision. PROVENANCE.txt, the first line of
> # toylc-wasm.js, licenses/NOTICE.txt and (printed by tw_native.c, whose hash PROVENANCE.txt lists) toylc-native.js
> # all say so.

What I read and what is wrong / note:
- The edits consistently reword the "not yet public" text to "made public on 2026-12-11 by the maintainer's decision" across PROVENANCE.txt, NOTICE.txt, the generated toylc-wasm.js header (generated-assets-heads.txt shows the new header), and tw_native.c output. The dates, the commit hash in PROVENANCE.txt, the module byte count and sha256 match the generated-assets-heads.txt and the results.txt run output provided.
- There is no contradiction visible between the diffs and the author's reported results (results.txt shows the module 309684 bytes and the sha256 matching 7417436...).

Smallest change:
- None required; the changes are consistent.

Checked and found sound:
- B1: I inspected site/assets/research-toy-lchem/page-check.js (before and after in the diff) and page-core-excerpt.txt. The only place that previously held a typed-array view across a module call that may grow memory was the old line in page-check.js:
  "const rows = [], stack = new Uint8Array(ex.memory.buffer, 0, size);"
  The change replaces it with stackView = () => new Uint8Array(...), and all uses now obtain fresh views. page-core.js helpers (Q.str and Q.out) create views locally or copy out (slice) so they do not hold a view across a module call. The change is correct and complete for the files reviewed.
- B2: I read build.sh and page-check.js: the code relies on the linker flags (-Wl,--stack-first and -Wl,-z,stack-size=...) and on the exported __stack_pointer value; under those build conditions the stack indeed occupies the low addresses and new Uint8Array(ex.memory.buffer, 0, size) is an appropriate view and remains valid after memory growth (growth only increases the high end). The runtime check ex.__data_end.value > size corroborates the assumed layout.
- C1: I read PROVENANCE.txt, NOTICE.txt, build.sh and generated-assets-heads.txt and compared them to results.txt. The dates, commit id (ca9a063), module size and sha256 in PROVENANCE/headers match the results.txt output shown. The wording about the source being made public on 2026-12-11 is consistent across the files.
- C2: I read build.sh: it uses -ffile-prefix-map and computes TOY_COMMIT from git, and appends "+modified" if the worktree is dirty; the script's comments about reproducibility reflect what the script does. The declaration double(*const tables[8])[2] is valid C17, but it is not the same in meaning as the previous const double(*tables[8])[2]; they place const in different positions (pointer const vs pointee const). The smallest safe fix to preserve original pointee constness while making pointers const (if pointer-const was desired) is to declare:
  const double (*const tables[8])[2] = { ... };

Not checkable here:
- I cannot run the build or the page in a browser. To fully confirm runtime behavior (e.g. that the page no longer throws the detached-buffer TypeError in all targeted browsers), the headless Chrome run described in results.txt or a local build+test must be executed; I relied on the provided results.txt for runtime evidence.
- I cannot inspect the full generated assets (toylc-wasm.js, toylc-native.js) beyond the first lines (generated-assets-heads.txt is provided but the full blobs are not inlined). Verification of byte-for-byte contents or reproducing the build would require running build.sh on a machine with the same toolchain.