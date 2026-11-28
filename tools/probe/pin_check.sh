#!/bin/bash
# pin_check.sh [COMPILER_DIR] [FLAGS...]
# Compile pin_probes.cpp and compare its eight probe functions with retail.
# With the pinned compiler and flags, all eight must MATCH.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
CC=${1:-$ROOT/compilers/mwcps2-3.0.1-020123}; shift
FLAGS=${*:--O4 -g}
OUT=$ROOT/build/probe; mkdir -p "$OUT"
export MWCIncludes=.
"$ROOT/tools/bin/wibo" "$CC/mwccps2.exe" -c $FLAGS -lang c++ "$ROOT/tools/probe/pin_probes.cpp" -o "$OUT/pin.o" || exit 1
n=0
for f in SetMipmap__9ccDrawEnvFii SetMipmapMode__9ccDrawEnvFii SetAmbient__9ccDrawEnvFPf \
         ccAnmCtrlColor_GetSize__FUi ccGetExternalIndex__FPC12ccChunkIndex \
         ccGetExternalCCSIndex__FPC12ccChunkIndex Animate__8ccEffObjFi CheckAnimate__8ccEffObjFv; do
    r=$("$ROOT/tools/probe/fncmp.sh" "$OUT/pin.o" "$f" | head -1); echo "$r"; [[ $r == MATCH* ]] && n=$((n+1))
done
echo "$n/8 probes match ($(basename "$CC") $FLAGS)"; [ $n -eq 8 ]
