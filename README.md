# .hack//Infection Decompilation

A matching decompilation of **.hack//Infection Part 1** (PlayStation 2, NTSC-U, `SLUS_202.67`, CyberConnect2 /
Bandai, 2002): C++ source that the original compiler turns back into the retail game's code byte for byte,
function by function, written to read like the source the original team wrote. The build uses that compiler with one
documented [patch](#the-patched-compiler).

This repository holds no game data. To build or check anything you need your own copy of the game.

## Status

![Progress](docs/progress.svg)

**In progress.** Figures from the last `tools/scripts/check` on `main`:

<!-- figures:begin measures -->
| measure | functions | code bytes |
|---|---|---|
| **matched under the rules** (byte-exact, and passes the code rules and the local-variable census) | **4,119 of 4,467 (92.21%)** | 2,241,268 (80.49%) |
| byte-exact (including the matches above) | 4,119 | 2,241,268 (80.49%) |
| byte-exact but held back (`MATCH-PENDING`, kept parked) | 40 | |

- **Byte gate:** `GATE OK`, 2,241,268 bytes from source, the same count `report` gives. The ELF's `main` image and all four overlays, rebuilt from
  the compiled objects, hash to `config/gate.sha1`.
- **Data check:** all 2,177 data objects the build defines match retail's.
- **Units:** 187 of 198 have source. The rest still come from the retail bytes.
<!-- figures:end measures -->
- **Independent check:** `tools/build/xcheck`, which shares no code with `fcheck`, reads the ELF files itself and agrees
  with it on every matched function.

The 4,467 targets are the game's own 4,418 functions, plus 49 inline copies the compiler merged. The SCE SDK
libraries (936 functions) and Metrowerks' C++ and runtime library (8) are vendor code: they stay retail bytes, not
decompiled. The images are rebuilt by this project's tools, not yet by a linker, so link order and where the data
sits are not proven.

## What you need

Linux on x86-64, with `bash`, GNU `make`, `gcc`, `perl` and GNU `awk` (as `awk`). Two optional tools need more:
`tools/scripts/uninit` (`python3`, `gdb`) and the permuter (`python3`).

| item | where it goes | notes |
|---|---|---|
| `SLUS_202.67` and `DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` from your own disc | `iso/` | the ELF is not stripped: symbols, DWARF 1 debug info and every relocation are the main evidence |
| Metrowerks CodeWarrior PS2 3.0.1 (build `020123`), from [decompme/compilers](https://github.com/decompme/compilers/releases) | `compilers/mwcps2-3.0.1-020123/` | pinned by `tools/probe/pin_check.sh`; the 3.0 and 2.4 builds fail it |
| [wibo](https://github.com/decompals/wibo) 1.2.0 (`wibo-x86_64`) | `tools/bin/wibo` | runs the Windows compiler on Linux |
| [binutils-mips-ps2-decompals](https://github.com/decompals/binutils-mips-ps2-decompals) v0.10 | `tools/binutils/` | objdump, readelf, as, objcopy |
| [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (optional) | `tools/permuter/` | used through `tools/scripts/permute` and `tools/scripts/permuter`; no Python modules to install |
| [Ghidra](https://ghidra-sre.org) 12.2, its own JDK 25 and [ghidra-emotionengine-reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded) (optional) | `tools/ghidra/` | first drafts, through `tools/scripts/decompile` |

The project's own tools are C, built by `make` with the host `gcc`, and bash scripts around them. Everything in the table is git-ignored and must never be
committed.

## Building and checking

```bash
make -j12
```

```bash
tools/probe/pin_check.sh
```

```bash
tools/scripts/check
```

- `make -j12` builds every unit with source, plus the tools and the patched copy of the compiler
  ([below](#the-patched-compiler)).
- `tools/probe/pin_check.sh` confirms the compiler build.
- `tools/scripts/check` runs every merge check: headers against retail's names and layouts, vtable pointers, code
  rules, local census, park notes, data, the byte gate, the independent check, and both progress numbers. It needs a
  committed tree and takes under a minute.

Working on one unit:

```bash
tools/scripts/match source/area01.cpp
```

```bash
tools/scripts/diff -n source/loaddisp.cpp ccLoadDispTh__FPv
```

`match` compiles the unit and compares each function with retail. `diff` shows retail and compiled code side by
side (`-n`: a parked function's; `-r`: ignoring register names) and ends by naming the kind of difference. [AGENTS.md](AGENTS.md) has the full list of commands, the workflow and every
ruling. Read it before changing anything.

## Layout

| path | what |
|---|---|
| `src/source/`, `src/system/` | the units, mirroring the original tree (`prog\source` game code, `prog\system` engine) |
| `include/` | one header per module, bootstrapped from the debug info and maintained by hand; `include/sdk/` holds SCE declarations reconstructed from the debug info |
| `config/functions.tsv` | every function: overlay, address, size, unit, kind, name, symbol (generated) |
| `config/flags.tsv` | each unit's optimization flags, with the evidence for them |
| `config/uninit/`, `config/helper-regs.tsv` | what the patched compiler is told, with one row per function ([below](#the-patched-compiler)) |
| `config/gate.sha1` | the retail image hashes the gate compares against |
| `docs/progress.svg` | the progress map above, generated by `tools/scripts/progress` with the figures on this page |
| `tools/src/` | C tools: `fcheck` (function and data comparison), `gate`, `xcheck` (an independent byte check), `rules` (code-rules checker), `vptr` (vtable-pointer positions against retail's constructors), `dwarf1` (debug-info reader), `dump` (retail data as C initializers), `mwpatch` (the patched compiler), `align` (content-aligned diff), ... |
| `tools/probe/` | the check that pins the compiler build |
| `tools/scripts/` | the commands: `match`, `diff`, `disasm`, `scaffold`, `variants`, `flags`, `unpark`, `walls`, `permute`, `check`, `gate`, `report`, ... |

Unfinished functions stay in the source under `#ifdef NON_MATCHING` ("parked"). The default build leaves them out,
so it only ever contains code that matches; for those functions the gate falls back to retail bytes.

## What counts as matched

Byte-exact is necessary but not enough. A function counts only when it also passes the code rules: no fake code
that steers the compiler, no assembly beyond the original's own (below), one declaration per type and global, real
vtables. Its locals must also agree with retail's debug info. The compiler records every local of every scope, so a local the source invents
is caught mechanically. Functions that are byte-exact but fail one of these are `MATCH-PENDING`: kept, reported,
not counted.

Two project rulings shape that:
- **Style:** id Tech 4-flavoured C++ (Allman braces, spaces inside parentheses), with original names from
  the symbols and debug info verbatim. Invented names are marked as invented.
- **Assembly:** only where it is evidently original: instructions the compiler can't produce from C++, each in one
  shared helper in a header, with its retail evidence. Most are the PS2 vector unit's. The others are a quadword
  clear (`sq $zero`), a read of `gp`, the end of an interrupt handler (`sync`, `ei`) and the `nop` in `ccASSERT`, the
  game's halt. `tools/build/rules` checks where they are defined and lists every function that uses one. Assembly used
  to steer the compiler or get past a hard function blocks a match.

### The patched compiler

The build doesn't run the original compiler as it came. It runs a copy that `tools/src/mwpatch.c` patches, because two
pieces of the compiler's state can be left over from whatever it compiled before, which no surviving source shows:
- **An uninitialized byte** on float constants, which changes the order they load in. The patched copy clears it, except
  for the constants `config/uninit/` lists.
- **A record of the registers its runtime helpers use**, never cleared between functions or files. The units in
  `config/helper-regs.tsv` are compiled as if an earlier file had already set it.

The first table takes a row only when it settles the function's whole remaining difference; a unit enters the second only
when that makes a function exact, or nearly, and breaks none. The source stays ordinary either way. The patched copy
passes `pin_check.sh` like the original.
<!-- figures:begin rest -->
Today 149 matches rest on the first table, 28 on the second and nine on the provisional rulings under
[Open questions](#open-questions); `tools/scripts/report` prints all three.
<!-- figures:end rest -->

## Open questions

- **Merged inline copies (provisional).** Four of the matched functions (`ccBltData`'s constructor and destructor,
  `ccMmat()`, `~ccCam`, in `libcc3d.cpp`) are byte-exact only with `#pragma schedule off` around them. Retail left 44
  of its 49 merged inline copies unscheduled, but nothing shows the original source had the pragma. They are counted
  for now, marked `PROVISIONAL-PRAGMA` at the code; without them the count is 4 lower.
- **16-bit angles (provisional).** Five more (`RAD2DEG`, `DEG2RAD`, `ccAnmCtrlRot_SetCtrl`, `CLOUD::SetPos` and
  `CLOUD::Move`) are byte-exact only with a `volatile short` that holds the angle. Retail stores that value to the stack
  and reloads it, but nothing shows the original source had the word. They are counted for now, marked
  `PROVISIONAL-VOLATILE` at the code, and will be looked at again before the project calls itself finished; without them
  the count is 5 lower.
<!-- figures:begin parked -->
- **Parked work.** 301 functions are parked: 40 byte-exact but `MATCH-PENDING`, 256 written but not yet matching and
  5 not yet written (four in `libcc3d.cpp`, one in `field.cpp`). `tools/scripts/walls` lists each with its class and reason.
- **Order and registers.** In 136 of the 256 written ones the calls, branches and size already agree with retail; only
  instruction order or register choice differs. Two causes are known: an inline helper of the original that isn't
  restored yet, and compiler state left over from earlier functions (above). The rest are open.
- **Unwritten units.** 11 units have no source yet. `tools/scripts/scaffold UNIT` starts one.
<!-- figures:end parked -->

## How this is made

The matching is done with [Claude Code](https://claude.com/claude-code). [AGENTS.md](AGENTS.md) is its project
guide: the commands, the rulings and the workflow. It builds on a set of decompilation skills (`matcher`,
`orchestrator`, `wall-identifier`, `helper-recovery`, `permute`, `decomp-code-rules`) that this repository does not
contain; see the credits below. Every claim of progress still comes from the tools in this repository, not from
the AI.

## Credits

- [lemiur/Game-Decompilation-Skill-For-Claude](https://github.com/lemiur/Game-Decompilation-Skill-For-Claude)
  (CC BY 4.0): the Claude Code skills this project's method and `AGENTS.md` follow, adapted here with project
  rulings of its own.
- [decompme/compilers](https://github.com/decompme/compilers) (the compilers behind [decomp.me](https://decomp.me)):
  the packaged `mwcps2-3.0.1-020123` compiler this project builds with and is pinned to.
- [sozud/mwcc-decomp](https://github.com/sozud/mwcc-decomp) (CC0) and its companion
  [sozud/mwcc-info](https://github.com/sozud/mwcc-info): decompilations of the Metrowerks CodeWarrior PS2 and PSP
  compilers and the data on their builds, which were the starting point for working out which compiler the game
  needed.
- [decompals](https://github.com/decompals) for [wibo](https://github.com/decompals/wibo) and
  [binutils-mips-ps2-decompals](https://github.com/decompals/binutils-mips-ps2-decompals).
- [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (simonlindholm) and
  [mwccps2-debugger](https://github.com/Raikaru/mwccps2-debugger) (Raikaru), whose findings on the compiler's
  instruction scheduler `AGENTS.md` cites.
- [Ghidra](https://ghidra-sre.org) and
  [ghidra-emotionengine-reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded), used for first
  drafts of functions.

## Legal

This is an unofficial fan project. It is not affiliated with or endorsed by CyberConnect2, Bandai Namco or Sony.
*.hack//Infection* and everything in the game belong to their owners. The repository holds no game data, no
disc images, no compilers and no SDK files: the source and headers are reconstructions written for study, and the
SDK declarations in `include/sdk/` are rebuilt from the debug information in a disc the user owns. You need your
own copy of the game to build or check anything. The tools and build files are MIT-licensed; the reconstructed
source and headers are not (see [LICENSE](LICENSE)).
