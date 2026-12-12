VERDICT: CHANGES REQUIRED

Tracked files are unchanged. The [combined unified patch](build-review/patches/review-fixes.patch) passes `git apply --check`. Individual patches are linked below; apply the combined patch once because several findings share files.

**F1 — HIGH: signed overflow while reading a long character reference**

`dev/toyweb/check_article.c:168,188`:
> `int digits = 0, hex = 0;`  
> `++digits;`

A reference containing more than `INT_MAX` leading zero digits overflows this counter before character validation finishes.

Ran `build-review/article-agent/xml-subagent/reference_overflow build-review/article-agent/xml-subagent/zero-digits-review.bin`. This exercises the original parser using repeated mappings rather than allocating several gigabytes of physical memory. UBSan reported:

```text
check_article.c:188:13: runtime error: signed integer overflow:
2147483647 + 1 cannot be represented in type 'int'
```

The counter only needs to record whether any digit occurred. The [article patch](build-review/patches/check_article.c.patch) replaces this parser with Expat and also guards file-buffer growth. Expat linking is included in the combined patch.

**F2 — HIGH: the XML checker gives incorrect verdicts**

`dev/toyweb/check_article.c:3` claims:
> “well-formed XML with namespaces, as Python's ElementTree reads it”

Namespace comparisons at lines 330–360 compare source bytes rather than expanded and normalized attribute values. Default namespace bindings bypass reserved-name checks at lines 322–323. The attribute limit and processing-instruction parser introduce further differences.

Running both programs on the saved fixtures produced:

| Input | Python | C |
|---|---:|---:|
| `<p xmlns:a="urn:x" xmlns:b="urn:&#120;" a:x="1" b:x="2"/>` | Reject: duplicate attribute | Accept |
| `<p xmlns="http://www.w3.org/XML/1998/namespace"/>` | Reject | Accept |
| `<p xmlns:xml="http://www.w3.org/XML/1998/namespac&#101;"/>` | Accept | Reject |
| `<?a:b?>` | Reject | Accept |
| `<p xmlns:a="urn:}x" a:x="1"/>` | Reject | Accept |
| An element with 257 distinct attributes | Accept | Reject: “too many attributes” |

The supplied differential corpus missed these cases. Commands, fixtures, and outputs are in the [article review](build-review/article-agent/REPORT.txt).

Fix: the [article patch](build-review/patches/check_article.c.patch) uses Expat’s namespace parser with ElementTree’s separator. The combined patch adds the dependency and regression cases. The patched checker matched all 2,097 supplied cases and the added cases.

**F3 — HIGH: damaged reports can produce a false PASS**

Relevant text in `dev/toyweb/check_report.c`:

- Line 327: `strcmp(k, key) == 0`
- Lines 335–340: returns the first matching field.
- Line 539: `j.n = strlen(report);`
- Lines 573–574: an invalid `smoked` field is treated like an absent field.
- Lines 627–628: console-read failure is ignored.

The report probes produced these differences:

| Modification to an otherwise passing report | Python | C |
|---|---:|---:|
| Append a second `"pass":false` | FAIL, exit 1 | PASS, exit 0 |
| Replace the key with `"pass\u0000ignored"` | Exit 1 | PASS |
| Append percent-encoded NUL and garbage after the JSON | Exit 1 | PASS |
| Set `"smoked":null` or `"smoked":"oops"` | Exit 1 | Prints zero; PASS |
| Supply a missing console-log path | Exit 1 | PASS |

The duplicate-key case even writes JSON whose last `pass` value is false while printing PASS.

Evidence: `python3 -I build-review/report-agent/probe_report.py` and `probe_report_expanded.py`; [results](build-review/report-agent/expanded.txt).

Fix: the [report patch](build-review/patches/check_report.c.patch) preserves decoded lengths, uses the last matching member, distinguishes absent from invalid optional fields, and rejects console-read failure.

**F4 — HIGH: numeric tokens are silently truncated**

`dev/toyweb/check_report.c:309–314`:
> `char buf[64];`  
> `if (len >= sizeof buf) len = sizeof buf - 1;`  
> `return strtod(buf, NULL);`

For `values` equal to `1.` followed by 70 zeroes and `e4`, both programs pass, but Python prints `10000 values` and C prints `1 values`. The saved JSON retains the original number, contradicting the printed result.

Also, `usable()` applies its count-conversion bound to `maxRel`, `maxAbs`, and `milliseconds`; `maxRel:1e20` is incorrectly rejected as the wrong kind.

These cases were reproduced by `probe_report.py`. Fix: the [report patch](build-review/patches/check_report.c.patch) converts the complete validated token and separates finite metrics from cast-bounded counts.

**F5 — HIGH: allocation failure fabricates output and still passes**

`dev/toyweb/check_report.c:327`:
> `int hit = k && strcmp(k, key) == 0;`

Lines 610, 617, and 624 also substitute empty strings when decoding fails:
> `label ? label : ""`

A failed key-decoding allocation becomes an ordinary missing-key result. Repeated lookups then substitute false flags or zero counts.

The allocation-failure harness reproduced PASS while changing:

- `dataAbove` from true to false;
- `overflowTrapped` from true to false;
- `smoked` from 3 to 0;
- the peak-case or math-function name to an empty string.

For example:

```sh
ASAN_OPTIONS=detect_leaks=0 MOVE_REALLOC=1 FAIL_ALLOC=123 \
  build-review/safety-agent/report_alloc_harness \
  build-review/safety-agent/server.log build-review/safety-agent/result.json \
  build-review/safety-agent/console.log 'Browser 1'
```

It exited zero and printed PASS with altered output. See the [failure evidence](build-review/safety-agent/SAFETY_REVIEW.md).

Fix: the [report patch](build-review/patches/check_report.c.patch) compares known keys without allocation and propagates all remaining allocation failures. All 15 injected failures in the final patched version reject without leaks or PASS.

**F6 — HIGH: a failed result write can still produce PASS**

`dev/toyweb/check_report.c:433`:
> `return fclose(out) == 0;`

An earlier buffered write can fail while the later `fclose` succeeds. With a valid report whose emitted result is 4,097 bytes, writing to `/dev/full` printed PASS and exited zero.

Reproducer:

```sh
build-review/safety-agent/check_report \
  build-review/safety-agent/write-error-4097.log /dev/full \
  build-review/safety-agent/console.log 'Browser 1'
```

The [report patch](build-review/patches/check_report.c.patch) checks `ferror(out)` before closing and also checks `fclose`. All 14 tested failed-write boundary cases then reject. The existing “result file cannot be written” test only exercises failed opening.

**F7 — HIGH: the new numerical-result guards accept infinity**

`dev/toylc/toylc_eval.c:616–617`:
> `bad |= isnan(out->J0[k]) || isnan(out->dJ0[k]);`

The new checks catch NaNs but accept overflowing derivatives.

Starting from default parameters, set:

```c
p.n_rad[1] = 0;
p.c = HUGE_VAL;
p.rad[0][0].expo = 1e70;
```

Build the state, then evaluate order 6 at `p.X[0]`. Running `build-review/toy-agent/probe-current` produced:

```text
exponent 70 build=0 eval6=0 infinities=10 J0=5.0794908747392779e+104
```

Thus `TOYLC_OK` accompanies ten infinite requested derivatives. The underlying overflow predates these follow-ups; the defect is the incomplete new guard.

Fix: the [evaluation patch](build-review/patches/toylc_eval.c.patch) uses `!isfinite` for populated results while retaining the exclusions for deliberately unavailable fields and cusps. The patched probe returns `TOYLC_EINVAL`.

**F8 — HIGH: concurrent checks can pass using another run’s report**

`dev/toyweb/check.sh:20,39`:
> `WORK=$ROOT/build/toyweb-check`  
> `rm -rf "$WORK"`

Both invocations subsequently watch the same `server.log`. One invocation can replace the other’s files, allowing a browser that never reports to pass using the other browser’s report.

Ran `python3 -I build-review/shell-agent/mock-pipeline.py`, using the real C checkers and mocked external commands:

```text
pipeline-shared-work: no-report browser check status=0; report browser check status=0
pipeline-unique-work: no-report browser check status=1; report browser check status=0
```

This is preexisting orchestration behavior, included because you explicitly requested this check.

Fix: the [shell patch](build-review/patches/check.sh.patch) creates and prints a unique work directory for each invocation.

**F9 — MEDIUM: the port changes checks and loses a real failing report**

`dev/toyweb/check_report.c:11–13` acknowledges:
> “Python let some other reports through … this program does not.”

Lines 338–357 enforce the additional types and validate every math-library row. `test_check_tools.sh:104` explicitly expects rejection of numeric `pass`.

I read “keeping exactly what it checks” as preserving acceptance/rejection and saved report content, including accepted malformed inputs. Under that reading, the deliberate stricter behavior is not an exact port. The supplied report differential reproduces **37 differences**, including numeric flags, boolean counts, numeric labels, and rows Python skips because their count is false.

There is also a page-produced case: an infinite relative difference becomes `maxRel:null` with `pass:false`. Both programs exit 1, but Python saves the report first; C rejects it at line 558 before reaching `write_result` at line 592.

Fix: the [report patch](build-review/patches/check_report.c.patch) and [test patch](build-review/patches/test_check_tools.sh.patch) restore the demonstrated compatibility cases and save the null-containing failure report. The supplied differential then gives **1,554 matches, zero differences**.

This patch is not complete arbitrary-input Python equivalence: arbitrary-size counts, container-valued display fields, and deeper nesting still require compatibility work. For the page’s current schema, I found no intact emitted report that reverses its pass/fail flag; the null case loses evidence rather than falsely passing.

**F10 — MEDIUM: new range checks reject unused, finite parameters**

`dev/toylc/toylc_build.c:68,275–280`:
> `if (!isfinite(u) || !isfinite(sn)) return TOYLC_EINVAL;`  
> `!isfinite(p->vp_smooth * p->vp_smooth)`  
> `!isfinite(p->smooth[n] * p->smooth[n])`

These magnitude checks apply even when the selected model does not use the quantity.

Four reproduced examples are rotation with an unused `S[3]=DBL_MAX`, strain with an unused large `u`, Gaussian primitives with large smoothing lengths, and a source-free state with large `vp_smooth`.

`probe-old` builds and evaluates all four successfully; `probe-current` returns `TOYLC_EINVAL`. The earlier density is finite and identical in these cases.

Fix: the [construction patch](build-review/patches/toylc_build.c.patch) applies derived-magnitude checks where the corresponding term acts. It retains raw finite/nonnegative checks and active-source checks.

**F11 — MEDIUM: the browser timeout does not bound shutdown**

`dev/toyweb/check.sh:79,91–92`:
> `timeout 1800 "$CHROME"`  
> `kill "$BROWSER" …`  
> `wait "$BROWSER" …`

GNU `timeout` sends TERM and can continue waiting indefinitely when the browser ignores it. Both normal completion and cleanup can therefore hang. The final `"$CHROME" --version` substitution is also unbounded, and its failure status is hidden by the surrounding command.

Ran `python3 -I build-review/shell-agent/lifecycle-probe.py`, with shortened durations:

```text
original deadline: STILL RUNNING after 0.8s
kill-after deadline: status -9, elapsed 0.431s
```

The pipeline mock also showed a version command exiting 7 followed by PASS.

Fix: the [shell patch](build-review/patches/check.sh.patch) adds `--kill-after=5` and obtains the version in a separately checked, bounded command. These orchestration defects predate the follow-ups.

**F12 — MEDIUM: the CPU-test gate gives false failures under restricted CPU sets**

`dev/toyweb/test_check_tools.sh:116`:
> `if taskset -c 0-3 true 2> /dev/null; then`

Success means that the requested mask intersects the permitted CPUs, not that all four are permitted.

Directly, `taskset -c 0,999 sh -c 'taskset -cp "$$"'` succeeded while reporting CPU 0 only. With a mocked permitted set `{1,3}`, the unchanged suite produced three failures despite correct `last_cpus.sh` output.

Fix: the [test patch](build-review/patches/test_check_tools.sh.patch) probes CPUs 0–3 individually before running the fixed-mask cases. It correctly skips the restricted case and passes the unrestricted case.

**F13 — LOW: the documented construction-stack figure is stale**

`dev/toylc/TOY_LC.md:73–74`:
> “need 66 KB … A thread with 512 KB … holds every call”

The later state-preservation change adds `toylc_state out` to `toylc_build`, which `toylc_build_delta` calls.

Ran:

```sh
cc -std=c17 -O2 -ffp-contract=off -fstack-usage -Idev/toylc \
  -c dev/toylc/toylc_build.c -o build-review/toy-agent/stack-build.o
```

GCC reports **92,096 bytes for `toylc_build` alone**, before callees. That disproves the current 66 KB peak; it does not establish a replacement total peak or show the configured WebAssembly stack inadequate.

Fix: the [documentation patch](build-review/patches/TOY_LC.md.patch) removes the stale bound and records the measured lower bound and its method.

**F14 — LOW: the color-check claim exceeds the preserved check**

`dev/toyweb/check_article.c:7`:
> “every fill and stroke attribute is `"#rrggbb"` or `"none"`”

Both the original Python and C accept:

```html
<svg><rect fill='red' stroke = "blue"/></svg>
```

I ran both against `build-review/article-agent/cases/singlequote-red.html`; both exited zero. Their rule matches literal `fill="..."` and `stroke="..."` spellings only.

Changing that acceptance would broaden the port’s checks. The [article patch](build-review/patches/check_article.c.patch) and shell header instead describe the preserved literal-text checks accurately.

**Checked and found sound**

- **1:** Strict GCC and Clang C17 builds passed with the requested warnings and sanitizers; MinGW cross-builds passed. Reallocation uses retained indexes correctly; no mutable file-scope state, VLA, `_Complex`, or `threads.h` was found. The signed-overflow exception is F1; allocation/output exceptions are above.
- **2a:** The actual article passes; the supplied 2,097-case differential agrees. Empty input, deep nesting, large text, entities, Unicode, encodings, comments, and CDATA were exercised. Additional namespace cases expose F2.
- **2b:** The supplied real report matches Python in figures and parsed saved JSON. An ordinary false verdict rejects. The actual producer’s infinity/null path was exercised and remains a failing verdict.
- **2c:** Every named original fixture passed on this host; its individual name and result are in the [check record](build-review/review-evidence.txt). Shell syntax is POSIX-compatible; the tools still depend on external Linux utilities. Missing coverage included the findings above, allocation failures, and buffered-write failures.
- **2d:** Quoting, `set -e` use, bounded port discovery, current Python server-banner parsing, `-E -s` for sibling imports, and `-I -u` for the server are sound on inspected paths. Explicit kills use captured child PIDs; no name/pattern kill occurs.
- **2e:** The memory-view repair is sound. Actual Node execution of the agreement generator passed **46 cases and 11,365 values**. Memory grew and detached the old view. Binary inspection confirms data starts at address **1,048,576**, above the stack; peak use **285,616 bytes** and the overflow trap were reproduced.
- **2f:** All **24 source hashes** passed. Rebuilding reproduced the module after normalizing its single commit string—exactly seven differing bytes—and reproduced native values apart from that description. GCC/Clang values agree, NOTICE reproduces exactly, and the `tw_exact.c` casts compile cleanly.
- **2g:** All **11 CTests passed**. Every added allocation stage was failure-injected: `TOYLC_ENOMEM`, unchanged caller state, and balanced frees were confirmed. The nine-number drift was reproduced and isolated to nested `hypot` rounding in the magnetic-field norm, not allocation or shifted normalization.
- **3:** No Python program remains committed under `dev/`. The review record preserves the pending-review scope. Standalone checker I/O and private parser structures are appropriate; public-library ABI, opaque-public-context, basin-closure, and integration-backend requirements do not directly apply to these CLI parsers.

The integrated proposed tool tests pass. Applying the toy source fixes requires regenerating the module, native assets, and provenance with `build.sh`.

**Not checked**

- Actual Chrome execution, smoke controls, rendering, and the full preview build: Chrome was excluded, and the scratch package omits the site builder and its external inputs. The supplied Chrome evidence was read, not independently reproduced.
- Native MSVC, icx, macOS, BSD, or Windows execution; MinGW checks were cross-compilation only. A trivial 32-bit executable was blocked by the environment.
- LeakSanitizer: host tracing restrictions prevented it. Allocation lifetimes were instead explicitly tracked during failure injection; ASan/UBSan ran.
- Independent scientific validation, public-release history, and the draft’s personal assertion “I checked all assumptions, proofs, results, text, and values”: the package does not establish those claims, and no network was used.
- Universal Python equivalence beyond the tested corpus and stated patch scope remains unproven.

No processes remain running.