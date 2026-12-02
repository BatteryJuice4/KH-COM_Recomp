# KH-COM_Recomp

A static recompilation of **Kingdom Hearts: Chain of Memories** (Game Boy
Advance, Europe) to native code, built on
[gbarecomp](https://github.com/mstan/gbarecomp).

The game's ARM/THUMB machine code is translated ahead of time into C++ and
compiled into a native executable. The GBA BIOS is recompiled too. Nothing
is emulated at the instruction level in the normal path. Any code that
static discovery missed is bridged at runtime, logged, and fed back into
`game.toml` so the next build covers it statically.

> **Status: work in progress.** The game boots through the BIOS intro,
> reaches the title screen, and runs in-game (including SRAM saving).
> Coverage is not yet fully static, so expect self-heal messages, bugs,
> and hangs.

## This repository contains no game data

You must supply your own legally obtained copies of:

| File | Notes |
|------|-------|
| Kingdom Hearts: Chain of Memories (Europe) (En,Fr,De,Es,It) `.gba` | SHA-1 `8db73586cdb11b3795907edebf43228dbcd3e6b2` |
| GBA BIOS (`gba_bios.bin`, 16 KB) | Dumped from your own console |

The runtime hash-checks both and refuses to start if they don't match.
ROMs, BIOS images, saves, savestates, and generated code are gitignored.
Please don't open issues or PRs containing them, or links to them.

## Layout

```
game.toml        Per-game recompiler config: entry points, extra functions,
                 jump tables, code copies, save type. This is the main
                 work product of the project.
src/main.cpp     Entry point (ROM identity + gbarecomp::run_game).
symbols/         Optional symbol seeds.
gbarecomp/       Submodule: the recompiler + runtime (fork branch `khcom`).
generated/       Output of gba_recompile (not committed).
```

## Building (Linux)

Requirements: CMake 3.20+, Ninja, a C++20 compiler, SDL2 development
packages, Python 3.

```sh
git clone --recursive https://github.com/BatteryJuice4/KH-COM_Recomp.git
cd KH-COM_Recomp

# 1. Build the platform (gives you the gba_recompile tool)
cmake -S gbarecomp -B gbarecomp/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build gbarecomp/build --target gba_recompile

# 2. Recompile your BIOS (one time; output stays local, never committed)
gbarecomp/build/gba_recompile \
    --bios /path/to/gba_bios.bin \
    --config gbarecomp/bios/gba_bios.toml \
    --out gbarecomp/src/runtime/generated_bios

# 3. Generate C++ from your ROM
gbarecomp/build/gba_recompile \
    --rom /path/to/kh-com.gba \
    --config game.toml \
    --out generated

# 4. Build the game
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build

# 5. Run
./build/KingdomHeartsChainOfMemoriesRecomp --bios /path/to/gba_bios.bin --rom /path/to/kh-com.gba
```

If you forgot `--recursive`, run `git submodule update --init --recursive`.
The `generated/` shards are large; on a low-memory machine build with
`cmake --build build -j1`.

### BIOS: HLE (default) or LLE

Like upstream gbarecomp, this project builds with the **HLE** BIOS by
default: common BIOS calls (math, copies, decompression, interrupt waits)
run as native code, while everything else, including the boot intro, runs
the recompiled real BIOS. A full **LLE** build, which runs the recompiled
BIOS for everything, must keep working:

```sh
cmake -S . -B build-lle -G Ninja -DCMAKE_BUILD_TYPE=Release -DGBARECOMP_BIOS_IMPLEMENTATION=LLE
```

The choice is made at build time; savestates are not shared between the two.

## Improving coverage

After each run, check the coverage report printed on exit and the
`recomp_master_misses_*.toml.frag` and `recomp_seed_proposals.toml` files
written next to the executable. Review the proposed `[[extra_func]]` and
`[[jump_table]]` entries, merge the real ones into `game.toml` by hand,
then regenerate and rebuild. `gbarecomp/tools/coverage_scan.py` automates
the capture step. The goal is a coverage report that reads FULLY STATIC.

## License

The files in this repository are licensed under the
[PolyForm Noncommercial License 1.0.0](LICENSE). gbarecomp is a separate
project by Matthew Stanley under its own license (also PolyForm
Noncommercial). Kingdom Hearts is a trademark of Disney and Square Enix.
This project is not affiliated with or endorsed by either.
