# .hack//Infection (SLUS_202.67): matching decompilation guide

Reconstruct CyberConnect2's original C++ source so the original compiler emits object code that matches the
retail binary byte for byte, function by function. Correct structure outranks any score. Every function must also
pass the `decomp-code-rules` reader test: a fakematch is not a match.

This file takes precedence over the skills' defaults.

## Target

| item | value |
|---|---|
| game | .hack//Infection Part 1, NTSC-U, `SLUS_202.67` (CyberConnect2 / Bandai, 2002) |
| retail inputs | `iso/SLUS_202.67` (ELF, `main` section at 0x100000); overlays `iso/DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` (Metrowerks `MWo3` format, all load at 0x400800) |
| size | ~5,290 functions: main 2,210 (incl. SCE libs), gcmn 2,673, desktop 225, demo 130, toppage 49 |
| original tree | `D:\usr\RpgUS\prog\source\*.cpp` (game) and `D:\usr\RpgUS\prog\system\*.cpp` (engine), ~230 units, plus `crt0.s` and `mwUtils_PS2.c` |

The retail ELF is **not stripped**. It carries:
- the full symbol table with Metrowerks-mangled C++ names (`DispTarget__12ccMenuWindowFii`);
- DWARF 1 `.debug` (types, struct layouts, parameters, locals, compile-unit names);
- `.line` line tables;
- `.rel*` relocations for `main` and every overlay.

These are primary evidence: names, signatures, types and local censuses come from them before anything else.

## Toolchain

- **Game code: pinned to decomp.me's `mwcps2-3.0.1-020123`** (CodeWarrior PS2 3.0.1, built 2002-01-23), `-O4 -g
  -lang c++`. Evidence: `tools/probe/pin_check.sh` compiles eight retail functions; 3.0.1-020123 matches 8/8,
  3.0-011126 7/8, 2.4-001213 1/8. The deciding probe is `ccEffObj::Animate`, which 3.0 and 2.4 miss under every
  flag set tried. All three builds write the same `.comment` (`MW MIPS C Compiler (2.4.1.01)`) and DWARF producer,
  so those strings don't identify the build; retail's install path was `C:\CodeWarrior\2.4_FE_Based_4.2.5\PS2`.
  - **Optimization level is provisional:** `-O3`, `-O4`, `-O4,p`, `-O4,s` and `-O4 -opt nopeephole|noschedule` all
    match the probes; `-O2` matches none. Settle it with the first loop-heavy matches (`Del__7ccLayerFv` is an
    open loop probe) and record per-unit overrides here.
  - `-g` doesn't change code. With `-g` every function gets its own `.text` section, as in retail.
  - Set `MWCIncludes` (any directory) to silence the compiler's usage warning.
- **SCE SDK libraries** (libgraph, libdma, sif, libcdvd, libmc, libpad, ...): ee-gcc 2.9x (`gcc2_compiled.`).
  **Ruling: treated as prebuilt library code.** Linked from the original bytes, not decompiled, and left out of
  both progress numbers.
- Compilers come from decomp.me's public images (`compilers/`, not versioned), run with `wibo` (`tools/bin/`).
  Disassembly: `tools/binutils/mips-ps2-decompals-objdump`.
- A native rebuild of several mwccps2 builds exists at github.com/sozud/mwcc-decomp, but **not of the 2.4 line**.

## Project adapter

| verb | meaning | this project's command |
|---|---|---|
| `build` | compile every unit, compare every annotated function | TODO |
| `match <unit>` | compile and compare one unit (inner loop) | TODO |
| `diff <function>` | side-by-side disassembly, compiled vs retail | TODO |
| `report` | refresh the progress report | TODO |
| `gate` | byte gate (below) | TODO |
| `disasm` / `xref` / `class` | retail assembly; callers/callees; vtable and hierarchy evidence (from DWARF) | TODO |
| `permute <function>` | permuter | TODO |
| `rules [<unit>]` | rule checker | TODO |

## The byte gate

**Ruling: code + data.** The gate checks the loaded image: the `main` segment of `SLUS_202.67` and the four `.PRG`
overlays must be byte-identical to retail. Debug sections (`.debug`, `.line`, `.mwcats`, `.symtab`) are evidence,
not gated.

Consequence: layout changes are [free] here (R23 does not bite through line info), **except** in units that embed
`__LINE__` (asserts, allocator tags).

## Code-rules profile

| item | this project |
|---|---|
| compiler dialect (R22) | Metrowerks C++ of ~2000-2002 (pre-C++11): no `nullptr`, `auto`, `enum class`; MW `for`-scope and mangling rules apply. Details TODO once the build is pinned. |
| naming (R7, R8) | **Original names from the symbol table and DWARF, verbatim** (`ccMenuWindow`, `WORLD_MAN`, `ROOTTOWN04`, `cc` prefixes). Invented names only where no symbol exists, marked as invented. Mixed original styles (e.g. `ccChar`, `BOOK`, `Acces_control`) are kept as recorded. |
| layout (R23, R32, R33) | **Ruling: id Tech 4 C++ table** (`decomp-code-rules/references/style-defaults.md`, Table 2): Allman braces, 4-space indent, `/* ==== Class::Method ==== */` function banners, 79-column soft limit. |
| placeholder patterns (R7) | `FUN_`, `DAT_`, `sub_`, `unk_`, `local_`, `param_`, `field_0x`, `var\d+`, `iVar\d+`, `uStack` |
| name evidence | `.symtab` mangled names, DWARF 1 (types, members, params, locals), strings, compile-unit names |
| line information | present in retail, **not gated** (see byte gate) |
| parking mechanism | TODO (proposed: `#ifdef NON_MATCHING` around the C body, `INCLUDE_ASM` fallback in `#else`) |
| rule changes | none yet |

## Repository layout

- `iso/`: extracted retail files (never committed).
- `compilers/`, `tools/bin/`, `tools/binutils/`: downloaded toolchains (never committed).
- `build/`: generated output (ignored).
- Tooling: prefer C over Python.
