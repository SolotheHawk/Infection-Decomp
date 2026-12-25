# .hack//Infection Decompilation

A matching decompilation of **.hack//Infection Part 1** (PlayStation 2, NTSC-U, `SLUS_202.67`, CyberConnect2 /
Bandai, 2002). The goal is C++ source that reads like the original team's and that the original compiler turns back
into the retail game's code, byte for byte.

This repository holds no game data. To build or check anything you need your own copy of the game.

## Status

![Progress](docs/progress.svg)

<!-- figures:begin status -->
| state | functions |
|---|---|
| **matched** | **4,164 of 4,466 (93.24%)**, 82.77% of the code bytes |
| byte-exact, but held back by the code rules | 35 |
| written, not matching yet | 219 |
| not written yet | 48 (11 of 198 source files are still missing) |

With the matched code in place and retail's own bytes everywhere else, the rebuilt executable and its four overlays
are identical to retail's. So are all 2,178 data objects defined so far.
<!-- figures:end status -->

The total covers the game's own code. Sony's SDK and Metrowerks' runtime library are vendor code and aren't
decompiled. The images are rebuilt by this project's tools, not yet by a linker, so link order and where the data sits
aren't proven.

## What counts as matched

Identical bytes are not enough. A function also has to read as genuine source: no code that exists only to steer the
compiler, no assembly except where the original evidently had it, and the same local variables that retail's debug info
records. Functions that are byte-exact but fail one of these are held back and not counted.

Two things about the count are worth knowing:

- **The compiler is patched.** Some of the original's output depends on state the compiler carried over from code it
  had compiled earlier, which no source can express. The build uses a patched copy that sets that state from tables in
  `config/`, one row per affected function or unit, and the source stays ordinary.
- **A few matches are provisional.** They need a `#pragma` or a `volatile` that fits the retail code, but that nothing
  proves the original had. They are marked in the source and may still be withdrawn.

<!-- figures:begin rest -->
Today 156 matches rest on `config/uninit/`, 28 on `config/helper-regs.tsv`, and nine are provisional.
<!-- figures:end rest -->

## Setup

You need Linux on x86-64 with `bash`, GNU `make`, `gcc`, `perl` and GNU `awk` (`python3` and `gdb` only for optional tools).
Put these in place; all of them are git-ignored and must never be committed:

| item | where it goes |
|---|---|
| `SLUS_202.67` and `DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` from your own disc | `iso/` (keep the `DATA` folder) |
| Metrowerks CodeWarrior PS2 3.0.1, build `020123`, from [decompme/compilers](https://github.com/decompme/compilers/releases) | `compilers/mwcps2-3.0.1-020123/` |
| [wibo](https://github.com/decompals/wibo) 1.2.0 (`wibo-x86_64`), which runs the Windows compiler on Linux | `tools/bin/wibo` |
| [binutils-mips-ps2-decompals](https://github.com/decompals/binutils-mips-ps2-decompals) v0.10 | `tools/binutils/` |
| optional: [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (needs `python3`) | `tools/permuter/` |
| optional: [Ghidra](https://ghidra-sre.org) 12.2 with its own JDK 25 and [ghidra-emotionengine-reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded) | `tools/ghidra/` |

Build everything:

```bash
make -j12
```

Confirm that you have the right compiler:

```bash
tools/probe/pin_check.sh
```

Compare one file with retail, function by function:

```bash
tools/scripts/match source/area01.cpp
```

Run every check (needs a committed tree):

```bash
tools/scripts/check
```

## Finding your way around

| path | what |
|---|---|
| `src/source/`, `src/system/` | the game and engine code, laid out like the original tree |
| `include/` | one header per module; `include/sdk/` holds SDK declarations rebuilt from the debug info |
| `config/` | the function table, compiler flags and compiler-state tables, each with its evidence |
| `tools/` | the project's own tools: C programs in `src/`, the commands in `scripts/` |

Unfinished functions stay in the source under `#ifdef NON_MATCHING`, with a note on what still differs. The default
build leaves them out.

**[AGENTS.md](AGENTS.md) is the full guide:** every command, the workflow, the compiler's quirks and the project's
rulings. Read it before changing anything.

## How this is made

The matching is done with [Claude Code](https://claude.com/claude-code), which follows `AGENTS.md` and the
decompilation skills credited below. Every claim of progress comes from the tools in this repository, not from the AI.

## Credits

- [lemiur/Game-Decompilation-Skill-For-Claude](https://github.com/lemiur/Game-Decompilation-Skill-For-Claude)
  (CC BY 4.0): the Claude Code skills this project's method and `AGENTS.md` follow, adapted here with rulings of its
  own.
- [decompme/compilers](https://github.com/decompme/compilers), behind [decomp.me](https://decomp.me): the packaged
  compiler.
- [sozud/mwcc-decomp](https://github.com/sozud/mwcc-decomp) (CC0) and
  [sozud/mwcc-info](https://github.com/sozud/mwcc-info): the starting point for working out which compiler the game
  needed.
- [mwccps2-debugger](https://github.com/Raikaru/mwccps2-debugger) (Raikaru): findings on the compiler's instruction
  scheduler.
- [decompals](https://github.com/decompals) for wibo and the PS2 binutils, simonlindholm for decomp-permuter, and the
  authors of Ghidra and ghidra-emotionengine-reloaded.

## Legal

This is an unofficial fan project, not affiliated with or endorsed by CyberConnect2, Bandai Namco or Sony.
*.hack//Infection* and everything in the game belong to their owners. The repository holds no game data, disc images,
compilers or SDK files: the source and headers are reconstructions written for study. The tools and build files are
MIT-licensed; the reconstructed source and headers are not (see [LICENSE](LICENSE)).
