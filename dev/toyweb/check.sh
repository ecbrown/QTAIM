#!/usr/bin/env bash
# check.sh -- the toy page's checks:
#   1. a fresh build gives the committed WebAssembly module byte for byte, and the committed native values;
#   2. the article parses as XML and keeps the site's rules;
#   3. the preview page, served from this machine, runs in headless Chrome with a throwaway profile: every section
#      computes, then the page recomputes the native values and compares (its agreement check), measures its stack and
#      provokes an overflow, and reports back to the local server. With "smoke", every control of the page is first
#      moved through its ends.
# Needs what build.sh needs, a site.local.json (see site.local.example.json), the research code that the preview build
# reads (RFWB, default ~/src/rfwb) and Chrome or Chromium. Writes nothing outside build/, preview/ and a temporary
# browser profile. Stops only the processes it starts, by their ids.
# Usage: dev/toyweb/check.sh [smoke]
# SPDX-License-Identifier: MIT
set -euo pipefail
export LC_ALL=C
ROOT=$(cd -- "$(dirname -- "$0")/../.." && pwd)
SLUG=research-toy-lchem
ASSETS=$ROOT/site/assets/$SLUG
WORK=$ROOT/build/toyweb-check
RFWB=${RFWB:-$HOME/src/rfwb}
CHROME=${CHROME:-$(command -v google-chrome-stable || command -v chromium)}
QUERY=selftest
[ "${1:-}" = smoke ] && QUERY="selftest&smoke"
# two processors of those allowed here, at low priority
CPUS=${TOYWEB_CPUS:-$(python3 -I -c 'import os; c = sorted(os.sched_getaffinity(0)); print(",".join(map(str, c[-2:])))')}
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
rm -rf "$WORK"
mkdir -p "$WORK"
cd "$ROOT"

echo "1. a fresh build against the committed assets"
TOYWEB_BUILD="$WORK/build" "${LOW[@]}" dev/toyweb/build.sh "$WORK/assets" > "$WORK/build.log"
cmp -s <(sed -n 's/.*base64: "\([^"]*\)".*/\1/p' "$ASSETS/toylc-wasm.js") \
       <(sed -n 's/.*base64: "\([^"]*\)".*/\1/p' "$WORK/assets/toylc-wasm.js") ||
    { echo "   the committed module differs from a fresh build: run dev/toyweb/build.sh" >&2; exit 1; }
cmp -s <(grep -v '^ info:' "$ASSETS/toylc-native.js") <(grep -v '^ info:' "$WORK/assets/toylc-native.js") ||
    { echo "   the committed native values differ from a fresh build: run dev/toyweb/build.sh" >&2; exit 1; }
tail -1 "$WORK/build.log" | sed 's/^/   /'

echo "2. the article"
"${LOW[@]}" python3 -I - "$ROOT/site/articles/$SLUG.html" <<'PY'
import re, sys, xml.etree.ElementTree as ET
s = open(sys.argv[1], encoding="utf-8").read()
ET.fromstring("<root>" + s + "</root>")
bad = [w for w, n in (("an exclamation mark", s.count("!")), ("mathvariant", s.count("mathvariant")),
                      ("a backtick outside code", re.sub(r"<code>.*?</code>", "", s, flags=re.S).count("`"))) if n]
bad += ["a colour other than #rrggbb: " + c for c in re.findall(r'(?:fill|stroke)="([^"]*)"', s)
        if not re.fullmatch(r"#[0-9a-fA-F]{6}|none", c)]
if bad:
    sys.exit("   the article has " + "; ".join(bad))
print("   parses as XML; no exclamation marks, mathvariant or stray backticks; colours #rrggbb")
PY

echo "3. the page in headless Chrome ($QUERY)"
"${LOW[@]}" python3 -I tools/build_site.py --rfwb "$RFWB" --preview > "$WORK/site.log" 2>&1 ||
    { tail -5 "$WORK/site.log" >&2; exit 1; }
tail -1 "$WORK/site.log" | sed 's/^/   /'
PORT=$(python3 -I -c 'import socket; s = socket.socket(); s.bind(("127.0.0.1", 0)); print(s.getsockname()[1])')
"${LOW[@]}" python3 -I -m http.server "$PORT" --bind 127.0.0.1 --directory "$ROOT/preview" > "$WORK/server.log" 2>&1 &
SERVER=$!
curl -s -o /dev/null --retry 40 --retry-connrefused --retry-delay 1 "http://127.0.0.1:$PORT/$SLUG/index.html"
PROFILE=$(mktemp -d "${TMPDIR:-/tmp}/toyweb-chrome.XXXXXX")
"${LOW[@]}" timeout 1800 "$CHROME" --headless=new --user-data-dir="$PROFILE" --no-first-run --no-default-browser-check \
    --disable-extensions --disable-sync --disable-background-networking --disable-component-update \
    --window-size=1280,900 --enable-logging=stderr --log-level=0 \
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
"${LOW[@]}" python3 -I - "$WORK/server.log" "$WORK/selftest.json" "$WORK/console.log" "$("$CHROME" --version)" <<'PY'
import json, re, sys, urllib.parse
m = re.search(r'selftest-report\?(\S+) HTTP', open(sys.argv[1], encoding="utf-8").read())
if not m:
    sys.exit("   the page reported no result: see " + sys.argv[1] + " and " + sys.argv[3])
r = json.loads(urllib.parse.unquote(m.group(1)))
r["browser"] = sys.argv[4].strip()
json.dump(r, open(sys.argv[2], "w"), indent=1)
print("   %s: %d values in %d cases; largest relative difference %.3g, largest absolute %.3g; %d cases outside their guard"
      % (r["browser"], r["values"], r["cases"], r["maxRel"], r["maxAbs"], len(r["failed"])))
print("   math library, functions that differ: " + ", ".join("%s %d/%d (%d ulp)" % tuple(x) for x in r["libm"] if x[1]))
print("   stack %d bytes, placed first: %s; largest use %d (%s); an overflow traps: %s"
      % (r["stackSize"], r["dataAbove"], r["stackPeak"], r["stackPeakCase"], r["overflowTrapped"]))
print("   the check's cases took %.1f s; controls moved: %d; errors in the page: %d"
      % (r["milliseconds"] / 1000, r.get("smoked", 0), len(r["errors"])))
for e in r["failed"] + r["errors"]:
    print("     " + e)
console = open(sys.argv[3]).read().strip()
if console:
    print("   console:\n" + "\n".join("     " + l[:300] for l in console.splitlines()[:20]))
if not r["pass"]:
    sys.exit("FAIL")
print("PASS")
PY
