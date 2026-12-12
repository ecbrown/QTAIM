#!/bin/sh
# test_check_tools.sh -- the three programs that check.sh runs (check_article.c, check_report.c, last_cpus.sh) against what
# each must accept and what each must reject, one case at a time. A case that goes the wrong way is named, and the
# script ends with 1. Needs a C compiler (CC, default cc; clang too, when there is one), libexpat and its header for
# check_article (EXPAT_CFLAGS and EXPAT_LIBS, default -lexpat, say where they are) and taskset; reads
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

# says NAME PATTERN FILE: the file must hold the pattern (a line of the last command's output, or of a file it wrote)
says() {
    if grep -q -e "$2" "$3"; then pass "$1"; else fail "$1: '$2' is not in $(basename "$3")"; fi
}

echo "the programs compile without a warning, at the project's flags"
UNDER_TEST=
for cc in "${CC:-cc}" clang; do
    command -v "$cc" > /dev/null 2>&1 || continue
    mkdir -p "$TMP/$cc"
    # shellcheck disable=SC2086 # the settings of Expat are words
    if "$cc" -std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -Werror=vla ${EXPAT_CFLAGS:-} \
        "$ROOT/dev/toyweb/check_article.c" -o "$TMP/$cc/check_article" ${EXPAT_LIBS:--lexpat} 2> "$TMP/err"; then
        pass "check_article, $cc"
    else
        fail "check_article, $cc: $(head -c 300 "$TMP/err")"
    fi
    if "$cc" -std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -Werror=vla \
        "$ROOT/dev/toyweb/check_report.c" -o "$TMP/$cc/check_report" 2> "$TMP/err"; then
        pass "check_report, $cc"
    else
        fail "check_report, $cc: $(head -c 300 "$TMP/err")"
    fi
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
# the cases in which the first version of this program, which read XML by itself, gave another verdict than ElementTree
with_added rejects "one namespace written two ways, for one attribute twice" '<p xmlns:a="urn:x" xmlns:b="urn:&#120;" a:x="1" b:x="2"/>'
with_added rejects "the default namespace bound to the XML namespace" '<p xmlns="http://www.w3.org/XML/1998/namespace"/>'
with_added accepts "the prefix xml bound to its namespace, written with a character reference" \
    '<p xmlns:xml="http://www.w3.org/XML/1998/namespac&#101;" xml:lang="en"/>'
with_added rejects "a processing instruction whose target has a colon" '<?a:b?>'
ATTRIBUTES=$(i=0; while [ "$i" -lt 257 ]; do printf ' a%d=""' "$i"; i=$((i + 1)); done)
with_added accepts "an element with 257 attributes" "<p$ATTRIBUTES/>"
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
report_with accepts "a report without the count of controls moved" "$(printf '%s' "$GOOD" | sed 's/,"smoked":3}$/}/')"
report_with rejects "a report whose verdict is fail" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass":false/')"
report_with rejects "a report without its count of values" "$(printf '%s' "$GOOD" | sed 's/"values":10,//')"
report_with rejects "a report without its verdict" "$(printf '%s' "$GOOD" | sed 's/"pass":true,//')"
report_with rejects "a report with a verdict that is not true or false" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass":1/')"
report_with rejects "a report with a malformed entry of the math library" "$(printf '%s' "$GOOD" | sed 's/\["log",1,160,2\]/["log",1,160]/')"
report_with rejects "a report that is not JSON" 'not-json'
report_with rejects "a report that stops short" "$(printf '%s' "$GOOD" | sed 's/,"smoked":3}$//')"
report_with rejects "a report with something after it" "${GOOD}x"
# what the Python's json.loads did with these, and what this program must do
report_with rejects "a verdict given twice, the last one fail" "$(printf '%s' "$GOOD" | sed 's/}$/,"pass":false}/')"
report_with accepts "a verdict given twice, the last one pass" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass":false/; s/}$/,"pass":true}/')"
report_with rejects "a verdict whose name has a NUL after pass" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass\\u0000x":true/')"
report_with rejects "a NUL byte and more text after the report" "${GOOD}%00garbage"
report_with rejects "a count of controls moved that is null" "$(printf '%s' "$GOOD" | sed 's/"smoked":3/"smoked":null/')"
report_with rejects "a count of controls moved that is a string" "$(printf '%s' "$GOOD" | sed 's/"smoked":3/"smoked":"oops"/')"
ZEROS=$(i=0; while [ "$i" -lt 70 ]; do printf 0; i=$((i + 1)); done)
report_with accepts "a count of values written with 70 zeros before its exponent" "$(printf '%s' "$GOOD" | sed "s/\"values\":10,/\"values\":1.${ZEROS}e4,/")"
says "its whole number is read, not its first 63 characters" ' 10000 values in 2 cases' "$TMP/out"
report_with accepts "a relative difference of 1e20, which is no count" "$(printf '%s' "$GOOD" | sed 's/"maxRel":1e-15/"maxRel":1e20/')"
says "it is printed as it is" 'relative difference 1e+20,' "$TMP/out"
# a failing run: a scale of 0 and values that differ make the page's compare() give an infinite relative difference, and JSON null
report_with rejects "a failing report whose relative difference is null" "$(printf '%s' "$GOOD" | sed 's/"maxRel":1e-15/"maxRel":null/; s/"pass":true/"pass":false/')"
says "it prints that difference as infinite" 'relative difference inf,' "$TMP/out"
says "it saves the report with its null" '^ "maxRel": null,$' "$TMP/selftest.json"
report_with rejects "a report that passes with a relative difference that is null" "$(printf '%s' "$GOOD" | sed 's/"maxRel":1e-15/"maxRel":null/')"
report_with rejects "a report whose count of values is null" "$(printf '%s' "$GOOD" | sed 's/"values":10/"values":null/')"
log_of "$GOOD"
rejects "a good report whose result file cannot be opened" "$REPORT_CHECK" "$LOG" "$TMP/no-such-folder/selftest.json" "$CONSOLE" "Browser 1"
if [ -w /dev/full ]; then
    # a result of exactly 4097 bytes: the first 4096 go out when the buffer is full (and fail), and the last byte at the close
    # (the first version of this program called that a success, because only the close was looked at)
    xs() { i=0; while [ "$i" -lt "$1" ]; do printf x; i=$((i + 1)); done; }
    log_of "$(printf '%s' "$GOOD" | sed "s/\"failed\":\[\]/\"failed\":[\"$(xs 1)\"]/")"
    "$REPORT_CHECK" "$LOG" "$TMP/size.json" "$CONSOLE" "Browser 1" > /dev/null 2>&1
    LENGTH=$((4097 - $(wc -c < "$TMP/size.json") + 1))
    log_of "$(printf '%s' "$GOOD" | sed "s/\"failed\":\[\]/\"failed\":[\"$(xs "$LENGTH")\"]/")"
    "$REPORT_CHECK" "$LOG" "$TMP/size.json" "$CONSOLE" "Browser 1" > /dev/null 2>&1
    [ "$(wc -c < "$TMP/size.json")" -eq 4097 ] || fail "the result that was to have 4097 bytes has $(wc -c < "$TMP/size.json")"
    rejects "a good report whose result of 4097 bytes cannot be written in full" "$REPORT_CHECK" "$LOG" /dev/full "$CONSOLE" "Browser 1"
else
    echo "   skipped: there is no /dev/full to write a result to"
fi
log_of "$GOOD"
rejects "a good report with no console log to read" "$REPORT_CHECK" "$LOG" "$TMP/selftest.json" "$TMP/no-such-console" "Browser 1"
printf '127.0.0.1 - - [11/Dec/2026 18:43:21] "GET /research-toy-lchem/index.html HTTP/1.1" 200 -\n' > "$LOG"
rejects "a log with no report" "$REPORT_CHECK" "$LOG" "$TMP/selftest.json" "$CONSOLE" "Browser 1"
rejects "no log" "$REPORT_CHECK" "$TMP/no-such-log" "$TMP/selftest.json" "$CONSOLE" "Browser 1"

echo "last_cpus.sh: the last two processors that may be used"
# taskset accepts a list when it names one processor that is allowed, so each of the four is asked for alone
if taskset -c 0 true 2> /dev/null && taskset -c 1 true 2> /dev/null && taskset -c 2 true 2> /dev/null && taskset -c 3 true 2> /dev/null; then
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
    echo "   skipped: processors 0 to 3 are not each allowed here"
fi

if [ "$FAILED" -eq 0 ]; then
    echo "every case went the way it should"
else
    echo "$FAILED case(s) went the wrong way"
    exit 1
fi
