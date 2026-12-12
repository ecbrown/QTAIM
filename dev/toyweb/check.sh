#!/usr/bin/env bash
# check.sh -- the toy page's checks:
#   1. a fresh build gives the committed WebAssembly module byte for byte, and the committed native values;
#   2. the article parses as XML and keeps the site's rules (check_article.c);
#   3. the preview page, served from this machine, runs in headless Chrome with a throwaway profile: every section
#      computes, then the page recomputes the native values and compares (its agreement check), measures its stack and
#      provokes an overflow, and reports back to the local server (check_report.c reads the report). With "smoke", every
#      control of the page is first moved through its ends.
# Needs what build.sh needs, a site.local.json (see site.local.example.json), the research code that the preview build
# reads (RFWB, default ~/src/rfwb), Chrome or Chromium, a C compiler for the two checking programs, and libexpat with its
# header for the first of them, check_article.c. The compiler finds them on its own paths (it is given -lexpat); where
# they are elsewhere (Homebrew, vcpkg, a prefix), set EXPAT_CFLAGS and EXPAT_LIBS, for example
#   EXPAT_CFLAGS="$(pkg-config --cflags expat)" EXPAT_LIBS="$(pkg-config --libs expat)" dev/toyweb/check.sh
# libexpat, with its header, is needed by this development check only: nothing in the library build uses it (see
# README.md). Python runs only tools/build_site.py and the standard library's local server: no Python is committed under
# dev/. Each run writes its logs and results into a folder of its own, build/toyweb-check.XXXXXX, which it names first
# and does not remove, so that two runs do not read each other's report; and it writes nothing else outside build/,
# preview/ and a temporary browser profile. Stops only the processes it starts, by their ids.
# Usage: dev/toyweb/check.sh [smoke]
# SPDX-License-Identifier: MIT
set -euo pipefail
export LC_ALL=C
ROOT=$(cd -- "$(dirname -- "$0")/../.." && pwd)
SLUG=research-toy-lchem
ASSETS=$ROOT/site/assets/$SLUG
mkdir -p "$ROOT/build"
WORK=$(mktemp -d "$ROOT/build/toyweb-check.XXXXXX")
BIN=$WORK/bin
RFWB=${RFWB:-$HOME/src/rfwb}
CHROME=${CHROME:-$(command -v google-chrome-stable || command -v chromium || true)}
[ -n "$CHROME" ] || { echo "   no Chrome or Chromium found: set CHROME" >&2; exit 1; }
CC_NATIVE=${CC_NATIVE:-gcc}
QUERY=selftest
[ "${1:-}" = smoke ] && QUERY="selftest&smoke"
# two processors of those allowed here, at low priority
CPUS=${TOYWEB_CPUS:-$("$ROOT/dev/toyweb/last_cpus.sh")}
LOW=(nice -n 10 taskset -c "$CPUS")
SERVER=
BROWSER=
PROFILE=
cleanup() {
    if [ -n "$BROWSER" ]; then kill "$BROWSER" 2>/dev/null || true; wait "$BROWSER" 2>/dev/null || true; fi
    if [ -n "$SERVER" ]; then kill "$SERVER" 2>/dev/null || true; fi
    if [ -n "$PROFILE" ]; then rm -rf "$PROFILE" || true; fi
}
trap cleanup EXIT
echo "   logs and results of this run: ${WORK#"$ROOT"/}"
mkdir -p "$BIN"
cd "$ROOT"
# shellcheck disable=SC2086 # the settings of Expat are words
"$CC_NATIVE" -std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror=vla ${EXPAT_CFLAGS:-} dev/toyweb/check_article.c \
    -o "$BIN/check_article" ${EXPAT_LIBS:--lexpat}
"$CC_NATIVE" -std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror=vla dev/toyweb/check_report.c -o "$BIN/check_report"
# the browser's version goes into the report: asked now, for a limited time, so that a browser that does not answer stops the check
CHROME_VERSION=$(timeout --kill-after=5 10 "$CHROME" --version) ||
    { echo "   $CHROME gave no version in 10 s" >&2; exit 1; }

echo "1. a fresh build against the committed assets"
TOYWEB_BUILD="$WORK/build" "${LOW[@]}" dev/toyweb/build.sh "$WORK/assets" > "$WORK/build.log"
cmp -s <(sed -n 's/.*base64: "\([^"]*\)".*/\1/p' "$ASSETS/toylc-wasm.js") \
       <(sed -n 's/.*base64: "\([^"]*\)".*/\1/p' "$WORK/assets/toylc-wasm.js") ||
    { echo "   the committed module differs from a fresh build: run dev/toyweb/build.sh" >&2; exit 1; }
cmp -s <(grep -v '^ info:' "$ASSETS/toylc-native.js") <(grep -v '^ info:' "$WORK/assets/toylc-native.js") ||
    { echo "   the committed native values differ from a fresh build: run dev/toyweb/build.sh" >&2; exit 1; }
tail -1 "$WORK/build.log" | sed 's/^/   /'

echo "2. the article"
"${LOW[@]}" "$BIN/check_article" "$ROOT/site/articles/$SLUG.html"

echo "3. the page in headless Chrome ($QUERY)"
# without -I: the tool imports the modules beside it, which isolated mode does not look for; -B: no bytecode files are written
"${LOW[@]}" python3 -B -E -s tools/build_site.py --rfwb "$RFWB" --preview > "$WORK/site.log" 2>&1 ||
    { tail -5 "$WORK/site.log" >&2; exit 1; }
tail -1 "$WORK/site.log" | sed 's/^/   /'
# port 0: the server takes a free one and says which in its first line (standard output; unbuffered with -u). Its
# log of requests goes to standard error, and the page's report is one of them.
"${LOW[@]}" python3 -B -I -u -m http.server 0 --bind 127.0.0.1 --directory "$ROOT/preview" \
    > "$WORK/server.out" 2> "$WORK/server.log" &
SERVER=$!
PORT=
TRIES=0
while [ -z "$PORT" ] && [ "$TRIES" -lt 100 ]; do
    kill -0 "$SERVER" 2>/dev/null || { echo "   the local server stopped: see $WORK/server.log" >&2; exit 1; }
    PORT=$(sed -n 's/^Serving HTTP on .* port \([0-9][0-9]*\) .*/\1/p' "$WORK/server.out")
    [ -n "$PORT" ] || sleep 0.2
    TRIES=$((TRIES + 1))
done
[ -n "$PORT" ] || { echo "   the local server gave no port: see $WORK/server.out" >&2; exit 1; }
curl -s -o /dev/null --retry 40 --retry-connrefused --retry-delay 1 "http://127.0.0.1:$PORT/$SLUG/index.html"
PROFILE=$(mktemp -d "${TMPDIR:-/tmp}/toyweb-chrome.XXXXXX")
# 1800 s at most; a browser that ignores the first signal is killed 5 s later, so that waiting for it ends
"${LOW[@]}" timeout --kill-after=5 1800 "$CHROME" --headless=new --user-data-dir="$PROFILE" --no-first-run \
    --no-default-browser-check --disable-extensions --disable-sync --disable-background-networking \
    --disable-component-update --window-size=1280,900 --enable-logging=stderr --log-level=0 \
    "http://127.0.0.1:$PORT/$SLUG/index.html?$QUERY&report" > "$WORK/chrome.out" 2> "$WORK/chrome.log" &
BROWSER=$!
STARTED=$SECONDS
until grep -q 'selftest-report?' "$WORK/server.log"; do
    kill -0 "$BROWSER" 2>/dev/null || break
    [ $((SECONDS - STARTED)) -lt 1800 ] || break
    sleep 1
done
echo "   the page took $((SECONDS - STARTED)) s on two processors"
kill "$BROWSER" 2>/dev/null || true
wait "$BROWSER" 2>/dev/null || true
BROWSER=
grep -E 'CONSOLE|Uncaught' "$WORK/chrome.log" > "$WORK/console.log" || true
"${LOW[@]}" "$BIN/check_report" "$WORK/server.log" "$WORK/selftest.json" "$WORK/console.log" "$CHROME_VERSION"
