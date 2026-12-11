#!/usr/bin/env bash
# build.sh -- builds the toy page's WebAssembly module, and the native values of its agreement check, from dev/toylc
# (unchanged) and dev/toyweb, into the page's assets. The site build copies those assets and needs no compiler.
# Needs clang with the wasm32-wasip1 target, wasm-ld, llvm-objdump, wasi-libc and wasi-compiler-rt, and gcc for the
# native values. Runs one compiler at a time.
# Usage: dev/toyweb/build.sh [output folder]   (default: site/assets/research-toy-lchem)
# SPDX-License-Identifier: MIT
set -euo pipefail
export LC_ALL=C
ROOT=$(cd -- "$(dirname -- "$0")/../.." && pwd)
OUT=${1:-$ROOT/site/assets/research-toy-lchem}
BUILD=${TOYWEB_BUILD:-$ROOT/build/toyweb}
SYSROOT=${WASI_SYSROOT:-/usr/share/wasi-sysroot}
CLANG=${CLANG:-clang}
CC_NATIVE=${CC_NATIVE:-gcc}
# the shadow stack: placed first in memory and growing down, so that an overflow leaves the memory and traps. The
# largest use measured is the designated perturbation's (about 465 kB, see check.sh)
STACK=1048576

TOY=(dev/toylc/toylc_build.c dev/toylc/toylc_norm.c dev/toylc/toylc_quadnorm.c dev/toylc/toylc_eval.c
     dev/toylc/toylc_drive.c dev/toylc/toylc_cps.c dev/toylc/toylc_nuclei.c dev/toylc/toylc_gsum.c
     dev/toylc/ref/toylc_ref_gatea.c)
WEB=(dev/toyweb/tw_core.c dev/toyweb/tw_topo.c dev/toyweb/tw_exact.c dev/toyweb/tw_quantum.c dev/toyweb/tw_check.c)

cd "$ROOT"
TOY_COMMIT=$(git log -1 --format=%h -- dev/toylc)
[ -z "$(git status --porcelain -- dev/toylc)" ] || TOY_COMMIT="$TOY_COMMIT+modified"
COMMON=(-std=c17 -O2 -ffp-contract=off -Wall -Wextra -Wshadow -Werror=vla "-ffile-prefix-map=$ROOT=."
        -Idev/toylc -Idev/toylc/ref -Idev/toylc/test -Idev/toyweb "-DTW_TOY_COMMIT=\"$TOY_COMMIT\"")
WASM_FLAGS=(--target=wasm32-wasip1 "--sysroot=$SYSROOT")
LINK=(-nostartfiles -Wl,--no-entry -Wl,--stack-first "-Wl,-z,stack-size=$STACK" -Wl,--export=__stack_pointer
      -Wl,--export=__data_end -Wl,--export=__heap_base -Wl,--strip-all)

rm -rf "$BUILD"
mkdir -p "$BUILD/wasm" "$BUILD/native" "$BUILD/native-clang" "$OUT/licenses"

compile() { # folder, compiler, flags description, extra compiler flags..., after "--": the sources
    local dir=$1 cc=$2 what=$3
    shift 3
    local extra=()
    while [ "$1" != "--" ]; do extra+=("$1"); shift; done
    shift
    for src in "$@"; do
        "$cc" "${extra[@]}" "${COMMON[@]}" "-DTW_FLAGS=\"$what\"" -c "$src" -o "$dir/$(basename "${src%.c}").o"
    done
}

echo "WebAssembly"
compile "$BUILD/wasm" "$CLANG" "wasm32-wasip1 -O2 -ffp-contract=off" "${WASM_FLAGS[@]}" -- "${TOY[@]}" "${WEB[@]}" dev/toyweb/tw_wasm.c
"$CLANG" "${WASM_FLAGS[@]}" "${LINK[@]}" "$BUILD"/wasm/*.o -lm -o "$BUILD/toylc.wasm"
if llvm-objdump -h "$BUILD/toylc.wasm" | grep -qw IMPORT; then echo "the module imports something" >&2; exit 1; fi
if grep -a -q -e "$HOME" -e "/home/" "$BUILD/toylc.wasm"; then echo "a local path is in the module" >&2; exit 1; fi

echo "native, for the agreement check's values"
compile "$BUILD/native" "$CC_NATIVE" "native -O2 -ffp-contract=off" -- "${TOY[@]}" "${WEB[@]}" dev/toyweb/tw_native.c
"$CC_NATIVE" "$BUILD"/native/*.o -lm -o "$BUILD/tw_native"
"$BUILD/tw_native" > "$OUT/toylc-native.js"
compile "$BUILD/native-clang" "$CLANG" "native -O2 -ffp-contract=off" -- "${TOY[@]}" "${WEB[@]}" dev/toyweb/tw_native.c
"$CLANG" "$BUILD"/native-clang/*.o -lm -o "$BUILD/tw_native_clang"
"$BUILD/tw_native_clang" > "$BUILD/toylc-native-clang.js"
# the two native compilers, value for value (their descriptions of themselves aside)
COMPILERS=$(diff <(grep -v '^ info:' "$OUT/toylc-native.js") <(grep -v '^ info:' "$BUILD/toylc-native-clang.js") |
            grep -c '^[<>]' || true)

SHA=$(sha256sum "$BUILD/toylc.wasm" | cut -d' ' -f1)
BYTES=$(stat -c %s "$BUILD/toylc.wasm")
CLANG_VERSION=$("$CLANG" --version | head -1)
LD_VERSION=$(wasm-ld --version | head -1)
NATIVE_VERSION=$("$CC_NATIVE" --version | head -1)
LIBC_VERSION=$(getconf GNU_LIBC_VERSION 2>/dev/null || echo "unknown")
WASI_VERSION=$( (pacman -Q wasi-libc wasi-compiler-rt 2>/dev/null || echo unknown) | tr '\n' ' ' | sed 's/ *$//')
# musl's COPYRIGHT and cbrt.c as wasi-libc carries them at the commit of the packaged library, kept beside
# this script byte for byte, so that the build needs no network. The first 13 lines of cbrt.c hold Sun's notice.
WASI_COMMIT=2e6fb9d8ee0cdf9e431fbcabe8af3115de000a13
MUSL_URL=https://raw.githubusercontent.com/WebAssembly/wasi-libc/$WASI_COMMIT/libc-top-half/musl
MUSL_SHA=b870108ec5e7790e9f9919064f1b9421d62d5f9b0e6c230c6adf7ea2da62e97b
CBRT_SHA=af442893d4048c0eb485b93b5628792fb796d45ffc0f88c682041366c7da611d
[[ $WASI_VERSION == *"+${WASI_COMMIT:0:8}-"* ]] ||
    { echo "not the wasi-libc of commit $WASI_COMMIT: check its musl version and notices again" >&2; exit 1; }
printf '%s  %s\n' "$MUSL_SHA" dev/toyweb/musl-COPYRIGHT "$CBRT_SHA" dev/toyweb/musl-cbrt.c | sha256sum --quiet -c -
# PROVENANCE.txt says that the source was made public on 2026-12-11 by the maintainer's decision. The first line of
# toylc-wasm.js, licenses/NOTICE.txt and (printed by tw_native.c, whose hash PROVENANCE.txt lists) toylc-native.js
# still say that it is not yet public: they belong to the page as reviewed, and are reworded when it is rebuilt and
# reviewed again.
{
    printf '/* The toy and its page interface compiled to WebAssembly by a build script, from source not yet public. Do not edit. */\n'
    printf 'window.TOYLC_WASM = {toy: "%s", sha256: "%s", bytes: %s, stack: %s,\n' "$TOY_COMMIT" "$SHA" "$BYTES" "$STACK"
    printf ' compiler: "%s", linker: "%s", libraries: "%s",\n base64: "' "$CLANG_VERSION" "$LD_VERSION" "$WASI_VERSION"
    base64 -w0 "$BUILD/toylc.wasm"
    printf '"\n};\n'
} > "$OUT/toylc-wasm.js"

cp /usr/share/licenses/wasi-libc/LICENSE "$OUT/licenses/wasi-libc-LICENSE.txt"
cp /usr/share/licenses/wasi-libc/LICENSE-MIT "$OUT/licenses/wasi-libc-LICENSE-MIT.txt"
cp /usr/share/licenses/wasi-libc/LICENSE-APACHE-LLVM "$OUT/licenses/wasi-libc-LICENSE-APACHE-LLVM.txt"
cp /usr/share/licenses/wasi-compiler-rt/LICENSE "$OUT/licenses/wasi-compiler-rt-LICENSE.txt"
cp dev/toyweb/musl-COPYRIGHT "$OUT/licenses/musl-COPYRIGHT.txt"

{
    echo "The WebAssembly module in toylc-wasm.js and the native values in toylc-native.js"
    echo
    echo "Built on $(date -u +%Y-%m-%d) (UTC) from the C source of the toy, at commit $TOY_COMMIT, and of its page interface."
    echo "The source of the toy and of its page interface was made public on 2026-12-11 by the maintainer's decision."
    echo "WebAssembly: $CLANG_VERSION; $LD_VERSION; $WASI_VERSION; flags ${WASM_FLAGS[0]} ${COMMON[*]:0:2} -ffp-contract=off;"
    echo "  linker: ${LINK[*]}"
    echo "  module: $BYTES bytes, sha256 $SHA; it imports nothing"
    echo "Native values: $NATIVE_VERSION; $LIBC_VERSION; -std=c17 -O2 -ffp-contract=off"
    echo "  the same values built with $CLANG_VERSION: $COMPILERS differing lines"
    echo "  toylc-native.js sha256 $(sha256sum "$OUT/toylc-native.js" | cut -d' ' -f1)"
    echo
    echo "Sources (made public on 2026-12-11 by the maintainer's decision), sha256:"
    sha256sum "${TOY[@]}" dev/toylc/*.h dev/toylc/ref/*.h dev/toylc/test/quad.h dev/toylc/test/naive.h "${WEB[@]}" \
        dev/toyweb/tw.h dev/toyweb/tw_wasm.c dev/toyweb/tw_native.c
} > "$OUT/PROVENANCE.txt"

{
    cat <<'EOF'
The module in toylc-wasm.js contains compiled code of the toy and of its page interface (under the MIT license of the
libqtaim project; their source is not yet public) and code linked from wasi-libc and from LLVM's compiler-rt, whose
licenses are in the files beside this one.

wasi-libc's math functions come from musl. The file musl-COPYRIGHT.txt is musl's COPYRIGHT file, byte for byte as the
wasi-libc linked here carries it:
EOF
    printf '  %s\n  sha256 %s\n' "$MUSL_URL/COPYRIGHT" "$MUSL_SHA"
    cat <<'EOF'

That file names math code of Sun Microsystems, whose notice asks to be preserved. It follows as the first 13 lines of
src/math/cbrt.c in the same copy of musl have it:
EOF
    printf '  %s\n  sha256 of the whole file %s\n\n' "$MUSL_URL/src/math/cbrt.c" "$CBRT_SHA"
    sed -n '1,13p' dev/toyweb/musl-cbrt.c
} > "$OUT/licenses/NOTICE.txt"

echo "module $BYTES bytes, sha256 $SHA; native compilers differ in $COMPILERS lines; wrote $OUT"
