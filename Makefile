# .hack//Infection matching decompilation
#
#   make                build every unit in src/ and the C tools
#   make tools          build the C tools only
#   make build/obj/source/area01.o
#
# Units mirror the original tree: src/source/*.cpp, src/system/*.cpp.
# Unfinished functions live under #ifdef NON_MATCHING and are not built by default.

CC_DIR   := compilers/mwcps2-3.0.1-020123
WIBO     := tools/bin/wibo
MWCC     := $(WIBO) $(CC_DIR)/mwccps2.exe
CFLAGS   := -c -O4,p -g -lang c++ -gccinc -I include
export MWCIncludes := include

HOSTCC   := gcc
HOSTFLAGS:= -O2 -Wall -Wextra -Wno-format-truncation

SRCS     := $(shell find src -name '*.cpp' 2>/dev/null)
OBJS     := $(patsubst src/%.cpp,build/obj/%.o,$(SRCS))
TOOLS    := tools/build/dwarf1 tools/build/functable tools/build/fcheck tools/build/gate tools/build/rules

.PHONY: all tools clean
all: tools $(OBJS)
tools: $(TOOLS)

build/obj/%.o: src/%.cpp $(shell find include -name '*.h' 2>/dev/null)
	@mkdir -p $(dir $@)
	@rm -f $@
	$(MWCC) $(CFLAGS) $(EXTRA) $< -o $@

tools/build/%: tools/src/%.c
	@mkdir -p tools/build
	$(HOSTCC) $(HOSTFLAGS) -o $@ $<

clean:
	rm -rf build/obj build/gate
