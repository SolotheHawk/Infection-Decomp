# shared by the tool scripts
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
OD=$ROOT/tools/binutils/mips-ps2-decompals-objdump
FT=$ROOT/config/functions.tsv
cd "$ROOT"
# the file a unit is compiled in: itself, or the one that includes it (config/groups.tsv)
host_of() { awk -F'\t' -v u="$1" '$1 == u { h = $2 } END { print h ? h : u }' "$ROOT/config/groups.tsv"; }
# every file of a unit's group, the including one first; the unit alone if it has no group
group_of() { awk -F'\t' -v h="$(host_of "$1")" 'BEGIN { print h } $2 == h && !/^#/ { print $1 }' "$ROOT/config/groups.tsv"; }
# unit path (source/area01.cpp, source/sndSYS.CPP, source/mwUtils_PS2.c) -> path of the object that holds it
obj_of() { local u; u=$(host_of "$1"); echo "build/obj/${u%.*}.o"; }
# the same unit's object with its parked bodies in (`match -n`)
parked_obj_of() { local o; o=$(obj_of "$1"); echo "${o/build\/obj\//build/parked/}"; }
# is SYMBOL parked in UNIT (under #ifdef NON_MATCHING)?
is_parked() { grep -qE "^#ifdef NON_MATCHING // [0-9a-f]+ $2([^A-Za-z0-9_]|\$)" "src/$1"; }
# every unit with a parked function
parked_units() { (cd "$ROOT/src" && grep -rl '^#ifdef NON_MATCHING // ' --include='*.cpp' --include='*.CPP' --include='*.c' . | sed 's|^\./||' | sort); }
# every source file and header (one unit is spelled .CPP)
source_files() { find include src -name '*.h' -o -name '*.cpp' -o -name '*.CPP' -o -name '*.c' | sort; }
# SYMBOL's row of config/functions.tsv as UNIT can produce it: its own, or a merged inline copy's or a header's
func_row() { awk -F'\t' -v u="$1" -v s="$2" '$7 == s && ($4 == u || $4 == "?" || $4 ~ /\.h$/) { print; exit }' "$FT"; }
# the command that compiles UNIT into OBJECT, as the Makefile runs it, without its "-o OBJECT"
compile_cmd() { local c; c=$(make -n -W "src/$1" "$2" 2>/dev/null | grep -m1 '^tools/bin/wibo '); echo "${c% -o *}"; }
# half the CPUs, for work side by side: lanes build beside this checkout
HALF=$(( ($(nproc) + 1) / 2 ))
# how far a function is from retail, from fcheck's line for it: the unpaired words, else the differing ones, 0 for a match
distance() { awk '$1 == "MATCH" { print 0 } $1 == "DIFF" { n = $3; if (match($0, /[0-9]+ unpaired/)) n = substr($0, RSTART) + 0; print n }'; }
# a unit's flags (config/flags.tsv; the including file's for a file compiled inside another)
flags_of() { awk -F'\t' -v u="$(host_of "$1")" '$1 == u { print $2; exit }' "$ROOT/config/flags.tsv"; }
# readelf's symbol table of an ELF or object, one field per column: a processor-specific binding prints as three
# words ("<processor specific>: 13", weak inlines), which would shift every column after it
sym_table() { "$ROOT/tools/binutils/mips-ps2-decompals-readelf" -s -W "$1" | sed 's/<[^>]*>: *[0-9]*/PROC/'; }
# retail relocations as "overlay<tab>address<tab>type<tab>symbol[+addend]" rows (build/xref.tsv, made once
# from the ELF's .rel<section> tables; overlay names as in config/functions.tsv)
xref_table() {
  local x=build/xref.tsv
  if [ ! -s "$x" ] || [ "$x" -ot iso/SLUS_202.67 ]; then
    mkdir -p build
    $ROOT/tools/binutils/mips-ps2-decompals-readelf -r -W iso/SLUS_202.67 | awk '
      /^Relocation section/ { s = $3; gsub(/\x27/, "", s); sub(/^\.rel/, "", s); sub(/\.prg$/, "", s); next }
      s != "" && $1 ~ /^[0-9a-f]+$/ && $3 ~ /^R_MIPS_/ { n = $5; if ($6 != "") n = n $6 $7; print s "\t" $1 "\t" $3 "\t" n }' > "$x.tmp" &&
      mv "$x.tmp" "$x"
  fi
  echo "$x"
}
# a hash of one function's compiled code and relocations in an object: the stall limit counts a round only
# when it changes (tools/src/stall.c)
code_hash() { "$OD" -dr -z --disassemble="$2" "$1" | grep -E '^ +[0-9a-f]+:' | md5sum | cut -c1-32; }
# a hash of one parked function's source, its #ifdef line (the park note) left out; empty if it isn't parked
body_hash() { # UNIT SYMBOL
  awk -v s="$2" '/^#ifdef NON_MATCHING \/\/ /{ x = $5; sub(/:$/, "", x); p = (x == s); next } p && /^#endif/{ exit } p' "src/$1" |
    md5sum | sed 's/ .*//; s/^d41d8cd98f00b204e9800998ecf8427e$//'
}
# record one compile of a function for the stall limit (WORDS: its `distance`); prints the STALL notice and returns 3 when stalled
stall_record() { # OBJ SYMBOL WORDS [BODY]
  [ -x tools/build/stall ] || return 0   # a fresh checkout before `make tools`: nothing to record
  if [ "$3" = 0 ]; then tools/build/stall clear "$2"; return 0; fi
  tools/build/stall record "$2" "$3" "$(code_hash "$1" "$2")" ${4:+"$4"} >/dev/null
  # only exit 3 is a stall; a tool error never withholds a diff
  [ $? = 3 ] && { tools/build/stall check "$2"; return 3; }
  return 0
}
# one function's instructions, one per line, for tools/build/align: "op<tab>operands", branch targets as an offset from
# the function's start on both sides (retail's disassembly prints absolute addresses, an object's its own offsets), so a
# branch whose word matches reads the same; a relocated one followed by "  <- TYPE symbol" (-p: not on the compiled side)
retail_text() { # SYMBOL OVERLAY ADDR
  tools/scripts/disasm "$1" "$2:$3" | awk -v base=$((16#$3)) '/^ +[0-9a-f]+:\t/{sub(/^ *[0-9a-f]+:\t[0-9a-f]+ \t/,"")
    if (match($0, /(0x)?[0-9a-f]+ <[^>]*>|0x[0-9a-f]+$/)) { t = substr($0, RSTART, RLENGTH); sub(/ <.*/, "", t); sub(/^0x/, "", t)
      v = strtonum("0x" t); if (v >= base && v < base + 0x100000) $0 = substr($0, 1, RSTART - 1) sprintf("+0x%x", v - base) substr($0, RSTART + RLENGTH) }
    print}'
}
compiled_text() { # [-p] OBJ SYMBOL
  local plain=; [ "$1" = -p ] && { plain=1; shift; }
  $OD -d -z --disassemble="$2" "$1" | awk '/^ +[0-9a-f]+:\t/{sub(/^ *[0-9a-f]+:\t[0-9a-f]+ \t/,"")
    if (match($0, /[0-9a-f]+ <[^>+]*(\+0x[0-9a-f]+)?>/)) { t = substr($0, RSTART, RLENGTH); off = "+0x0"
      if (match(t, /\+0x[0-9a-f]+/)) off = substr(t, RSTART, RLENGTH); m = $0; i = index(m, t)
      if (t !~ /^0 </ || off != "+0x0") $0 = substr(m, 1, i - 1) off substr(m, i + length(t)) }
    print}' |
    if [ -n "$plain" ]; then cat; else paste -d'\0' - <($OD -dr -z --disassemble="$2" "$1" | awk '/^\t+[0-9a-f]+: R_MIPS_/ { r[n] = r[n] "  <- " $2 " " $3; next } /^ +[0-9a-f]+:\t/ { n++ } END { for (i = 1; i <= n; i++) print r[i] }'); fi
}
