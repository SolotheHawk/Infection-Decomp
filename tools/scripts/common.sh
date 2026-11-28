# shared by the tool scripts
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
OD=$ROOT/tools/binutils/mips-ps2-decompals-objdump
FT=$ROOT/config/functions.tsv
cd "$ROOT"
# unit path (source/area01.cpp, source/mwUtils_PS2.c) -> object path
obj_of() { local u=${1%.cpp}; echo "build/obj/${u%.c}.o"; }
