# Rayman 2: Recompiled

> **Made with AI.** Almost all of the code, documentation and tests in this repo were written by AI agents
> (Claude), directed and play-tested by a person. None of it is offered to the upstream projects it builds on, which
> don't take AI-written code.

A native PC port of the N64 *Rayman 2: The Great Escape* (USA), made by static recompilation
([N64Recomp](https://github.com/N64Recomp/N64Recomp) + [N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) +
[RT64](https://github.com/rt64/rt64), with [RecompFrontend](https://github.com/N64Recomp/RecompFrontend)'s launcher
and menus): the game's own MIPS code translated to C and run natively, with RT64 drawing it. There is no
decompilation of this game: its functions are found in the ROM's code by `tools/gen_syms.py`. It is not an emulator.

The repo holds no ROM, no asset from the game and no data extracted from it: you supply your own ROM, and nothing in
git or CI is made from one except the function names, addresses and sizes in `syms/`.

**Status:** released for Windows and Linux (`releases/`). The desktop build boots through the logos and the intro
story, plays a new game into the Woods of Light, and loads and draws every level of the game's table, the pause menu
and the world map's save prompt with them, with sound, Controller Pak saves, and keyboard and gamepad input. The game
hasn't been played from start to end yet. The same game plays in a browser through WebGPU, at
[n64hub.com/rayman-2](https://n64hub.com/rayman-2/) (`docs/web.md`).

## The ROM

*Rayman 2: The Great Escape* (USA), as a big-endian `.z64` of 32 MiB with SHA-1
`50558356b059ad3fbaf5fe95380512b9dceaaf52`. Other regions and revisions are not supported.

## Building

You need that ROM at `roms/rayman2.us.z64`. On Windows: LLVM's clang-cl, CMake 3.31 and Ninja, and a clang
with a MIPS backend plus ld.lld for `patches/`. On Linux: `clang lld libsdl2-dev libgtk-3-dev libfreetype-dev`, CMake
3.31 and Ninja.

From the repo's root in a bash shell:

```sh
git -c core.longpaths=true submodule update --init --recursive   # paths past Windows' 260 characters
bash tools/recompile.sh -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl   # the game's code as C
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo \
      -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl \
      -DPATCHES_C_COMPILER=<MIPS clang> -DPATCHES_LD=<ld.lld>
ninja -C build Rayman2Recompiled
```

With [ccache](https://ccache.dev) on `PATH` every compile goes through it, so a new build dir or another checkout
of the same code compiles only what changed since the last build on that computer (CMakeLists.txt says how).

On Linux the same lines take `clang` and `clang++` in place of `clang-cl`, and the system's `clang` and `ld.lld` for
`patches/`. `tools/recompile.sh` builds N64Recomp from the submodule the first time, then translates the game. Run
`build/Rayman2Recompiled` (`.exe` on Windows) from the repo's root, pick the ROM with Load ROM, then Start Game.
`tools/release.sh`'s header says how a release is built.

`syms/` is written from the ROM by `tools/gen_syms.py` (its header says how; it needs spimdisasm and n64sym's
signatures). Only a change to how it finds functions needs it again.

## Stereoscopic 3D

An option, Off by default (Settings > Graphics): the game is drawn once for each eye and packed for the display, as
side by side (squeezed or full), top and bottom, cross-eye, row, column or checkerboard interlaced (and row interlaced
reversed), red/cyan anaglyph, or (Windows, D3D12, SR Platform installed) Leia SR glasses-free weaving. Stereo Separation sets the depth strength and Stereo Convergence the distance that sits
on the screen, Auto Convergence pulls the screen plane in when something would pop out too far (Comfort Target says how
far), HUD Depth places the HUD, the dialogs and the text, and Ghost Reduction and 3D Gamma tune the picture for the
display. Ctrl or Alt with the arrows and Page Up and Page Down change the separation, the convergence and the HUD depth
while you play. It roughly doubles the GPU's work and turns MSAA off. It isn't on the web page. It plays as the console does with it Off. The rendering is Super Mario
64: Recompiled's (`runtime-patches/`), and the game's own part is `src/game/stereo.cpp` (and `src/leia/` for Leia SR).

## Save states

An option, Original (off) by default (Settings > Graphics > Save States): Save State, Load State and Next Save State Slot
are bound in Settings > Controls > Hotkeys, F5, F7 and F6 by default, and on a controller both triggers save, both bumpers
load and the left stick's click with the D-pad right picks the next slot (9 slots). Binding both controller slots of an
action makes a two-button combo, pressed together or with the first held (Graphics: the three combo options). A state
is a file in the `savestates` folder beside the settings; it holds the game's memory, its threads and its clock, not the
game's own save file. Save State Notifications turns off the lines saying one was saved or loaded. It isn't on the web
page. The runtime's part is `runtime-patches/`, the game's own `src/game/save_states.cpp`.

## Texture packs

Packs go in the `mods` folder as `.rtz` files. A pack whose textures have GLideN64 (Rice) names, with `"autoPath": "rice"`
in its `rt64.json`, needs no dumped textures: RT64 works out each texture's Rice name as the game loads it
(`runtime-patches/rt64-7-rice-hash-live-matching.patch`). An `x` in place of both the format and the size matches any
(`RAYMAN 2#0123ABCD#x#x_all.png`), for packs made from old `.htc` caches, which don't record them. Entries listed in
`rt64.json` come first.

A GLideN64 pack (a `.htc` cache, old or current, or a `.hts` storage) needs no tool: install it from the Mods menu
(Install Mods, or drop the file onto the menu) or put it in the `mods` folder. When the launcher opens, or the Mods
menu is refreshed, a prompt asks whether to convert it, whether to upscale it (None, 2x or 4x with a bicubic filter, 4x
being large) and whether to make a folder or an `.rtz`, then converts it once and turns it on like any mod. An older
`.htc`, which doesn't record each texture's format and size, becomes a larger pack that matches any. It can't be done
while a game is running.

The scripts in [`tools/texture_packs/`](tools/texture_packs/) make such packs from the command line from a GLideN64 `.htc` cache (the old
format or the current one) or a zip of Rice-named PNGs, optionally upscaled 4x with
[Real-ESRGAN](https://github.com/xinntao/Real-ESRGAN) (its `realesrgan-ncnn-vulkan` program), with only Python's
standard library:

```bash
python tools/texture_packs/htc_to_rtz.py pack.htc output.rtz [path/to/realesrgan-ncnn-vulkan]
python tools/texture_packs/zip_to_rtz.py pack.zip output.rtz [path/to/realesrgan-ncnn-vulkan]
python tools/texture_packs/old_htc_to_pack.py pack.htc "output folder"   # a folder instead of an .rtz
python tools/texture_packs/upscale_pack.py "pack folder" "new folder" path/to/realesrgan-ncnn-vulkan
```

The packs hold no texture of the game: they are made from a pack someone else made.

## License

GPL-3.0 (`LICENSE`), as the recompilations it follows.
