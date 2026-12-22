# shared by the tool scripts
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
OD=$ROOT/tools/binutils/mips-ps2-decompals-objdump
FT=$ROOT/config/functions.tsv
cd "$ROOT"
# unit path (source/area01.cpp, source/sndSYS.CPP, source/mwUtils_PS2.c) -> object path
obj_of() { local u=${1%.cpp}; u=${u%.CPP}; echo "build/obj/${u%.c}.o"; }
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
# record one compile of a function for the stall limit; prints the STALL notice and returns 3 when stalled
stall_record() { # OBJ SYMBOL WORDS [BODY]
  [ -x tools/build/stall ] || return 0   # a fresh checkout before `make tools`: nothing to record
  if [ "$3" = 0 ]; then tools/build/stall clear "$2"; return 0; fi
  tools/build/stall record "$2" "$3" "$(code_hash "$1" "$2")" ${4:+"$4"} >/dev/null
  # only exit 3 is a stall; a tool error never withholds a diff
  [ $? = 3 ] && { tools/build/stall check "$2"; return 3; }
  return 0
}
