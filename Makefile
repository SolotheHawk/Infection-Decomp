# .hack//Infection matching decompilation
#
#   make                build every unit in src/ and the C tools
#   make tools          build the C tools only
#   make build/obj/source/area01.o
#   make build/parked/source/area01.o   the same with its parked (NON_MATCHING) bodies
#
# Units mirror the original tree: src/source/*.cpp, src/system/*.cpp.
# Unfinished functions live under #ifdef NON_MATCHING and are not built by default.

CC_DIR   := compilers/mwcps2-3.0.1-020123
WIBO     := tools/bin/wibo
# the compiler with its uninitialized float-constant byte set from config/uninit/<unit>.tsv (tools/src/mwpatch.c)
MWCC_EXE := build/mwcc/mwccps2.exe
# the same compiler with a0 and a1 already recorded as its runtime helpers' argument registers, for the units
# config/helper-regs.tsv lists (tools/src/mwpatch.c, -m)
HELPER_EXE   := build/mwcc/mwccps2-a0a1.exe
# (a file compiled inside another one counts for the file that includes it)
HELPER_UNITS := $(shell awk -F'\t' 'FNR == NR { h[$$1] = $$2; next } NF > 1 && $$1 ~ /\// { print ($$1 in h) ? h[$$1] : $$1 }' config/groups.tsv config/helper-regs.tsv | sort -u)
mwcc_for = $(WIBO) $(if $(filter $(1),$(HELPER_UNITS)),$(HELPER_EXE),$(MWCC_EXE))
CC_DEPS  := $(MWCC_EXE) $(HELPER_EXE) config/helper-regs.tsv
UNINIT   := $(shell find config/uninit -name '*.tsv' 2>/dev/null | sort)
# EXTRA (extra compiler flags for a trial build) is part of every object's inputs: a change rebuilds them, so an
# object built with other flags is never reused
EXTRA_STAMP := build/extra-flags
$(shell mkdir -p build; printf '%s\n' '$(EXTRA)' | cmp -s - $(EXTRA_STAMP) || printf '%s\n' '$(EXTRA)' > $(EXTRA_STAMP))
CFLAGS   := -c -g -lang c++ -Cpp_exceptions off -RTTI off -str readonly -gccinc -Iinclude
# per-unit optimization flags: config/flags.tsv (unit, flags, evidence); -O2 if the unit isn't listed
unitflags = $(or $(shell awk -F'\t' -v u='$(1)' '$$1==u{print $$2; exit}' config/flags.tsv),-O2)
export MWCIncludes := include

HOSTCC   := gcc
HOSTFLAGS:= -O2 -Wall -Wextra -Wno-format-truncation

# files compiled inside another one (config/groups.tsv) have no object: one left by an earlier build is removed, as the
# checks read every object under build/obj
MEMBERS  := $(shell awk -F'\t' 'NF == 2 && $$1 ~ /\// { print $$1 }' config/groups.tsv)
STALE    := $(wildcard $(foreach m,$(basename $(MEMBERS)),build/obj/$(m).o build/parked/$(m).o))
$(if $(STALE),$(shell rm -f $(STALE)))
SRCS     := $(filter-out $(addprefix src/,$(MEMBERS)),$(shell find src -name '*.cpp' 2>/dev/null))
# a unit the original tree names with an upper-case extension (source/sndSYS.CPP) keeps it
USRCS    := $(shell find src -name '*.CPP' 2>/dev/null)
CSRCS    := $(shell find src -name '*.c' 2>/dev/null)
OBJS     := $(patsubst src/%.cpp,build/obj/%.o,$(SRCS)) $(patsubst src/%.CPP,build/obj/%.o,$(USRCS)) $(patsubst src/%.c,build/obj/%.o,$(CSRCS))
TOOLS    := tools/build/dwarf1 tools/build/functable tools/build/fcheck tools/build/gate tools/build/rules tools/build/headergen tools/build/globals tools/build/lit tools/build/vptr tools/build/dump tools/build/progressmap tools/build/xcheck tools/build/figures tools/build/mwpatch tools/build/stall tools/build/clones tools/build/variants tools/build/align tools/build/put tools/build/lines

.PHONY: all tools clean
all: tools $(OBJS)
tools: $(TOOLS)

# the table directories too: a table added or removed changes them
$(MWCC_EXE): $(CC_DIR)/mwccps2.exe $(UNINIT) $(shell find config/uninit -type d 2>/dev/null) tools/build/mwpatch
	@mkdir -p $(dir $@)
	cp $(CC_DIR)/LMGR326B.dll $(dir $@)
	tools/build/mwpatch $< $@ $(UNINIT)

$(HELPER_EXE): $(MWCC_EXE)
	tools/build/mwpatch -m 0x30 $(CC_DIR)/mwccps2.exe $@ $(UNINIT)

build/obj/%.o: src/%.cpp config/flags.tsv $(CC_DEPS) $(EXTRA_STAMP) $(shell find include -name '*.h' 2>/dev/null)
	@mkdir -p $(dir $@)
	@rm -f $@
	$(call mwcc_for,$*.cpp) $(CFLAGS) $(call unitflags,$*.cpp) $(EXTRA) $< -o $@

# a file that includes others is rebuilt when they change
define group_dep
build/obj/$(basename $(2)).o: src/$(1)
build/parked/$(basename $(2)).o: build/parked/src/$(1)
endef
$(foreach m,$(MEMBERS),$(eval $(call group_dep,$(m),$(shell awk -F'\t' -v m=$(m) '$$1 == m { print $$2 }' config/groups.tsv))))

# mwUtils_PS2.c, the one C unit: its symbols are unmangled
build/obj/%.o: src/%.c config/flags.tsv $(CC_DEPS) $(EXTRA_STAMP) $(shell find include -name '*.h' 2>/dev/null)
	@mkdir -p $(dir $@)
	@rm -f $@
	$(call mwcc_for,$*.c) $(subst -lang c++,-lang c,$(CFLAGS)) $(call unitflags,$*.c) $(EXTRA) $< -o $@

# the parked build's source: bodies nobody has written yet left out (tools/scripts/written)
build/parked/src/%: src/% tools/scripts/written
	@mkdir -p $(dir $@)
	@tools/scripts/written $< > $@
.PRECIOUS: build/parked/src/% $(addprefix build/parked/src/,$(MEMBERS))

# the same units with their parked (NON_MATCHING) bodies compiled in, kept apart from build/obj so a check of
# unfinished work never leaves a stale default object behind (`match -n`)
build/parked/%.o: build/parked/src/%.cpp config/flags.tsv $(CC_DEPS) $(EXTRA_STAMP) $(shell find include -name '*.h' 2>/dev/null)
	@mkdir -p $(dir $@)
	@rm -f $@
	$(call mwcc_for,$*.cpp) $(CFLAGS) $(call unitflags,$*.cpp) -DNON_MATCHING $(EXTRA) $< -o $@

build/parked/%.o: build/parked/src/%.c config/flags.tsv $(CC_DEPS) $(EXTRA_STAMP) $(shell find include -name '*.h' 2>/dev/null)
	@mkdir -p $(dir $@)
	@rm -f $@
	$(call mwcc_for,$*.c) $(subst -lang c++,-lang c,$(CFLAGS)) $(call unitflags,$*.c) -DNON_MATCHING $(EXTRA) $< -o $@

build/obj/%.o: src/%.CPP config/flags.tsv $(CC_DEPS) $(EXTRA_STAMP) $(shell find include -name '*.h' 2>/dev/null)
	@mkdir -p $(dir $@)
	@rm -f $@
	$(call mwcc_for,$*.CPP) $(CFLAGS) $(call unitflags,$*.CPP) $(EXTRA) $< -o $@

build/parked/%.o: build/parked/src/%.CPP config/flags.tsv $(CC_DEPS) $(EXTRA_STAMP) $(shell find include -name '*.h' 2>/dev/null)
	@mkdir -p $(dir $@)
	@rm -f $@
	$(call mwcc_for,$*.CPP) $(CFLAGS) $(call unitflags,$*.CPP) -DNON_MATCHING $(EXTRA) $< -o $@

# these include dwarf1.c as a library
tools/build/globals tools/build/headergen tools/build/vptr tools/build/dump: tools/src/dwarf1.c

tools/build/%: tools/src/%.c
	@mkdir -p tools/build
	$(HOSTCC) $(HOSTFLAGS) -o $@ $<

clean:
	rm -rf build/obj build/gate

tools/build/headergen: tools/src/headergen.c tools/src/dwarf1.c
	@mkdir -p tools/build
	$(HOSTCC) $(HOSTFLAGS) -Wno-unused-function -o $@ $<

tools/build/globals: tools/src/globals.c tools/src/dwarf1.c
	@mkdir -p tools/build
	$(HOSTCC) $(HOSTFLAGS) -Wno-unused-function -o $@ $<
