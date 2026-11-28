#!/bin/bash
# pin_check.sh [COMPILER_DIR] [FLAGS...]
# Compile pin_probes.cpp and check its probe functions against retail with fcheck.
# With the pinned compiler and flags (3.0.1-020123, -O4,p -g) every probe must MATCH.
# The deciding probes: ccEffObj::Animate (3.0.1 vs 3.0) and ccLayer::Del (-O4,p vs -O4/-O3/-O4,s).
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
CC=${1:-$ROOT/compilers/mwcps2-3.0.1-020123}; shift
FLAGS=${*:--O4,p -g -Cpp_exceptions off -RTTI off}
OUT=$ROOT/build/probe; mkdir -p "$OUT"
export MWCIncludes=.
"$ROOT/tools/bin/wibo" "$CC/mwccps2.exe" -c $FLAGS -lang c++ "$ROOT/tools/probe/pin_probes.cpp" -o "$OUT/pin.o" || exit 1
"$ROOT/tools/build/fcheck" "$OUT/pin.o"; st=$?
exit $st
