# .hack//Infection (SLUS_202.67): matching decompilation guide

Reconstruct CyberConnect2's original C++ source so the original compiler emits object code that matches the
retail binary byte for byte, function by function. Correct structure outranks any score. Every function must also
pass the `decomp-code-rules` reader test: a fakematch is not a match.

This file takes precedence over the skills' defaults. It describes current usage only: no history or scores.

## Target

| item | value |
|---|---|
| game | .hack//Infection Part 1, NTSC-U, `SLUS_202.67` (CyberConnect2 / Bandai, 2002) |
| retail inputs | `iso/SLUS_202.67` (ELF; `main` section at 0x100000) and `iso/DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` |
| overlays | Metrowerks `MWo3` files: the **whole file**, its header included, loads at 0x400800; the header is 0x40 bytes, then 0x40 zero bytes, so the first function is at 0x400880 |
| size | 5,411 functions: 4,417 game + 45 merged inline copies (the targets: 4,462, 2.78 MB), 1 original assembly, 936 SCE SDK, 12 Metrowerks library |
| original tree | `D:\usr\RpgUS\prog\source\*.cpp` (game) and `...\prog\system\*.cpp` (engine), 198 code units |
| reference sources | none survive: no original source, no SDK headers (`include/sdk/` is rebuilt from the debug info), no sibling code. The retail ELF's own symbols, debug info and relocations are the evidence |

The retail ELF is **not stripped**. It carries the full symbol table (Metrowerks-mangled C++ names), DWARF 1 debug
info (every type, member, parameter and local, with locals' registers), line tables, and every relocation of
`main` and the overlays. This is the primary evidence for names, types, signatures and local censuses.

`crt0.s` (0x100000-0x1000c8) is `ORIGINAL-ASM`: it has no function rows in `config/functions.tsv`, so it counts
neither way. Nor does a C++ unit's function that was written in assembly: `config/original-asm.tsv` lists it with its
evidence (`_SetLWMatrix`), and `functable` gives it kind `asm`. The orchestrator owns that table.

## Skills

The skills hold the method; this file holds the project's commands and rulings, and wins where they differ.

| skill | when | here |
|---|---|---|
| `matcher` | reconstructing a function or unit; "Finish the source" after each match | Workflow below |
| `decomp-code-rules` | writing or reviewing any source; judging a byte-exact body | `rules` checks the [match] subset, `census` the locals; the reader test is a person's (or reviewer's) job |
| `wall-identifier` | a function stalls below exact | `diff`'s last line names the class; `walls` lists every parked function by class |
| `helper-recovery` | an argument loaded early, a stand-in helper, a value with no recorded local, a `MATCH-PENDING` body | restore the inline in its class's header, invented name marked (Toolchain, "An argument loaded early") |
| `permute` | only a diagnosed register/schedule residue, after the source-shape checklist | `permute` row below; a candidate is re-applied to the real source and rechecked |
| `orchestrator` | planning lanes, launching workers, merging | Lanes below |

## The stall limit

`diff`, `match` and `variants` enforce it; state is `build/stall.tsv`, per checkout, and `tools/build/stall list` shows
every tracked function.
- **A round** counts when the function's compiled code changes and, in a `match` of the whole unit, its own source did
  too. A `variants` batch is one round, unless it improved the count.
- **The count** is the words left unpaired when retail and compiled code are lined up by content (`fcheck`'s `K unpaired`; the
  differing words where it prints none). One missing instruction moves every later word, so `N of M words` can stand
  still, or grow, while the body gets better: `variants` and `flags` go by the same count. A park note keeps `N of M`.
- **Stalled:** six rounds in a row that don't lower that count (the lane's limit: `lane start --stall N`
  sets it, default 6, and clears the slot's stall state, so each lane starts every function afresh). `diff` then shows
  only the notice (exit 3), `match` only the best count, and `variants` refuses the function.
- **What to do:** park it with its measured note (`walls UNIT` has today's count) and move on. A lower count reopens it.
- **A new lead** reopens it once per function: `tools/build/stall lead SYMBOL "<the lead>"`, logged in
  `build/stall-leads.tsv` for the lane's report. A lead comes from outside the function's own trial and error (a
  helper seen at other sites, a type or header fact, debug info not used before); another spelling never is one. Any
  further lead goes into the report: only the orchestrator runs `stall reopen`.
- A function under a trial `uninit` set (`uninit -t`) is tracked apart, as `SYMBOL+uninit`: its lower count there isn't held
  against the plain build.
- Trials of a header's or a helper's shape go through `variants` too, on one function that needs it: a loop of
  whole-unit `match` runs doesn't count them. Trying variants of a stalled function by any other route breaks the limit.

## Toolchain

- **Compiler:** decomp.me's `mwcps2-3.0.1-020123` (CodeWarrior PS2 3.0.1, 2002-01-23), run with `wibo`.
  Pinned by `tools/probe/pin_check.sh` (9 retail functions; 3.0-011126 and 2.4-001213 fail). All three builds
  write the same `.comment` (`MW MIPS C Compiler (2.4.1.01)`): that string doesn't identify the build.
  The build runs a patched copy, `build/mwcc/mwccps2.exe`, that `make` writes from the pinned one with
  `tools/src/mwpatch.c` and the tables in `config/uninit/` (below: the uninitialized byte; units in
  `config/helper-regs.tsv` use a second copy, `mwccps2-a0a1.exe`: the helpers' register record); it passes
  `pin_check.sh build/mwcc` too. `uninit` runs the unpatched one only to list a function's constants.
- **Flags:** `-c -g -lang c++ -Cpp_exceptions off -RTTI off -str readonly -gccinc` (`-lang c` for `mwUtils_PS2.c`) plus the unit's optimization flags from `config/flags.tsv`:
  - `source/` (game) units: `-O2,p`; every one with a loop has needed the `,p` (a `nop` at a loop-exit label that only
    it emits). Exception: `water` (`-O3,p` or `-O4,p`: its two matched functions don't tell which). `system/` (engine)
    units: `-O4,p` for the core library (libcc3d, syslayer, ...), `-O2,p` for the I/O-style ones (cdvd, ringbuff,
    thread, ...). Each row records its evidence.
  - `-inline auto` where a function exists out of line *and* inlined into its callers in the same unit (about one
    written unit in four); add `level=N` when retail expands a chain of inlines deeper than plain `auto` does (3, 4
    and 6 so far). `-inline level=3` alone: a unit whose only deep chain is the inline `std::vector` destructor.
  - Rows marked `default` aren't confirmed, and a row whose only evidence is `delay 0/N` tells `-O2` from `-O4,p` and
    nothing more: it says nothing of `,p` or `-inline`. Most units with no source yet are in that state. Settle the
    flags with the unit's first bodies: `flags UNIT` compares the sets, `flags -w` records the choice with its
    evidence. Run it again on a unit whose walls differ in calls or size: a wrong set looks like a wall. `-O2` and
    `-O1` have matched the same probes so far; `-opt noschedule` is not an option.
  - `-str readonly`: retail never reaches a string literal gp-relative (small initializer arrays and 8-byte
    constants do sit in small data), so literals go to `.rodata`.
  - **A string literal passed with a cast loads first.** `font->MakePacketStr( (char *)"GP", 0 )` loads the literal
    before the object, the plain literal after it. The cast reproduces retail at every `MakePacketStr` call with a
    literal in the project, the plain spelling breaks five functions: write the cast there. At another function's
    calls, test it on all of that function's literal calls before using it for one.
  - A global every retail access reaches absolutely (`lui`/`lw`), never gp-relative, is declared
    `__attribute__( ( section( ".data" ) ) )` (`volumeNum` in `mcard.h`).
  - `-g` doesn't change code; it gives every function its own section, as in retail.
  - **Where an order difference comes from.** The scheduler breaks a tie between ready instructions by
    deadline, then successors released, then critical path, and on an exact tie keeps the earlier one
    (recovered from MW 3.0.1 b210 by github.com/Raikaru/mwccps2-debugger; our 2002 build agrees on that repo's
    `scheduler_ready_tie` A/B, not proven further). So same operations in a different order usually come from
    the frontend's evaluation order, not the scheduler: look at helpers, expression shape and statement order.
    First suspects by what differs: same operations, different order: evaluation order or block construction;
    same order, different registers: live ranges or coloring; different extensions: types, casts, parameters;
    different block order, or a branch that lands in another block: control-flow shape; only relocation fields:
    symbol or address identity.
  - **Retail works a value out again where ours keeps it (or the reverse).** Found with small probes of this compiler,
    so leads, not proof: a `volatile` asm anywhere in a function ends common subexpressions for the whole function; a
    `ccASSERT` ends them at its place; a value's register priority grows with the inline depth of its uses. Look for
    the genuine helper that explains it (an asm helper the function should use, an accessor at each use, a plain
    member read an existing accessor covers: `game->GetDungeon()`). An assertion or a dead read invented for this is
    a stand-in: `MATCH-PENDING`.
  - **`x = f(); x %= n;` isn't `x = f() % n;`**: the two take different registers. A recorded local nobody uses
    (`int m`, `int ret`) is often the constant or call result the code repeats: give it that value first.
  - **A gap in retail's line numbers can be statements with no code.** Recorded locals nobody seems to use, and a run of
    unused line numbers in `lines` before the first use: constants set there and folded into later expressions
    (`setImageTag`: `dsax = 0; rrw = 16; ...`, then `dsax + i * 16`). Try that before a helper or a neutral initializer.
  - **A constant kept in a register across a call** (`li s0,7` before `ccRand`, then the division by `s0`) can be a local of
    an inline helper, which isn't folded as a literal is (`ccKyviaRndSkill`).
  - **An argument loaded early marks a missing inline helper.** When an argument's load comes out too late and
    nothing else differs, run `permute`: if its best state pre-loads that argument into a temporary the debug
    info doesn't record, the temporary is an inline helper's parameter (MW evaluates a helper's arguments before
    the object or global the helper then reaches). Restore the helper in its class's header, invented name
    marked: `ccLayer::AddActive( z, ... )` (lattice SendPacket), `ccStream::GetChunk( name )` (area01),
    `ccAnm::GetSubst( name )`, `ccDelLight`. Never keep the temporary itself. Where no helper explains it yet,
    the order also moves with compile context (the definition parsed just before a helper): park it
    `OPEN: ... (AGENTS.md, inline context)`.
  - **Float constants loading in the wrong order: the uninitialized byte.** For a float constant built with
    `lui`/`ori` + `mtc1` (`,p` units) the compiler's cost pass never writes the node's "contains a call" byte,
    which makes code generation evaluate that operand first. In the original compiler the byte holds whatever the
    heap held from earlier functions, so retail's float-load order records an accident of its build that no source
    spelling decides. The patched compiler clears the byte, except in the functions `config/uninit/<unit>.tsv` lists,
    whose constants (numbered as `uninit` numbers them) take the flags retail's bytes show. When float loads come
    out in the wrong order and nothing else differs, run `uninit -w UNIT SYMBOL`: a set that makes the body exact
    goes into the unit's table, and the function counts (UNINIT-TABLE ruling, Code-rules profile). Never fit source to
    the byte, and never use a row to settle a difference with any other cause. A typed `static const float`
    (`fPI`, `calc.h`) is a different load: use it only where `uninit` shows the order doesn't hang on the byte.
  - **`a2` where our build uses `a0`, before a float-to-int conversion: the helpers' register record.** The
    compiler records which integer registers its runtime helpers take arguments in, treats every call to such a
    helper as reading all of them, and never clears the record, not even for the next file of the same run. After
    one double-precision or 64-bit multiply/divide helper (`dpadd`, `_dpfgt`, `__muldi3`: `a0` and `a1`), every
    later `fptosi`/`fptoui` call in the run keeps temporaries out of `a0` and `a1`. A retail function earlier in the
    unit that calls one sets the record by itself: write or unpark that function first. Where no surviving
    function does (`waterUVModifi` is the first of its unit), the unit was compiled with the record already set, by
    an earlier file of the run or a function the linker dropped, which no source shows: it goes into
    `config/helper-regs.tsv`, and the Makefile builds it with a compiler that starts that way. `helperregs UNIT`
    shows what the record changes. Never add a function or an expression to set it.
- **Compile units: four of them hold other `.cpp` files.** Retail's debug info has one compile unit for each group
  (`dwarf1 units`: a `unit` row, then the functions of every file in it), and `@N` literal numbers run on through
  the group, where a file of its own starts near `@700`:
  - `system/system.cpp` includes, in this order before its own code, sysmem, sysdebug, syshelper, syspad, sysframe,
    sysdl, sysblt, sysview, sysdrawenv, sysaxis, syslayer and syspcm;
  - `system/libcc3d.cpp` includes `shadow.cpp` after its own functions; `system/libccs.cpp` includes `anmctrl.cpp`
    before `MakeAnimeIndex`; `source/gamectrl.cpp` includes `uprollstr.cpp` after its own functions.

  The build does the same: the including file has the `#include "x.cpp"` lines, and `config/groups.tsv` lists each
  included file with the file that includes it. An included file has no object and no `config/flags.tsv` row of its own;
  every tool still takes its path (`match system/sysblt.cpp` builds `system.o` and lists that file's functions). Inside
  a group the compiler can expand any function defined earlier in it, and types, statics and `static inline` helpers are
  shared: one definition for the group. A lane that owns one file of a group owns the whole group.
- **What `-inline auto` expands** (read from the compiler, `0x4660c0`): a function defined earlier in the unit, with at
  most **15 statements** (an implicit return may count; labels and empty statements don't) and at most 1 KB of locals. So
  when retail calls a small earlier function and ours expands it, the original spelling had more statements: two
  assignments where ours has one with a comma (`ccHeapFree::SearchFree`), and the reverse when retail expands and ours
  calls. A function defined after its caller is never expanded: check the order of the definitions against retail's
  addresses first (`ccView::SetFrame`). Never use `#pragma auto_inline` or `dont_inline` to settle it: `MATCH-PENDING`.
- **SCE SDK libraries** (ee-gcc 2.9x): prebuilt library code, linked from the original bytes, not decompiled,
  not counted. Metrowerks' own library (kind `msl`: `std::vector`, the `std` exception classes, and the double and 64-bit runtime helpers): the
  same.
- Disassembler: `tools/binutils/mips-ps2-decompals-objdump`. Downloaded toolchains live in `compilers/`,
  `tools/bin/`, `tools/binutils/`, `tools/permuter/`, `tools/ghidra/` (Ghidra with its own JDK 25); none is ever committed.

## Project adapter

All commands run from the repository root. Tools are C (`tools/src/`, built by `make tools` into `tools/build/`).

| verb | command |
|---|---|
| `build` | `make -j12` (every unit in `src/`, plus the tools); `tools/probe/pin_check.sh` confirms the compiler build |
| `match <unit>` | `tools/scripts/match [-n] source/area01.cpp [-v] [-s SYMBOL]` (lists each function that differs and counts the rest; `-n`: the parked bodies too, built into `build/parked/`, never into the default objects, with a parked function that matches listed, ready to unpark; a body still holding `// TODO` is left out of that build (`tools/scripts/written`), so its callers call it as they will once it is written; `-s`: one function; `-v`: every function, with word tables; `make EXTRA=...` adds trial flags, and a change of them rebuilds every object; `census:` lines follow when a function's locals differ from retail's) |
| `diff <function>` | `tools/scripts/diff [-n] [-r \| -p] [-a \| -c N] source/area01.cpp SYMBOL` (retail left, compiled right; `*` marks each word fcheck rejects, with its reason; only differing words with 3 rows of context unless `-a`; `-n` as for `match`. When the sizes differ the two sides are lined up by content first (`tools/src/align.c`): `<` only in retail, `>` only compiled, `~` a branch that lands elsewhere; `-p` compares row by row anyway. **`-r` ignores register names**: what is left is structure. Look at it first on any wall of more than a few words: hundreds of differing words are often one or two misplaced loads and the renaming that follows; the last line names the wall's class in `wall-identifier`'s routing order: call set, control flow, size/frame, register/schedule) |
| `variants <unit> <function>` | `tools/scripts/variants source/area01.cpp SYMBOL [SPEC]` (several spellings of a function at once, up to 24: compiled side by side from scratch copies, `src/` never touched, words listed fewest first, with the unit's other functions a variant breaks or makes match; the whole batch is one stall round. A matched function works too: is a plainer spelling enough? `variants -d UNIT SYMBOL` tries the orders of a parked function's local declarations, every run of them, inner blocks' too: the debug info's, both reversed, the source's with only its non-arrays reversed (the order that closed most BOOK pages), each run by itself, each local first and last. `variants -w NAME [-d] UNIT SYMBOL [SPEC]` writes that one variant into `src/`, unless it breaks a match: use it instead of editing the winner in by hand. SPEC, or standard input, is `@@ NAME` lines each followed by `<<<<` old text `====` new text `>>>>` replacements; `<<<< include/source/x.h` tries a header change, several headers in one variant too. **Instead of a script that builds the SPEC:** a first section `@@ *` holds replacements every variant starts from; a line `...` alone in the old text stands for the lines up to the text after it, and in the new text puts them back (a long block needs only its first and last lines); `<<<< all` replaces every occurrence in the parked block. A variant written with `-w` writes the headers it changes too: in a lane, only ones the lane owns. Use it instead of a script of your own) |
| `locals <unit> <function>` | `tools/scripts/locals source/menu.cpp SYMBOL` (each local's register or stack slot, retail beside compiled, `*` where they differ: on a register wall, look here before the word table. It names the locals that swapped) |
| `lines <unit> [<function>]` | `tools/scripts/lines source/menu.cpp SYMBOL` (**the original's statements**: retail's debug info records the source line of each instruction, and so do our objects. One row per line of the original that holds code, in source order, beside our lines whose code lines up with it. `J`: one retail line holds several of our statements, so an inline helper is called there (its code is filed under the calling line) or an `if` is written on one line. `S`: several retail lines share one of ours, so our statement was two or more (`r = f(); r /= 100.0f; r -= 0.5f;` for one expression: split it as retail did); when ours is a call of an invented helper, that code was never a helper's. `O`: another order. `-`: a statement one side lacks. The line numbers themselves differ and say nothing. `-a`: every instruction with both line numbers. `lines -s [UNIT...]`: every written parked function by its leads, strongest first; `lane start` writes it for the lane into `build/lane-lines.txt`. Without a function: the unit's functions in source order with their first and last line, which shows where a gap has room for helpers) |
| `declorders [UNIT...]` | `tools/scripts/declorders [-w]` (`variants -d` over every parked register/schedule function, unattended; `-w` keeps the best order in `src/` and climbs from there; results in `build/declorders.tsv`. The orchestrator runs it, on a branch in a free slot, after a wave) |
| `disasm` | `tools/scripts/disasm [-c] SYMBOL [OVERLAY | UNIT]` (UNIT for a static function whose name two units share; `-c`: compact, half the size, for reading; each relocated word annotated `<- TYPE symbol`, overlays included; ends with every `@N` literal the function reaches decoded: strings, float constants, switch tables with cases as `func+0xOFF`; `tools/build/lit iso/SLUS_202.67 build/xref.tsv OVERLAY ADDR...` decodes any retail address) |
| `decompile` | `tools/scripts/decompile SYMBOL...` (Ghidra 12.2 + ghidra-emotionengine-reloaded's R5900, `main` and every overlay, overlays labelled from `config/functions.tsv` and the ELF's symbols; a first draft only, see Repository hygiene; the first use of each image imports and analyzes it into `build/ghidra/`, several minutes; it prints a saved draft from `build/drafts/` when one exists, `-f` runs Ghidra anyway). `decompile -u [UNIT...]` drafts every function not yet matched into `build/drafts/<unit>/<symbol>.c`, unattended |
| debug info | `tools/build/dwarf1 func iso/SLUS_202.67 SYMBOL` (signature, locals and their registers), `dwarf1 type iso/SLUS_202.67 NAME [--all]` (layout; `--all`: every unit's definition, for unit-private types), `dwarf1 var iso/SLUS_202.67 NAME` (a global or file static: type, address, every unit that records it, with that unit's own declaration where it differs) |
| `dump` | `tools/build/dump iso/SLUS_202.67 NAME [OVERLAY]` (a retail global, file static or static local as a C initializer, read through its recorded type: members named, enums by name, strings and pointer targets resolved); `dump iso/SLUS_202.67 -a ADDR TYPE [COUNT] [OVERLAY]` (the same for any address; TYPE is a recorded type or `char`, `s8`, `u8`, `short`, `u16`, `int`, `u32`, `hex`, `long`, `u64`, `float`, `double`, `str`, `ptr`). Never write a script that unpacks the images |
| `helpers WORD...` | `tools/scripts/helpers clut anm` (the inline helpers `src/` and `include/` already have whose name, signature or body holds every word: search here before inventing one; `helpers -d`: helpers with the same body in several files, to move into the header their type lives in) |
| `xref` | `tools/scripts/xref SYMBOL [UNIT]` (every retail function that refers to a function, global or vtable, by its relocations; the whole table is `build/xref.tsv`: overlay, address, type, symbol) |
| `put <unit>` | `tools/scripts/put source/area01.cpp [FILE]` (writes parked functions into a unit: `@@ SYMBOL [NOTE]` lines, each followed by the whole function; no body: only the park note changes. Nothing is written unless every section names a parked function) |
| `flags <unit>` | `tools/scripts/flags source/area01.cpp [FLAGS...]` (the unit under each set of optimization flags this project uses: functions matched, functions lost, words unpaired; writes nothing). `flags -w UNIT "FLAGS" "EVIDENCE"` writes that unit's row of `config/flags.tsv` and no other: never edit the table with `sed` |
| `class` | the class's header in `include/`; vtable: the `__vt__<n><Class>` symbol's `R_MIPS_32` relocations, in slot order |
| start a unit | `tools/scripts/scaffold source/area01.cpp` (every function parked, with banner, declaration and original locals; a name the debug info lists twice in one scope (an inner block's, flattened) and a reference local are left as comments; a type from a header the unit lacks gets that header's `#include`; the parked build compiles) |
| `unpark <unit> SYMBOL...` | `tools/scripts/unpark source/area01.cpp SYMBOL...` (moves matched functions out of `NON_MATCHING`, dropping park notes and register notes); `unpark -a [UNIT...]`: every parked function that now matches, except blocks marked `MATCH-PENDING`; each is confirmed in the default build and left parked if it matches only beside other parked bodies. Either form names the ones that hold a local retail lacks: those stay `MATCH-PENDING`, park them again |
| `park <unit> SYMBOL NOTE` | `tools/scripts/park source/area01.cpp SYMBOL "OPEN: N of M words, register/schedule: ..."` (the reverse of `unpark`: puts a function a header or helper change broke back into its `NON_MATCHING` block; `N of M`, those letters, becomes today's count) |
| `census [UNIT \| OBJ...]` | `tools/scripts/census` (`census -p [UNIT...]`: the parked bodies: one listed there has another body than retail's; fix its variables first, a register search can't help it. Then: each compiled function's locals, every scope, against retail's debug info: `not in retail` is an invented local and makes the function MATCH-PENDING in `report` and `check`; `retail only` is a local the source lacks or names differently: advisory, fix it); `dwarf1` reads our objects too |
| `check` | `tools/scripts/check` (every merge check in one short summary: headers, vtable pointers, rule findings, census, parked-but-exact functions, parked bodies that don't compile, park notes missing or stale, the helper-regs table and the rows it lacks, `uninit` rows of functions that don't match, data, gate, both numbers, targets no unit writes, `xcheck`; needs a committed tree) |
| `walls` | `tools/scripts/walls [UNIT...]` (every parked function: words differing, `diff`'s class or `unwritten (empty body)`, the reason on its `#ifdef` line, and whether that note is missing or quotes a stale word count; grouped by class, into `build/walls.tsv`: for planning wall lanes; `-w` writes today's count into each stale note, or over the letters `N of M`: never count by hand, but read the note's reason again) |
| `clones [-m MIN%] [UNIT...]` | `tools/scripts/clones source/effect2.cpp` (each unmatched function whose code nearly repeats another function's, by shared runs of opcodes, matched relatives first: port that body; `open` relatives: write one, then port it. A lead, never evidence. For planning lanes and at the start of a new unit) |
| `globals` | `tools/build/globals iso/SLUS_202.67 config/functions.tsv` (every global: the unit that defines it, inferred from the data layout, its declaration, address, evidence); `tools/scripts/declare-globals` puts the missing externs in those units' headers |
| `gate` | `tools/scripts/gate` (clean rebuild, every compiled function checked, image hashed; needs a committed tree) |
| `data` | `tools/build/fcheck -q -d OBJ...` (each defined data object against retail's; globals defined twice) |
| `report` | `tools/scripts/report` (both progress numbers; its byte count equals the gate's bytes from source, and a difference between them is a tool bug) |
| `progress` | `tools/scripts/progress` (rewrites `docs/progress.svg`, the README's progress map, from `tools/src/progressmap.c`: every function a box sized by its bytes, grouped by unit; it stops if its totals differ from `report`'s; it also rewrites the README's figure blocks (`<!-- figures:begin NAME -->`) from `report`, `walls` and the data check; it states that the images are identical only for a commit the gate passed, and runs the gate itself when that commit isn't the current one; run it after `check` passes on `main`) |
| `lane` | `tools/scripts/lane start [--stall N] SLOT NAME UNIT...` (slot 1-3: branch from `main`, drafts linked, `build/lane-functions.tsv` and a summary of the lane's functions: address, symbol, size, state; their relatives by `clones` in `build/lane-clones.txt`; a unit of a compile-unit group brings the whole group); `lane merge SLOT [--accept SYMBOL...]` (rebase onto `main`, else merge it, `config/flags.tsv` and `config/helper-regs.tsv` row by row (`tools/scripts/merge-rows`); refuse a change to another unit's row of `config/flags.tsv`, list the other files changed outside the lane's units; `make`, `walls -w` (stale word counts, in a commit of its own), `check`, regression gate: a function matched on `main` that is not matched in the lane blocks the merge unless named in `--accept`; then fast-forward `main`, park the slot, delete the branch); `lane push` (scans the outgoing commits for local paths and symlinks, then pushes `main`). Run from the main checkout |
| `rules [<files>]` | `tools/build/rules FILE...` (R1, R2, R4, R17, R18 as [match] findings, the rest as advisories; under R17 also what no body needs: a `#pragma` that steers the compiler, `if ( 0 )`, `( 0, x )`, `(void)x;`, an empty block that isn't a loop's or followed by `else`; R13 is not checked here: `vptr` checks where each vtable pointer sits, not which virtuals the vtable lists) |
| headers | `tools/scripts/headertest` (headers compile; sizes, layouts and mangled names against retail; `check` fails unless every one agrees. It makes its retail tables, `build/headergen/`, the first time) |
| `xcheck` | `tools/build/xcheck [-v] iso/SLUS_202.67 OBJ...` (an independent judge: shares no code with `fcheck`, reads the ELFs itself and decides from raw bytes; every compiled function must agree with retail, and `check` fails if its count differs from the byte-matched count; `UNVERIFIED` is a form it doesn't model, never a match) |
| `vptr` | `tools/build/vptr [-v] iso/SLUS_202.67 HEADER...` (each class's vtable pointer against the offset retail's constructors and destructors store the vtable at; run over `include/` and `src/` by `check`, which fails on a misplaced one) |
| `uninit` | `tools/scripts/uninit [-w] [-j N] UNIT SYMBOL [SET]` (`-l`: list the float constants): lists the constants from the unpatched compiler under `gdb`, then tries sets of them through the patched one, to show whether a body's float-load order is only the uninitialized byte. `-w` writes a set that matches into the unit's table, `config/uninit/<unit>.tsv` (one row: symbol, set), which the patched compiler applies in every build; `-t UNIT SYMBOL SET` writes a trial set though the body doesn't match yet, so that `diff`, `lines` and `variants` show what else is wrong (`-t UNIT SYMBOL -` takes it out: do that before parking, `check` fails on one left behind); `-j N` caps the parallel compiles (default: half the CPUs) |
| `helperregs [-s \| UNIT...]` | `tools/scripts/helperregs` (no argument: checks every row of `config/helper-regs.tsv`, as `check` does: `ok`, `open` or `STALE`; `-s`: every unit built with and without the helpers' register record, listing each function it makes exact, brings closer or breaks) |
| `permute` | `tools/scripts/permute source/enemyT.cpp action__8ccEnemyTFv` prepares `build/permute/SYMBOL/` (base.c, compile.sh, target.o, objdump.sh, settings.toml); search with `tools/scripts/permuter build/permute/SYMBOL -j8 --better-only` (runs the git-ignored clone in `tools/permuter` with a `toml` stand-in: no module to install). The C++ body is permuted as C: C++-only tokens (`A::b`, `new A`, `delete`, constructor return type, a reference parameter `T &x` as `permuter_ref(x)`: a few random passes then fail on its type and are skipped; a local with constructor arguments, `T x( 64 );`, as `T permuter_obj_x;`; `sizeof( T )` before an operator) go in as aliases that compile.sh defines back, members and called functions are declared to the parser only. pycparser reprints expressions with extra parentheses, which MWCC can compile differently (enemyI's base: 32 words, source: 35): re-apply every candidate to the real source and check it with `match -n`. A score of 0 is a candidate, not a match. `tools/scripts/overnight [HOURS]` (`-p`: prepare only) runs the search unattended, without AI, over every parked register/schedule wall: results in `build/permute/overnight.tsv`; a rerun resumes, skipping walls already searched unless their word count changed or the search failed (`-f`: start fresh), and it cleans up at its end or on Ctrl-C: folders of closed functions and of searches that found nothing, scratch files, and full sources below the three best outputs go; every diff of an open function stays (`overnight -c`: clean up only, e.g. after applying a review's matches); `overnight -r` reviews the results still parked, plainest first: spelling-only changes (apply to the real source and check), macro or helper leads (restore the real one, invented name marked), then outputs resting on permuter devices (`new_var` temporaries, `(0, x)`, masks, `if (1)`: R17, never source) |

`config/functions.tsv` is the function table (overlay, address, size, unit, kind, name, symbol), generated by
`tools/build/dwarf1 units iso/SLUS_202.67 > build/units.tsv`, then `tools/build/functable iso/SLUS_202.67 build/units.tsv
config/original-asm.tsv`; regenerate, don't edit.

### What fcheck checks

Per function: every unrelocated word equals retail; every relocated word has a retail relocation of the same type
in the same place, equal bits outside the field, and the same referent: a named target by name and addend, an
anonymous `@N` literal (string, float constant) by its bytes. A function's static local (`mag01$752`) is compared, in code and in the data check, by name up to its `$N` counter: MW numbers it by what the unit compiled before it, which no source spells. Sizes must agree. Inside an anonymous referent, a word the object relocates (a switch table's case addresses) is
compared by where it points. A word relocated against a linker-defined symbol (`__static_init`, or an absolute
such as `_stack_size`, which retail's table lists as undefined with its value set), which retail resolved without
leaving a relocation, is rebuilt from that symbol's retail value. A `HI16`/`LO16` pair against a VU1 microprogram label (`mc_DrawTri`, `mc0_CheckBoundingBox`, `mc02_Start01`: undefined with value 0 in retail's table too) takes its addend from retail's pair: the offset into the microprogram is a VU address the VU loader fixes up, which no source spells (`xcheck` applies the same rule). A function the object defines and the table
doesn't list is `SKIP`ped: a weak inline copy retail's linker dropped (`__dt__9ccGimmickFv`, a destructor no
vtable names). `fcheck -v` prints the word table.

## The byte gate

**Ruling: code + data.** The gate hashes the loaded images (the ELF's `main` segment and each whole `.PRG`)
against `config/gate.sha1`. Each image is rebuilt from the compiled objects (fcheck applies their relocations with
retail addresses), falling back to retail bytes where no source exists yet. Every function compiled by the default
build must match, so unfinished work stays parked. Debug sections are evidence, not gated: layout changes are
free (they would matter only in a unit that embeds `__LINE__`; none written so far does).

Blind spots:
- the image is rebuilt by fcheck, not by the original linker: link order and section placement aren't proven
  until a real link exists;
- data is not yet placed into the image. `fcheck -d` (run by the gate) checks every named data object the
  build defines against retail's object of the same name: its bytes, and each pointer in it by target or, for a
  literal, by content (an uninitialized object: its size, and that retail's is zero). A global defined by two units fails it. Where the data sits is not proven yet.

`banked` means the gate printed `GATE OK`. Report only from that line.

## Code rules

The catalogue is `decomp-code-rules` (`references/rules.md`). Two laws always apply:

1. **The bytes win.** A change made for style must not change what the compiler emits. When a style rule and the
   bytes disagree, keep the bytes and write `// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the code; the
   function counts. A plain spelling the bytes need (`Ax = Ax - Ax2` where `-=` reloads) is no exception: a
   comment saying why is enough.
2. **Identical bytes alone are not a match.** A function counts only when it also passes every [match] rule: R1
   (one type, one declaration), R2 (one `extern` per global, in its header), R4 (no fixed-offset casts), R13 (real
   vtables), R17 (no fake code: probes, dummy locals, `volatile` carriers, dead stores, steering casts or blocks),
   R18 (assembly, as ruled below). `rules` checks what a parser can; `census` catches invented locals; the rest is
   the reader test at review. A byte-exact body that fails one stays parked with `MATCH-PENDING: <rule, reason>`
   on its `#ifdef` line: kept, listed by `walls`, not counted. Naming (R7) is not required for a match.

Progress is two numbers, from `report` (or `check`): **matched under the rules** (the headline) and **bytes
matched**. Scores are per function: `fcheck`'s differing-word count, shown by `diff` and `walls`. No per-function
history is kept; a lost match is recovered from git.

## Code-rules profile

| item | this project |
|---|---|
| dialect (R22) | Metrowerks C++ (2002): no `nullptr`, `auto`, `enum class`; `long` is **8 bytes** (EE), `u_long128` 16; enums 4; `bool` 1 |
| naming (R7, R8) | original names from symbols and debug info, verbatim (`ccMenuWindow`, `WORLD_MAN`, `m_` and bare members as recorded); invented names only where nothing is recorded, marked as invented |
| layout (R23, R32, R33) | **Ruling: id Tech 4 C++** (`style-defaults.md` Table 2): Allman braces, 4-space indent, spaces inside non-empty parentheses (`Foo( a, b )`, `Foo()`, `if ( x )`), the pointer on the name (`ccChar *ch`), the multi-line `/* ==== Name ==== */` function banner `scaffold` writes, 79-column soft limit. C functions with no parameters are `( void )` (R25) |
| placeholders (R7) | `FUN_`, `DAT_`, `sub_`, `unk_`, `local_`, `param_`, `field_0x`, `var\d+`, `iVar\d+`, `uStack` |
| name evidence | `.symtab`, DWARF 1, vtable relocations, strings |
| line information | in retail, not gated |
| parking | `#ifdef NON_MATCHING` around the whole function; exempt from R37; `scaffold` writes it. A written body says why it is parked, on its line: `#ifdef NON_MATCHING // ADDR SYMBOL OPEN: N of M words, <class>: <what differs>`, measured, no history; a byte-exact body that isn't a match yet (stand-in helpers, a local census retail lacks) says `MATCH-PENDING: <rule, reason>`. An empty scaffold body needs no note. `walls` and `check` list notes that are missing or quote a word count that is no longer true: update them when you touch the unit |
| rule changes | R17: a member the retail debug info itself names `pad`/`pad0` is original (its comment says so) |
| UNINIT-TABLE ruling | A function whose only difference from retail is the float-load order the uninitialized byte decides counts once its `uninit` set is a row of its unit's table, `config/uninit/<unit>.tsv` (Toolchain). The row restores a value retail's build had by accident; the source stays ordinary. A row is evidence, like a park note: only the set `uninit` found for a body whose source is otherwise right. A lane writes its own unit's rows (`uninit -w`); the orchestrator reviews them at merge like any source. `report` prints how many matches rest on the tables. A function that matches with the byte cleared needs no row |
| HELPER-REGS ruling | A function whose only difference from retail is the helpers' register record (Toolchain) counts once its unit is in `config/helper-regs.tsv`, with a row naming the function. A unit goes in only when setting the record makes a function exact or removes most of its difference, breaks none, and no retail function earlier in the unit sets it. The source stays ordinary. The orchestrator owns the table; a lane reports a unit that needs it. `report` prints how many matches rest on it |
| UNIT-DECLARATION ruling | The user's exception to R2: a `.cpp` may declare a global itself, instead of including the header that declares it, only where retail's debug info records another declaration of it for that unit than the header's (`dwarf1 var` prints each unit's own where it differs) and the bytes need it. It is written as that unit recorded it, with `// RULE-EXCEPTION: R2, UNIT-DECLARATION: <global>.` and the evidence at most four lines above. `rules` lists these as advisories, and any other `extern` in a `.cpp` stays an R2 [match] finding; whether the evidence is real is checked at review. Now: `hdSynPortVol` in `NameEntry.cpp` |
| PROVISIONAL-PRAGMA ruling | **Provisional, may be revoked.** `#pragma schedule off ... reset` counts only around the definition of an inline function whose retail copy is a merged, unscheduled one (kind `inline`), in a `.cpp`, with `// RULE-EXCEPTION: R17, PROVISIONAL-PRAGMA: <functions>` right above it. Evidence: in the `-O4,p` engine units retail leaves the merged copy of an inline function unscheduled, while everything around it is scheduled (one exception, `~ccMorpher`); game units (`-O2,p`) need no pragma: every copy there matches from plain source. Nothing shows the original source had the pragma. `rules` lists these as advisories (any other `#pragma schedule off` is an R17 [match] finding) and `report` prints how many matches rest on it. To revoke: set `PROVISIONAL_PRAGMA` to 0 in `tools/src/rules.c`; they become `MATCH-PENDING`, with source and bytes unchanged |
| PROVISIONAL-VOLATILE ruling | **Provisional, may be revoked; must be reviewed again.** A local `volatile short` counts only where it holds a 16-bit angle between a float conversion and its use, in a function of a `.cpp`, with `// RULE-EXCEPTION: R17, PROVISIONAL-VOLATILE: <functions>` within ten lines above it (one marker for each such local, naming every function whose match rests on it, callers of an inline helper included). Now: `RAD2DEG`, `DEG2RAD`, `ccAnmCtrlRot_SetCtrl`, `CLOUD::SetPos`, `CLOUD::Move`. Evidence: retail stores the short to its own stack slot and reloads it at once (`sh`/`lh`), in four units; its debug info puts the two recorded ones on the stack; no spelling without `volatile` found so far gives the round trip. Nothing shows the word itself: MW leaves `volatile` out of the debug info. A new function needs the orchestrator's review before it joins the list; `volatile` anywhere else stays an R17 [match] finding. **Review:** the user wants this looked at again later, against the project's goal (the original source, not only its bytes) and the other rules, R17 first: do it at the latest before the project is called complete, and as soon as another cause of the round trip turns up (then the source changes and the ruling ends). `rules` lists the functions as advisories and `report` counts them. To revoke: set `PROVISIONAL_VOLATILE` to 0 in `tools/src/rules.c`; they become `MATCH-PENDING`, with source and bytes unchanged |
| R18 ruling | **The user's R18 as written (`decomp-code-rules`): assembly is not source, with two exceptions.** (1) *Original helpers*: an inline-asm helper the evidence shows the original had is allowed inside otherwise-C functions; those functions are listed and counted. Nothing limits it to an instruction class (the VU0 set, `sq $zero`, `ccASSERT`'s nop are all such helpers); what counts is the evidence. Here a helper counts when: it is a macro in a module header under `include/`, one per operation (look for an existing one first), operands passed through constraints; a `// RULE-EXCEPTION: R18, ...` comment block sits right above the `#define`, giving the retail evidence (the instruction, how many sites and functions carry it, the probe showing no C spelling reproduces it, why a `volatile` is there if it is) and the invented name marked. `rules` checks the location, the marker and that the template holds real instructions, and lists users as R18 advisories; whether the evidence is real is the reviewer's call at merge. (2) *Original assembly*: a function the evidence shows was written in assembly (`functable` gives an assembly unit's functions, and the ones `config/original-asm.tsv` lists, kind `asm`; `crt0.s` has none) is `ORIGINAL-ASM`: listed, counted neither way. **Never:** assembly in a function body or a `.cpp`, or assembly used to steer registers, order or branches or to get past a wall (no retail evidence of the helper): park the function. If a C spelling of a helper turns up, the macro changes and every user follows. *VU0 macro-mode functions* (`_SetLWMatrix`, `_ccCheckBoundingBoxEx`, and any like them: `vmula`/`vmadd`, `vcallmsr`, `ctc2`/`cfc2`, `bc2t` polling inside an otherwise-C function): MWCC has no C spelling for these instructions, so the original necessarily had inline assembly there, and exception (1) applies. Each helper is one operation the reader can name (load a matrix into VF registers, multiply by it, start a microprogram, wait for VU0), shared with every function that does the same; a macro that holds a whole function body, or one that exists only to fix a register or an order, is assembly in disguise: park the function |

## Headers (`include/`)

Bootstrapped by `tools/src/headergen.c` and verified by `tools/scripts/headertest`; **maintained by hand from
here** (regenerating would overwrite hand work). One header per module, `include/<dir>/<unit>.h`, plus
`include/sdk/sce.h` (SCE declarations reconstructed from the debug info: no SDK headers are available).

What the debug info can't tell, and how it was resolved:
- **class vs struct, access:** not recorded. Plain data is `struct`, the rest `class`, all public.
- **Parameters:** types come from the mangled names (the debug info drops `const` and unused parameters); names
  from the debug info. An unnamed parameter is one the debug info didn't record. C functions (`mwUtils_PS2.c`)
  have no mangled names: their parameter types are the debug info's, so a lost `const` there can't be seen.
- **vptr position:** MW puts the vptr where the first virtual is declared among the data members. A class that
  introduces virtuals declares them where retail's constructor stores the vtable address; `vptr` checks every
  such class against retail's stores. A 4-byte gap in the offsets is a hint only (it can be alignment padding),
  and an alignment attribute that keeps members in place with the virtuals elsewhere is wrong.
- **VU types:** a `float[4]`/`int[4]`/`float[4][4]` member whose retail offset needs 16-byte alignment is
  `sceVu0FVECTOR`/`IVECTOR`/`FMATRIX`. One at a 16-aligned offset by luck stays `float[4]`: change it only with
  evidence (sibling members, `lqc2`/`sqc2` VU0 quad loads on it in the code).
- **Unknown ranges** keep `unk_<offset>` placeholders (R27). **Unit-private types** (one name, several layouts:
  `S`, `packet_*`) are defined in their own unit, as R1 allows; `build/headergen/report.txt` lists them.

## Workflow

1. Pick a unit; `scaffold` it if it has no source yet.
2. For each function, in binary order: read `disasm`, `lines` (once a body compiles: how many statements the original has
   and which code belongs to each), `dwarf1 func` (locals, their registers: the local census
   is **complete**: MW records every local of every scope, inner blocks flattened into one list (two `int i`
   from two loops show twice); a function retail lists with no locals had none, so a local the source adds is
   invented, even inside a `case` or loop block (`census` checks it). MW records **no** entry for an inlined
   helper's locals and parameters, a local never used, one assigned straight from an inline call's result, or a small
   array or struct it promotes to registers (two members loaded on one retail line can be such a struct copied whole): so a value retail computes with no local to hold it usually lives in an inline
   helper, and a local retail does record was used. When that use left no trace in the bytes, declare it with a
   neutral initializer (`int cnt = 0;`, or the cast of the parameter it names) and a comment saying the debug info
   records it and nothing reads it; a specific guessed value (`n = maxX - 1`) is invention: MATCH-PENDING; the listing runs from
   the last declared to the first, so declare them in its reverse; a local recorded in `v0` while the code keeps it in a
   saved register was set from an inline function's result), callers and callees through the relocations.
3. Write the body inside its `NON_MATCHING` block; iterate with `match -n UNIT` and `diff -n` (`put`
   writes several bodies at once).
4. When `match -n` lists it as `MATCH`: move the function out of the `#ifdef` (`unpark`), drop the scaffold's register
   notes on the locals (`// v0`, `// sp+80`: working evidence, not source), commit, run `rules`, then finish the
   source (`matcher`, "Finish the source").
5. When it stops improving: `diff -n -r` for its structure, then classify it from `diff`'s last line (`wall-identifier`) and fix the earliest class that
   differs: call set, then control flow, then size/frame, then register/schedule. Look for a missing helper
   (`helper-recovery`; `helpers` finds the ones that exist) before anything else; `permute` only a register/schedule residue.
6. Stop when the remaining difference is bounded by evidence: leave the body parked with its measured note
   (Code-rules profile, "parking"). A wall is a written body whose last difference no source spelling has
   explained yet; an empty body is unwritten work, not a wall.
7. A header change (a member retyped, a missing declaration) goes in the module's header; check with
   `headertest`, and run `build` (the change reaches every unit that includes it: inline context moves). Shared
   headers belong to the orchestrator during parallel lanes (Lanes). Most globals are already declared (in the defining
   module's header, placed by `declare-globals`); `build/globals-left.txt` lists the ones that aren't, and why.

### Which tool, when

The step on the left has a tool: use it rather than reading by hand or writing a script.

| at this point | run |
|---|---|
| starting a unit | `clones UNIT` (a lane has it in `build/lane-clones.txt`): port a matched relative before writing from nothing; `census -p UNIT` if it already has parked bodies |
| first bodies compile | `flags UNIT`, then `flags -w` |
| a long function | its draft in `build/drafts/`; `disasm -c` for reading |
| what a table, string or constant holds | `dump`; `lit` for an anonymous `@N` |
| what an argument or a return value means | `xref SYMBOL`, then read a matched caller |
| before writing any inline helper | `helpers WORD...`; `lines` says whether the original called one there (one retail line, not several) |
| a body differs | `diff -n -r` (structure) first, then `lines` (are these the original's statements?), then `locals` (which locals swapped), the word table last |
| two or more spellings to try | one `variants` batch, never edit-and-`match` in a loop |
| only registers differ | `lines` until no `S`, `O` or `-` row is left unexplained, `census -p`, `locals`, `variants -d`, then `permute` once the source-shape checklist is done |
| only float constants load in another order | `uninit UNIT SYMBOL` |
| `a2` where ours has `a0`, near a float-to-int conversion | `helperregs UNIT` |
| before parking | every row above that fits the difference has been run; the note says what differs |
| the unit is done | `unpark -a UNIT`, `rules`, `walls -w UNIT` |

## Data

A defined global gets its real definition in the unit that owns it (`globals` infers the unit from the data
layout), with retail's name and type; `fcheck -d` checks its bytes. Compiler-generated data (string pools,
`@N` float constants, switch tables, `__sinit_` records) is the compiler's: no source names it. A `__sinit_` function
comes out once the unit's globals and its includes are right (`namemsg.h` for the desktop messages' tables).

## Inline members the headers only declare

A constructor, destructor or small virtual that retail keeps as a merged copy (kind `inline`, unit `?`, or a unit that is
a header) is written in its class, not declared and left: a nested type's constructor and destructor are the compiler's
own (declare neither), an empty virtual destructor of a derived class likewise, a body goes in the class. In an engine
unit see the PROVISIONAL-PRAGMA ruling. `check` lists the targets no unit writes.

## Lanes

Lanes run in git worktrees at `Decomp-slots/slot{1,2,3}`, next to the main checkout, parked at `main` between lanes.
Every lane runs on Sonnet (Haiku lanes are suspended by the user's ruling).
One lane owns its units: each one's source, its own module header and its `config/uninit/` table, and its row of `config/flags.tsv`
(through `flags -w`). A module header that units outside the lane include is shared: the prompt says whether the lane owns it
(then no match may drop) or the orchestrator does. Every other header stays with the orchestrator: the worker reports a
change it needs instead of making it. A lane starts only on the user's go-ahead. `tools/scripts/lane` starts a lane
(branch, drafts, function list, relatives) and merges it (rebase or merge of `main`, `check`, regression gate, fast-forward,
slot parked, branch deleted).

**Passes.** The orchestrator skill's passes apply to every lane.
1. **Plain matching:** a unit with no source, or a unit's unwritten stubs. Every function gets written; work each one
   until it matches or the remaining difference is bounded by evidence (Workflow, step 6).
2. **Helper recovery** (`helper-recovery`): after the plain pass merges, and on the user's go-ahead like any lane start, the
   same worker is resumed on the open functions and the `MATCH-PENDING` ones. A cause shared by several walls (one missing helper) is worth a lane of its own.
3. **Structural pass**, if still stuck: types and ownership, function boundaries, control structure. Not permutation.
4. **Finishing pass** (`matcher`, "Finish the source") on the lane's matched functions, in its own commit.

Stop when the worker reports no open structural lead. Parked functions (walls, `MATCH-PENDING`, unwritten stubs) get
lanes for passes 2 to 4. A lane may run `permute` on a diagnosed register/schedule residue; `overnight` covers the
rest without AI. A worker prompt holds the slot and branch, "read `AGENTS.md` first", the skill to start with, the
goal and the lane's function list, what the other lanes and the orchestrator own, and the working rules; the checks
run once, at merge. A worker that runs something in the background waits for its completion notice, never with
`tail --pid=$(pgrep -f ...)`: the pattern finds the waiting shell itself. The lane's report is the two numbers and one line per open function.

## Repository hygiene

- `iso/`, `compilers/`, `tools/bin/`, `tools/binutils/`, `tools/ghidra/`, `tools/permuter/`, `build/`, `tools/build/`:
  never committed.
- Worker worktrees symlink `iso`, `compilers`, `tools/bin`, `tools/binutils`, `tools/permuter` and `tools/ghidra` to the
  main checkout. Stage files by
  name (`git add src/... include/...`), never `git add -A tools` or `git add .`: a committed symlink, once merged,
  replaces the main checkout's real directory and deletes the downloaded toolchain.
- Commit messages name the change: `match: ccLayer::Del`, `tools: ...`, `include: ...`.
- Source comments explain the code: markers, codegen constraints, `RULE-EXCEPTION`s, banners, why a block exists,
  the original's quirks. No history, scores, dates or campaign notes (a park note's measured word count is
  evidence, kept current).
- Generated output goes in `build/` (ignored); tool inputs in `config/`.
- Matching work runs no test suites: comparing with retail is the verification. Tooling changes run that tool's
  checks (`pin_check.sh`, `headertest`, the gate). Claim a match only from `match`'s result and `check`'s
  `GATE OK`.
- Running the game in an emulator is allowed when the static evidence (disassembly, debug info, relocations)
  can't settle a question, such as what a value holds at run time. It is a last resort, not a routine step.
- A decompiler (Ghidra or similar) is allowed for a first draft when it saves effort over reading the
  disassembly by hand. Its output is a draft: names, types and locals still come from the debug info, and none
  of its placeholders (`iVar1`, `local_10`) or casts survive into the source.
- Pushing to `origin` (GitHub): only `main`, with `lane push`, whenever `main` reaches a state `check` passes:
  after each lane merge or batch of orchestrator commits. Lane branches stay local. Anything else is the user's call.
