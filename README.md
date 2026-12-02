# .hack//Infection decompilation

A matching decompilation of **.hack//Infection Part 1** (PlayStation 2, NTSC-U, `SLUS_202.67`, CyberConnect2 /
Bandai, 2002): C++ source that the original compiler turns back into the retail game's code byte for byte,
function by function, written to read like the source the original team wrote.

This repository holds no game data. To build or check anything you need your own copy of the game.

## Status

**On hold** since December 2026. Figures from the last `tools/scripts/check` on `main`:

| measure | functions | code bytes |
|---|---|---|
| **matched under the rules** (byte-exact, and passes the code rules and the local-variable census) | **601 of 4,467 (13.45%)** | 134,944 (4.85%) |
| byte-exact (including the matches above) | 601 | 134,944 |
| byte-exact but held back (`MATCH-PENDING`, kept parked) | 15 | |

- **Byte gate:** `GATE OK`, 134,160 bytes from source. The ELF's `main` image and all four overlays, rebuilt from
  the compiled objects, hash to `config/gate.sha1`.
- **Data check:** all 499 data objects the build defines match retail's.
- **Units:** 96 of about 190 have source. The rest still come from the retail bytes.

The 4,467 targets are the game's own functions, plus 49 inline copies the compiler merged. The SCE SDK
libraries (936 functions) and Metrowerks' C++ library (8) are vendor code: linked from the original bytes, not
decompiled.

## What you need

| item | where it goes | notes |
|---|---|---|
| `SLUS_202.67` and `DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` from your own disc | `iso/` | the ELF is not stripped: symbols, DWARF 1 debug info and every relocation are the main evidence |
| Metrowerks CodeWarrior PS2 3.0.1 (build `020123`), as packaged by decomp.me | `compilers/mwcps2-3.0.1-020123/` | pinned by `tools/probe/pin_check.sh`; the 3.0 and 2.4 builds fail it |
| [wibo](https://github.com/decompals/wibo) 1.2.0 (`wibo-x86_64`) | `tools/bin/wibo` | runs the Windows compiler on Linux |
| [binutils-mips-ps2-decompals](https://github.com/decompals/binutils-mips-ps2-decompals) v0.10 | `tools/binutils/` | objdump, readelf, as, objcopy |
| [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (optional) | `tools/permuter/` | used through `tools/scripts/permute` and `tools/scripts/permuter`; no Python modules to install |

The tools themselves are C, built with the host `gcc`. Everything in the table is git-ignored and must never be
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

- `make -j12` builds every unit with source, plus the tools.
- `tools/probe/pin_check.sh` confirms the compiler build.
- `tools/scripts/check` runs every merge check: headers, code rules, local census, data, the byte gate, and both
  progress numbers. The gate needs a committed tree.

Working on one unit:

```bash
tools/scripts/match source/area01.cpp
```

```bash
tools/scripts/diff -n source/area01.cpp __ct__11EVENTAREA01Fv
```

`match` compiles the unit and compares each function with retail. `diff` shows retail and compiled code side by
side and ends with the wall's class. [AGENTS.md](AGENTS.md) has the full list of commands, the workflow and every
ruling. Read it before changing anything.

## Layout

| path | what |
|---|---|
| `src/source/`, `src/system/` | the units, mirroring the original tree (`prog\source` game code, `prog\system` engine) |
| `include/` | one header per module, bootstrapped from the debug info and maintained by hand; `include/sdk/` holds SCE declarations reconstructed from the debug info |
| `config/functions.tsv` | every function: overlay, address, size, unit, kind, name, symbol (generated) |
| `config/flags.tsv` | each unit's optimization flags, with the evidence for them |
| `config/gate.sha1` | the retail image hashes the gate compares against |
| `tools/src/` | C tools: `fcheck` (function and data comparison), `gate`, `rules` (code-rules checker), `dwarf1` (debug-info reader), `lit` (literal decoder), `functable`, `headergen`, `globals` |
| `tools/scripts/` | `match`, `diff`, `disasm`, `scaffold`, `unpark`, `census`, `walls`, `permute`, `check`, `gate`, `report`, ... |

Unfinished functions stay in the source under `#ifdef NON_MATCHING` ("parked"). The default build leaves them out,
so it only ever contains code that matches; for those functions the gate falls back to retail bytes.

## What counts as matched

Byte-exact is necessary but not enough. A function counts only when it also passes the code rules: no fake code
that steers the compiler, no assembly, one declaration per type and global, real vtables. Its locals must also
agree with retail's debug info. The compiler records every local of every scope, so a local the source invents
is caught mechanically. Functions that are byte-exact but fail one of these are `MATCH-PENDING`: kept, reported,
not counted.

Two project rulings shape that:
- **Style:** id Tech 4-flavoured C++ (Allman braces, spaces inside parentheses), with original names from
  the symbols and debug info verbatim. Invented names are marked as invented.
- **Assembly:** exactly one original inline-asm helper is allowed, `ccASSERT`'s `asm( "nop" )`, the game's halt.
  It appears at 95 retail sites, and no C spelling reproduces it. Any other assembly blocks a match.

## Open questions, where work stopped

- **`sqc2 $vf0` vector clears.** VU0's constant register is stored to clear a vector at about 180 sites in `main`
  alone. Investigation found no C spelling: only `asm __volatile__( "sqc2 $vf0, 0(%0)" : : "r"( v ) )`
  reproduces it. It is held in `ccVu0ClearVector` (`include/system/system.h`), and its users are `MATCH-PENDING`
  until a ruling decides whether it joins `ccASSERT` as an allowed original helper. It blocks about a dozen
  functions so far.
- **Order-only walls.** About eleven functions differ only in the order float-constant arguments are loaded
  (the enemy `moveE*` family, toppage `_BBS`, and the area `ccSetFog` sites). The order moves with what the compiler
  parsed earlier, not with anything in the function. The next tool to try is a port of
  [mwccps2-debugger](https://github.com/Raikaru/mwccps2-debugger)'s pass tracing: this compiler build contains the
  same trace hooks.
- **Parked work.** `tools/scripts/walls` lists every parked function with its class and reason. One parked function
  (`ccPcmSound::PlayThread`) is already byte-exact and only waits on its local census.
- **Unwritten units.** About 94 units have no source yet. `tools/scripts/scaffold UNIT` starts one.
