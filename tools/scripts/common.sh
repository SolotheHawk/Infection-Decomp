# shared by the tool scripts
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
OD=$ROOT/tools/binutils/mips-ps2-decompals-objdump
FT=$ROOT/config/functions.tsv
cd "$ROOT"
# unit path (source/area01.cpp, source/mwUtils_PS2.c) -> object path
obj_of() { local u=${1%.cpp}; echo "build/obj/${u%.c}.o"; }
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
