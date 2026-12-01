// main.cpp — KingdomHeartsChainOfMemoriesRecomp entry point.
//
// No launcher UI yet; plain gbarecomp::run_game() over CLI args
// (--bios, --rom, --config, etc). See gbarecomp/src/runtime/runtime.h.

#include "runtime.h"

int main(int argc, char** argv) {
    gbarecomp::RunOptions opts;
    opts.builtin_game_name = "Kingdom Hearts: Chain of Memories (Europe)";
    opts.builtin_rom_sha1  = "8db73586cdb11b3795907edebf43228dbcd3e6b2";
    return gbarecomp::run_game(argc, argv, opts);
}
