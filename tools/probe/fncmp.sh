#!/bin/bash
# fncmp.sh OBJ SYMBOL [RETAIL_ELF]
# Compare one function's instruction words in OBJ against retail. Immediates at
# relocated words are masked (low 16 bits; low 26 bits for jal/j). Prints MATCH or a side-by-side.
set -e
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
OD=$ROOT/tools/binutils/mips-ps2-decompals-objdump
OBJ=$1; SYM=$2; ELF=${3:-$ROOT/iso/SLUS_202.67}
line=$(readelf -s -W "$ELF" | awk -v s="$SYM" '$8==s && $4=="FUNC"{print $2, $3; exit}')
[ -n "$line" ] || { echo "no retail symbol $SYM"; exit 2; }
set -- $line; addr=$((16#$1)); size=$2
r=$($OD -d -j main --start-address=$addr --stop-address=$((addr+size)) "$ELF" | awk '/^ +[0-9a-f]+:\t/{print $2}')
o=$($OD -dr --disassemble="$SYM" "$OBJ" | awk '/^ +[0-9a-f]+:\t/{w=$2; print w; next} /R_MIPS/{print "R " $2}')
paste -d' ' <(echo "$r") <(echo "$o" | awk '/^R /{ty[n-1]=$2; next}{w[n++]=$1} END{for(i=0;i<n;i++) print w[i], (ty[i]?ty[i]:"-")}') | awk -v sym="$SYM" '
function mask(x,t){ if(t=="-") return x; if(t ~ /26/) return substr(x,1,1)"-------"; return substr(x,1,4)"----" }
{ rw=$1; ow=$2; t=$3; n++
  if (ow=="") { bad++; out=out sprintf("%3d  %s  | (missing)\n", n, rw); next }
  if (rw=="") { bad++; out=out sprintf("%3d  (missing) | %s\n", n, ow); next }
  ok = (mask(rw,t)==mask(ow,t)); if(!ok) bad++
  out=out sprintf("%3d %s %s | %s %s\n", n, ok?" ":"*", rw, ow, t=="-"?"":t) }
END{ if(!bad) print "MATCH " sym; else { printf "DIFF %s (%d of %d words)\n%s", sym, bad, n, out } }'
