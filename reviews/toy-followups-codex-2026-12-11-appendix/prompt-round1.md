Code review of a branch of the libqtaim repository, in a scratch copy: the toy page's follow-ups

You are the final code reviewer. The tree in this directory is a scratch copy. It holds only the paths under review (AGENTS.md,
CONVENTIONS.md, dev/, site/articles/, site/assets/research-toy-lchem/ and one review record), in two commits: HEAD~1 is the branch before the
follow-ups (merge-item0 at 4a17292) and HEAD is the branch tip. `git diff HEAD~1 HEAD` is the work under review; evidence/followups.diff is
the same without the two generated assets (390 kB each). evidence/README.txt says what else is there. You may build and run anything here
(the directory is writable); put build outputs in a new directory build-review/, do not edit tracked files, and give every fix as a patch
in your answer. Do not use the network.

Read AGENTS.md first. Its rules bind the code. The ones that matter here: "The C library: rules for code as it arrives" (C17; no
variable-length arrays; no _Complex; no threads.h; reentrant, with no mutable global or file-scope state; portable across gcc, clang, icx
and MSVC and across the major systems; no warnings at -Wall -Wextra -Wpedantic -Werror; honest output, never forced, smoothed or filled
in); "What QTAIM is" > "Languages" (committed general-purpose code is ISO C17 and Wolfram Language 15 only; shell scripts and CMake files
are outside the rule; no Python is committed under dev/); "Writing" (American English, plain prose); "Ground rules" (kill only processes
you started, by their PID). The C programs under review are development tools in dev/toyweb, not the library: apply those rules to them
where they can apply, and say where you think a rule does not apply.

What the follow-ups are. check.sh in dev/toyweb is the toy page's check script. Before them it embedded two Python programs (the rules of
the article, and the reading of the page's report from the log of a local web server) and two one-line Python calls. They were ported to
check_article.c, check_report.c and last_cpus.sh, with a test script (test_check_tools.sh). The instruction for the port was: "Port each to
C17, Wolfram Language 15 or plain POSIX shell, keeping exactly what it checks, so no Python remains committed under dev/." The page was
also re-pinned to the toy source in dev/toylc (PROVENANCE.txt, build.sh, tw_exact.c, tw_native.c, the generated assets), page-check.js
makes its view of the module's stack memory anew in each case (the toy now allocates, so the memory can grow), the article and a review
record were edited, and a post draft (dev/toynb/ToyPost.wl) got one sentence.

What to review, in this order.

1. dev/toyweb/check_article.c and dev/toyweb/check_report.c, against the C rules above: memory safety and arithmetic (indexes, lengths,
   size_t, realloc and the pointers or indexes kept across it, snprintf truncation, strtod, casts to int), undefined behavior, leaks on
   every path, warnings (build with gcc and clang at -Wall -Wextra -Wpedantic -Wshadow -Werror, and with -fsanitize=address,undefined),
   reentrancy, portability.

2. What each check claims to verify, and whether it does. List each claim (comments, messages, the header of check.sh, the names of the
   cases in test_check_tools.sh, the messages of `git log`) and test it, by running the program wherever you can.
   a. "the article parses as XML and keeps the site's rules" (check.sh step 2; check_article against site/articles/research-toy-lchem.html
      and against broken variants of it). The original: evidence/original-python/orig_article.py. Compare the verdicts of the two on many
      inputs; evidence/differential/diff_article.py is the harness the author used (python3 -I diff_article.py <binary> <orig> <work dir>
      site/articles/*.html), and you may write better ones. Look for an input that one accepts and the other rejects, including inputs that
      were not tried: namespaces, entities, characters, attributes, comments, CDATA, processing instructions, encodings, huge or empty files.
   b. "the page's report is read from the server's log, written with the browser added, and the check ends with 1 unless the page's verdict
      is pass" (the end of check.sh step 3; check_report against evidence/real-run and against damaged reports). The original:
      evidence/original-python/orig_report.py (harness: evidence/differential/diff_report.py). The port is stricter than the original on a
      malformed report (a flag that is a number, an entry of the table of the math library that is not [name, number, number, number]); the
      page writes true and false and, for that table, a name and three numbers, but writes null for an infinite relative difference (a failing
      run). Is the port's handling acceptable as "keeping exactly what it checks"? Say how you read the instruction, and what in the code
      follows from your reading. Can any report that the page can write make the port give a wrong verdict?
   c. test_check_tools.sh: does each case test what its name says? Is a rule that the programs enforce untested? Is it correct POSIX sh?
   d. check.sh and last_cpus.sh: logic, quoting, set -e, the wait loops, the cleanup trap, every PID that is killed, the port read from
      the server's first line, python3 -E -s for build_site.py and -I -u for the server. You cannot run the Chrome part; read it. Can the
      script hang, kill a process that it did not start, or report PASS when the page did not run?
   e. page-check.js (the change is in the diff): is every place that holds a typed-array view over ex.memory.buffer across a call into the
      module handled? Is the stack really the first `size` bytes?
   f. The re-pin: sha256sum -c over the 24 lines of PROVENANCE.txt (from the repository root, as the file lists paths); NOTICE.txt and
      PROVENANCE.txt against build.sh and tw_native.c; the comments of build.sh; tw_exact.c (a declaration with a const element type and a
      cast on each initializer replaced one that GCC refused at -Wpedantic). If the toolchain is present (clang with wasm32-wasip1, wasm-ld, a
      wasi sysroot, gcc), you may run dev/toyweb/build.sh into build-review/ (usage: dev/toyweb/build.sh <output folder>, set TOYWEB_BUILD to
      a folder in build-review/): it should reproduce the committed module and native values byte for byte except where it says otherwise
      (the module embeds the toy's commit, which is taken from git, and the scratch copy has no such history for dev/toylc: say what you
      find, and do not count the commit string as a defect).
   g. The toy's source change from commit 5004a72 to the tip (evidence/codex-package/): for each added allocation, is there a free on every
      path, and a failed allocation reported as TOYLC_ENOMEM with the caller's state unchanged? The new guards against non-finite and
      out-of-range inputs: correct, complete, with the right error codes, and no input that was valid and is now refused without cause? Build
      dev/toylc with cmake in build-review/ (see dev/toylc/CMakeLists.txt) and run ctest.

3. Anything else in the diff that breaks a rule of AGENTS.md, or states what is not so (a comment, a message, a record).

How to answer. The first line, exactly: `VERDICT: PASS` or `VERDICT: CHANGES REQUIRED` (PASS only if you find no HIGH or MEDIUM finding).
Then the findings, numbered F1, F2, ... by severity (HIGH: a wrong verdict or result, memory-unsafe code, or a breach of a rule that changes
what is committed; MEDIUM: a defect that can give a wrong result or a hang under plausible use, or a breach of a rule; LOW: minor). Each has:
the file and line; the exact text it concerns, quoted; what is wrong and for which input or path; how you know (the command you ran and its
output, or "by reading"); and the fix as a patch. Report no finding about style or taste that AGENTS.md does not ask for. Then "Checked and
found sound", one line for each of 1, 2a to 2g and 3, and "Not checked", with the reason. American English; no emojis.
