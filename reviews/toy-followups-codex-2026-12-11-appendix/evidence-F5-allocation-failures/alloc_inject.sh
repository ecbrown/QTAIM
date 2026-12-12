#!/bin/sh
# alloc_inject.sh CHECKER_SOURCE SERVER_LOG CONSOLE_LOG: runs the checker with each of its allocations failing in turn, every
# realloc moving its block, under AddressSanitizer and UndefinedBehaviorSanitizer. Each run must end with status 1, without PASS,
# without a leak and without a sanitizer report. The harness is beside this script. Ends with 0 when every run went so.
set -u
SRC=$1
LOG=$2
CON=$3
HERE=$(dirname -- "$0")
D=$(mktemp -d "${TMPDIR:-/tmp}/alloc-inject.XXXXXX")
trap 'rm -rf "$D"' EXIT
cc -std=c17 -g -O1 -fsanitize=address,undefined -fno-sanitize-recover=undefined -Wall -Wextra -Wpedantic -Werror \
    -DCHECKER_SOURCE="\"$SRC\"" "$HERE/alloc_harness.c" -o "$D/h" || exit 2
export ASAN_OPTIONS=detect_leaks=0
MOVE_REALLOC=1 "$D/h" "$LOG" "$D/r.json" "$CON" 'Browser 1' > "$D/base.out" 2> "$D/base.err"
base_status=$?
calls=$(sed -n 's/^CALLS \([0-9]*\) STATUS.*/\1/p' "$D/base.err")
echo "unfailed run: status $base_status, $calls allocations, last line: $(tail -1 "$D/base.out")"
bad=0
n=1
while [ "$n" -le "$calls" ]; do
    FAIL_ALLOC=$n MOVE_REALLOC=1 "$D/h" "$LOG" "$D/r.json" "$CON" 'Browser 1' > "$D/o.out" 2> "$D/o.err"
    status=$?
    if [ "$status" -ne 1 ] || grep -q '^PASS' "$D/o.out" || grep -q 'LEAK\|Sanitizer\|runtime error' "$D/o.err"; then
        echo "allocation $n: status $status; $(grep -c '^PASS' "$D/o.out") PASS; $(grep -c 'LEAK' "$D/o.err") leaks; $(grep -c 'Sanitizer\|runtime error' "$D/o.err") sanitizer reports"
        bad=$((bad + 1))
    fi
    n=$((n + 1))
done
echo "each of the allocations 1 to $calls failing in turn: $bad runs went wrongly"
[ "$bad" -eq 0 ]
