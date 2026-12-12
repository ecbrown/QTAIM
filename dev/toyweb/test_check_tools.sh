#!/bin/sh
# test_check_tools.sh -- the three programs that check.sh runs (check_article.c, check_report.c, last_cpus.sh) against what
# each must accept and what each must reject, one case at a time. A case that goes the wrong way is named, and the
# script ends with 1. Needs a C compiler (CC, default cc; clang too, when there is one) and taskset; reads
# site/articles/research-toy-lchem.html; needs no browser and no build of the page.
# Usage: dev/toyweb/test_check_tools.sh
# SPDX-License-Identifier: MIT
set -u
LC_ALL=C
export LC_ALL
ROOT=$(cd -- "$(dirname -- "$0")/../.." && pwd)
TMP=$(mktemp -d "${TMPDIR:-/tmp}/toyweb-test.XXXXXX")
trap 'rm -rf "$TMP"' EXIT
FAILED=0

pass() { printf '   ok    %s\n' "$1"; }
fail() { printf '   FAIL  %s\n' "$1"; FAILED=$((FAILED + 1)); }

# accepts NAME COMMAND...: the command must end with status 0
accepts() {
    name=$1
    shift
    if "$@" > "$TMP/out" 2> "$TMP/err"; then pass "$name"; else fail "$name: rejected ($(head -c 200 "$TMP/err"))"; fi
}

# rejects NAME COMMAND...: the command must end with status 1 (a crash ends otherwise)
rejects() {
    name=$1
    shift
    "$@" > "$TMP/out" 2> "$TMP/err"
    status=$?
    if [ "$status" -eq 1 ]; then pass "$name"; else fail "$name: status $status, not 1"; fi
}

echo "the programs compile without a warning, at the project's flags"
UNDER_TEST=
for cc in "${CC:-cc}" clang; do
    command -v "$cc" > /dev/null 2>&1 || continue
    mkdir -p "$TMP/$cc"
    for tool in check_article check_report; do
        if "$cc" -std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -Werror=vla \
            "$ROOT/dev/toyweb/$tool.c" -o "$TMP/$cc/$tool" 2> "$TMP/err"; then
            pass "$tool, $cc"
        else
            fail "$tool, $cc: $(head -c 300 "$TMP/err")"
        fi
    done
    [ -n "$UNDER_TEST" ] || UNDER_TEST=$TMP/$cc
done
[ -n "$UNDER_TEST" ] && [ -x "$UNDER_TEST/check_article" ] && [ -x "$UNDER_TEST/check_report" ] || { echo "no program to test"; exit 1; }
ARTICLE_CHECK=$UNDER_TEST/check_article
REPORT_CHECK=$UNDER_TEST/check_report

echo "check_article: the page's article, and copies of it with one fault added after its last element"
ARTICLE=$ROOT/site/articles/research-toy-lchem.html
accepts "the article as it is" "$ARTICLE_CHECK" "$ARTICLE"
# with_added VERB NAME TEXT: a copy of the article with TEXT added at its end, inside the root element the check puts around it
with_added() {
    cp "$ARTICLE" "$TMP/article.html"
    printf '%s\n' "$3" >> "$TMP/article.html"
    "$1" "$2" "$ARTICLE_CHECK" "$TMP/article.html"
}
with_added rejects "an element left open" '<p>open'
with_added rejects "an end tag with no start tag" '</p>'
with_added rejects "an entity that XML does not define" '<p>&nbsp;</p>'
with_added rejects "an ampersand alone" '<p>a & b</p>'
with_added rejects "an attribute given twice" '<p class="a" class="b"></p>'
with_added rejects "an attribute value without quotes" '<p class=a></p>'
with_added rejects "a namespace prefix that is not declared" '<p><x:y/></p>'
with_added rejects "an exclamation mark" '<p>Done!</p>'
with_added rejects "mathvariant" '<math><mi mathvariant="bold">x</mi></math>'
with_added rejects "a backtick outside code" '<p>the `name` of it</p>'
with_added rejects "a color that is not #rrggbb or none" '<svg><rect fill="red"/></svg>'
with_added rejects "a color of three digits" '<svg><rect stroke="#fff"/></svg>'
with_added accepts "a backtick inside code" '<p><code>`name`</code></p>'
with_added accepts "the colors #rrggbb and none" '<svg><rect fill="#00ff7f" stroke="none"/></svg>'
with_added accepts "a namespace prefix that is declared" '<p xmlns:x="u"><x:y x:z="1"/></p>'
cp "$ARTICLE" "$TMP/article.html"
printf '<p>a\377b</p>\n' >> "$TMP/article.html"
rejects "a byte that is not UTF-8" "$ARTICLE_CHECK" "$TMP/article.html"

echo "check_report: the page's report as the local server logs it"
LOG=$TMP/server.log
CONSOLE=$TMP/console.log
: > "$CONSOLE"
GOOD='{"pass":true,"cases":2,"values":10,"failed":[],"maxRel":1e-15,"maxAbs":0,"stackSize":1048576,"stackPeak":400000,"stackPeakCase":"a%20case","dataAbove":true,"overflowTrapped":true,"libm":[["log",1,160,2],["exp",0,160,0]],"milliseconds":1500,"errors":[],"smoked":3}'
# log_of REPORT: a log of the server with one request, the page's report
log_of() {
    printf '127.0.0.1 - - [11/Dec/2026 18:43:21] "GET /research-toy-lchem/selftest-report?%s HTTP/1.1" 404 -\n' "$1" > "$LOG"
}
report_with() { # VERB NAME REPORT
    log_of "$3"
    "$1" "$2" "$REPORT_CHECK" "$LOG" "$TMP/selftest.json" "$CONSOLE" "Browser 1"
}
report_with accepts "a report that passes" "$GOOD"
if grep -q '^ "browser": "Browser 1"$' "$TMP/selftest.json" && grep -q '^ "stackPeakCase": "a case",$' "$TMP/selftest.json"; then
    pass "its result is written with the browser added"
else
    fail "its result is not written as it should be"
fi
report_with rejects "a report whose verdict is fail" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass":false/')"
report_with rejects "a report without its count of values" "$(printf '%s' "$GOOD" | sed 's/"values":10,//')"
report_with rejects "a report without its verdict" "$(printf '%s' "$GOOD" | sed 's/"pass":true,//')"
report_with rejects "a report with a verdict that is not true or false" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass":1/')"
report_with rejects "a report with a malformed entry of the math library" "$(printf '%s' "$GOOD" | sed 's/\["log",1,160,2\]/["log",1,160]/')"
report_with rejects "a report that is not JSON" 'not-json'
report_with rejects "a report that stops short" "$(printf '%s' "$GOOD" | sed 's/,"smoked":3}$//')"
report_with rejects "a report with something after it" "${GOOD}x"
log_of "$GOOD"
rejects "a good report whose result file cannot be written" "$REPORT_CHECK" "$LOG" "$TMP/no-such-folder/selftest.json" "$CONSOLE" "Browser 1"
printf '127.0.0.1 - - [11/Dec/2026 18:43:21] "GET /research-toy-lchem/index.html HTTP/1.1" 200 -\n' > "$LOG"
rejects "a log with no report" "$REPORT_CHECK" "$LOG" "$TMP/selftest.json" "$CONSOLE" "Browser 1"
rejects "no log" "$REPORT_CHECK" "$TMP/no-such-log" "$TMP/selftest.json" "$CONSOLE" "Browser 1"

echo "last_cpus.sh: the last two processors that may be used"
if taskset -c 0-3 true 2> /dev/null; then
    cpus() { # LIST EXPECTED
        got=$(taskset -c "$1" "$ROOT/dev/toyweb/last_cpus.sh" 2>&1)
        if [ "$got" = "$2" ]; then pass "from $1: $2"; else fail "from $1: got '$got', not '$2'"; fi
    }
    cpus 0-3 2,3
    cpus 0 0
    cpus 1,3 1,3
    cpus 0,2-3 2,3
    cpus 0-1,3 1,3
else
    echo "   skipped: processors 0 to 3 are not all allowed here"
fi

if [ "$FAILED" -eq 0 ]; then
    echo "every case went the way it should"
else
    echo "$FAILED case(s) went the wrong way"
    exit 1
fi
