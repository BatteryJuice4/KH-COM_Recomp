# CLAUDE.md: KH-COM_Recomp

This repo follows **upstream gbarecomp's rules**: `gbarecomp/CLAUDE.md`,
`gbarecomp/PRINCIPLES.md`, `gbarecomp/DEBUG.md`, `gbarecomp/HLE.md`,
`gbarecomp/TCP.md`. (Those files link to `../../recomp-template/`, mstan's
private workspace layout; that directory doesn't exist here, so the gbarecomp
copies are the rules.)

Project-specific points:

- **BIOS:** HLE by default (`GBARECOMP_BIOS_IMPLEMENTATION=HLE`), matching
  upstream. The LLE build (`=LLE`) must keep compiling and working. Selection
  is build-time only.
- **Fixes go in** `gbarecomp/` (the recompiler/runtime, our fork branch
  `khcom`), `game.toml`, `symbols/`, `src/main.cpp`, `CMakeLists.txt`.
  **Never** hand-edit `generated/`.
- **game.toml changes are human-reviewed.** Write runtime miss proposals to a
  proposal file; never auto-merge them into `game.toml`.
- **After every run**, check the exit coverage report and the miss list. Don't
  call a build fully static while anything was interpreted or healed.
- **Never commit** ROMs, BIOS images, saves, savestates, generated code, or
  the recompiled BIOS (`gbarecomp/src/runtime/generated_bios/`).
- **Upstream PRs** to mstan/gbarecomp: one fix per PR, branched from current
  upstream `main`, not from `khcom`.
