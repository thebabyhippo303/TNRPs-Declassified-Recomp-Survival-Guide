#!/bin/sh
# Profile the independent bridge exercise in an isolated working directory.
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cp "$here/bridge.c" "$work/"
cd "$work"
cc=${CC:-clang-20}
prof=${PROFDATA:-llvm-profdata-20}
bolt=${BOLT:-llvm-bolt}
check() {
    "./$1" >"$1.ok"
    status=0
    "./$1" --bug >"$1.bad" || status=$?
    test "$status" = 1
    grep -q '^FAIL budget after 200 ' "$1.bad"
    cmp plain.ok "$1.ok"
    cmp plain.bad "$1.bad"
    printf '%s  ' "$1"
    cat "$1.ok"
}
"$cc" -O2 bridge.c -o plain
check plain
"$cc" -O2 -fprofile-generate -Wl,--emit-relocs bridge.c -o train
LLVM_PROFILE_FILE="$work/counts-%m.profraw" ./train >train.ok
cmp plain.ok train.ok
"$prof" merge counts-*.profraw -o trained.profdata
"$prof" show trained.profdata
"$cc" -O2 -fprofile-use=trained.profdata -Wl,--emit-relocs \
    bridge.c -o profiled
check profiled
"$bolt" ./profiled -instrument \
    -instrumentation-file="$work/counts.fdata" -o instrumented
./instrumented >instrumented.ok
cmp plain.ok instrumented.ok
test -s counts.fdata
"$bolt" ./profiled -data=counts.fdata \
    -reorder-blocks=ext-tsp -reorder-functions=cdsort \
    -split-functions -o laidout
check laidout
