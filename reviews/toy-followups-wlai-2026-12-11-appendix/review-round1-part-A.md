# Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5-mini, review server)
Run 2026-12-11T22:13:31 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 84 s.
Inlined files and SHA-256:
```
./prompt.md  2d5bb7688a059d7f40dba58e005b34c9057e2187c58d7f36c5a24645bd092267
./check.sh.diff  0d842ea8379f7d4c1a0fa3e1b111fe4e19d7e777cf34b884b6a22b155c6dd896
./last_cpus.sh.txt  60efd0c889ebfda6dc013e51847aa49e79b9968fb1ace7f76c1ee8996f0cb79b
./check.sh.txt  329b263b4009f05ea5995eda3ea635ec6bb44390fc59ab8e5613fcfb51c9459a
./test_check_tools.sh.txt  43b0bbe339880be8cb316c52e6fbe079e51fb3bc65edca38b965bbcbe36756fe
./AGENTS.md  eab9227a5928132e536f831b70a471da747adc523882eca306132c03b18b6bdc
./results.txt  b1d422102452342caf24f74c7505821961d7548a89892800d4b53be39ea9b27d
./check_report.c  5fe8a9dab784147883a665ab31021972ca8fac218cd545f1f18211a3b81c1f28
./check_article.c  dff05a2829e9a38e4cb6abc162fde68fe6fe3bf4086f3e29cb933c17141fe968
```


VERDICT: CHANGES REQUIRED

F1. [HIGH] check_report.c: the port rejects reports that the original Python accepted
- Exact text concerned (from check_report.c):
  "if ((want == K_NUMBER && t == J_NUMBER && usable(j, m)) || (want == K_STRING && t == J_STRING) || (want == K_ARRAY && t == J_ARRAY) || (want == K_BOOL && (t == J_TRUE || t == J_FALSE)))"
- What is wrong, and for which input or path:
  The C port's strict test for K_BOOL accepts only J_TRUE or J_FALSE and rejects numeric JSON values (J_NUMBER) used as truthy/falsey, whereas the original Python code treated numeric values like 1 and 0 as truthy/falsey when it evaluated r["pass"], r["dataAbove"], etc. The result (results.txt) shows this concrete mismatch: many cases where the original Python PASSed a report with numeric booleans (or otherwise permissive typing) but the C port rejects them with "the page's report lacks the field %s, or it is of the wrong kind" (see results.txt: "DIFF wrong kind pass=1 original PASS port reject: the page's report lacks the field pass, or it is of the wrong kind"). AGENTS.md requires a port to "keep exactly what it checks"; this change of semantics can make the checking tool produce wrong (stricter) verdicts compared to the original.
- Smallest change that fixes it:
  Adjust the field() check so that when want == K_BOOL it accepts J_TRUE, J_FALSE or J_NUMBER (with usable() true), and treat a numeric value 0 as false and any other usable number as true. Concretely, replace the K_BOOL clause with logic that allows J_NUMBER and records the kind accordingly; keep j->missing semantics unchanged. Also ensure other places that rely on the boolean result (data_above, overflow_trapped, pass) interpret numeric values consistently (0 => false, otherwise => true). This minimal change restores parity with the Python behaviour that treated numeric values as truthy/falsey.

F2. [MEDIUM] check_report.c: libm-entry and other array/typing checks are stricter than the Python port
- Exact text concerned (from check_report.c and results.txt):
  - In check_report.c:
    "static int libm_entry_ok(const json *j, size_t x)
    {
        size_t e = j->nodes[x].first;
        if (j->nodes[x].type != J_ARRAY) return 0;
        for (size_t k = 0; k < 4; ++k, e = j->nodes[e].next) {
            if (!e) return 0;
            if (k == 0 ? j->nodes[e].type != J_STRING : (j->nodes[e].type != J_NUMBER || !usable(j, e))) return 0;
        }
        return e == 0;
    }"
  - From results.txt (illustrative lines):
    "DIFF wrong kind libm=[[1, 2, 3, 4]] original PASS                                                         port reject: the page's report has a malformed entry for the math library"
- What is wrong, and for which input or path:
  The C code demands the math-library entries be exactly an array of four items where the first is a JSON string and the next three are usable JSON numbers. The Python original is more permissive in practice (e.g. treating numeric-like types more flexibly), and the differential test shows many cases (results.txt: 37 of 1554) where the port rejects reports the original accepted because of stricter validation of libm entries or other field types. This again violates the "keeping exactly what it checks" requirement for a ported tool.
- Smallest change that fixes it:
  Relax libm_entry_ok to be tolerant in the same way as the Python original: accept J_NUMBER that is usable for numeric slots (as already done) but also accept numeric-like JSON strings if the original code did so, or otherwise reproduce exactly the original semantics (the simplest route is to allow J_NUMBER in the boolean checks and ensure libm entries accept usable numbers and strings precisely as Python did). At minimum, add unit tests exercising the same malformed-but-accepted cases and update libm_entry_ok to pass those cases.

F3. [MEDIUM] check_report.c: the log-search is slightly brittle compared with the Python regex
- Exact text concerned (from check_report.c):
  "/* The first text in the log that follows "selftest-report?", runs on without a space, and is followed by " HTTP". */
  static int find_report(const char *log, size_t n, size_t *start, size_t *len)
  {
      static const char key[] = "selftest-report?";
      size_t klen = sizeof key - 1;
      for (size_t i = 0; i + klen < n; ++i) {
          size_t e;
          if (memcmp(log + i, key, klen) != 0) continue;
          for (e = i + klen; e < n && !strchr(" \t\n\r\f\v", log[e]); ++e) {
          }
          if (e > i + klen && e + 5 <= n && memcmp(log + e, " HTTP", 5) == 0) {
              *start = i + klen;
              *len = e - (i + klen);
              return 1;
          }
      }
      return 0;
  }"
- What is wrong, and for which input or path:
  The function requires that the non-space run after "selftest-report?" be followed immediately by the exact substring " HTTP" at position e. The Python regex used by the original was 'selftest-report\?(\S+) HTTP' which is equivalent in common logs, but the C code's reliance on an exact 5-byte " HTTP" match could fail if the log formatting differs slightly (e.g. different spacing or additional punctuation between the report and the HTTP token). This is not observed in the provided tests, but it is a brittle assumption about log formatting and could lead to a missed report.
- Smallest change that fixes it:
  Make find_report match the Python behavior more robustly: after the non-space run, skip optional contiguous characters until you encounter " HTTP" (or use a small state machine to match the pattern the Python regex targets), or accept any continuation that contains " HTTP" within a small lookahead window. This keeps behaviour equivalent to the Python regex.

Checked and found sound
- A1. check_article.c: I read the UTF-8 and XML/token logic (check_characters, decode, reference, start_tag, document, backticks_outside_code, color_ok) and found that the implementation enforces the same concrete checks the Python block performed (it wraps the article in "<root>...</root>", checks UTF-8 and XML well-formedness, forbids "!" and "mathvariant" and stray backticks outside exactly <code>...</code>, and validates fill/stroke values). The functions implementing these checks correspond to the Python operations and the project's stated guardrails, and the code takes care to check namespaces and duplicate attributes by expanded name.
- A2. Memory safety and arithmetic: I inspected check_article.c and check_report.c for obvious out-of-bounds uses and unsafe casts. Both parsers validate UTF-8 before using the UTF-8 decode() helper; realloc growth patterns use size doubles, and nodes/pools are reallocated before pointers into them are written. The JSON parser uses a pool and grows it with realloc before adding nodes. I saw no immediate use-after-free; most error paths free their temporaries before returning. (I did not run sanitizers here.)
- A3. check_report.c vs Python: I read the C output formatting (emit, put_json_string) and the final printed lines; they aim to reproduce the Python printed figures and the json.dump(indent=1) style. However the JSON-type strictness (booleans vs numbers and some array element checks) is stricter in the C port; results.txt confirms 37 cases where the port rejects reports the Python accepted. That is a behavioral change and therefore not acceptable under the "keeping exactly what it checks" rule.
- A4. test_check_tools.sh: I read the script and its cases. Each test name matches the behaviour it exercises, and the script carefully builds both C compilers, compiles with the project's flags, and tests accept/reject cases. The script uses POSIX sh constructs correctly (mktemp -d, trap, quoting) and checks exit status values explicitly; I found no syntactic portability problems in the file as inlined.
- A5. check.sh: I read the edited check.sh. The compiled check_article/check_report build invocation is correct; the local server start and the code that reads its port from server.out are reasonable (it loops for up to 100 tries and fails if no port). The cleanup trap kills only PIDs it started (SERVER and BROWSER variables set from $!), and the script uses set -euo pipefail so failures propagate. The change from python-based checks to compiled checks is coherent.

Not checkable here
- I could not run the programs, so I cannot re-confirm the runtime failures reported in results.txt, nor can I verify whether my suggested fixes produce exact parity without executing the test suite. The following specifically require actual execution:
  - Reproducing the 37 differential cases (results.txt) to see precise input forms that the C port rejects but Python accepted, and to verify minimal code changes that restore exact parity.
  - Running the project's full test_check_tools.sh and check.sh in the target environments (gcc/clang versions, platform variations) to ensure no compiler warnings or runtime sanitiser issues.
  - Verifying that the proposed relaxations for K_BOOL and libm entries exactly match the Python semantics in every edge case (this needs tests to be run).