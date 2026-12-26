# runtime-patches

This game's own changes to the submodules, applied on top of N64Recomp-browser's patches, in order of name, by
`apply.cmake` here when `CMakeLists.txt` configures and when `tools/build_n64recomp.sh` runs. A new change is a new
file per submodule, `<submodule>-<n>-<what>.patch`, numbered after that submodule's highest, with a line here.

- `N64ModernRuntime-1-sp-done-after-display-list.patch`: ultramodern tells the game a graphics task's RSP work is
  done once RT64 has read its display list, not as the task starts. The game changes what a list reads as soon as
  the RSP is done, so with the early message a slow renderer (lavapipe, a page on a busy host) read a list being
  rewritten: RT64 crashed reading it, or found no GBI for the task.
- `rt64-1-cpu-writes-into-a-shown-framebuffer.patch`: what the CPU writes into the framebuffer the VI shows reaches
  the screen. A present carrying those writes shows that framebuffer, not the frames RT64 interpolated from the list that
  drew it, which don't hold them: with MSAA (2x by default) every frame shown at the display's rate came from those. And
  a present dropped for a newer one still writes its changes into the framebuffer: each is RAM's difference from the
  one before, so a dropped one was lost for good. And a framebuffer at the VI's address that isn't as wide as the VI's or
  of its pixel size is shown from RAM, as when RT64 has none there: the VI gives it none of the CPU's changes, and it
  held a picture from before. The scene transition, which blacks out the last frame from the CPU, showed that frame
  still and cut to black, or stopped its blotches partway; and the title screen, at the address of the 3D frames at
  another width, showed the last 3D frame until the next level's transition cut it to black.
- `rt64-3-a-body-whose-translation-jumped-is-drawn-whole.patch`: under RT64's automatic interpolation, a transform
  whose translation isn't interpolated (it moved too far, or turned back) isn't rotated halfway either, but drawn where
  it is. Its rotation was always interpolated, so in the Woods of Light's opening shake, where every world matrix turns
  back and forth each frame, the level's mesh, its origin far from its ground, swung about that origin in the frames
  between and most of the ground left the picture.
- `rt64-4-stereoscopic-3d.patch`: stereoscopic 3D, from Super Mario 64: Recompiled's (its `rt64-0001`), made over this
  game's `rt64-1` and `rt64-3`: a second pass per frame for the other eye, the per-eye projections (a perspective one is
  the world and gets the full shift, an orthographic one is the HUD), the compose paths for each packing, and the
  depth sampling Auto Convergence reads. Its Leia SR path loads a weaver DLL from the program's folder (`rayman2_leia_sr.dll` after
  `rt64-8`, built from `src/leia/rayman2_leia_sr.cpp` against `lib/SR-lib`).
- `rt64-5-stereo-right-eye-fallback.patch`: a frame with no interpolation target draws the right eye into the last color
  image it drew, so that eye isn't left empty (the first frames after a start, some screens).
- `rt64-6-stereo-fallback-shown-image.patch`: the image that fallback draws the right eye into is the one the present
  shows as the left eye.
- `plume-1-image-to-buffer-readback.patch`: a texture-to-buffer copy on Vulkan and D3D12, which Auto Convergence reads
  the depth with (plume is rt64's own submodule, `lib/rt64/src/contrib/plume`).
- `RecompFrontend-1-stereoscopic-3d.patch`: the stereoscopic 3D settings reach the renderer
  (`recompui::renderer::set_stereo_config`), the menu is shown in both halves of a split screen, and its mouse follows.
- `RecompFrontend-2-launcher-hover.patch`: the launcher menu lets go of the mouse hover when the controller takes over, so two
  options no longer look selected (the cursor hasn't moved, so RmlUi still has the element under it hovered while the
  focus moves on).
- `N64ModernRuntime-2-save-states.patch`: the runtime takes a save state at a safe point, when every game thread but the
  running one waits, and loads one where every thread is where it was in the state (ultramodern/save_states.hpp tells how);
  with the graphics queue and the RSP's done message kept in step so a load doesn't leave the game waiting.
- `N64ModernRuntime-3-save-states-patch-memory.patch`: the patches' memory past the game's 8 MB (what the interpolation
  and the other patches keep) is in a state too.
- `RecompFrontend-3-save-state-hotkeys.patch`: Save State, Load State and Next Save State Slot in the Controls tab's
  Hotkeys section (F5, F7 and F6 by default), the controller's two binding slots of each making a combo.
- `RecompFrontend-4-extra-controller-buttons.patch`: the stick clicks and the D-pad can be bound for those combos.
- `rt64-8-leia-sr-dll-name.patch`: the Leia SR weaver's DLL and its C ABI are named for this game (`rayman2_leia_sr.dll`,
  `rayman2_leia_sr_get_api`) instead of Super Mario 64's, so the two games' DLLs can't be mixed up.
- `rt64-7-rice-hash-live-matching.patch`: RT64 works out a texture's GLideN64 (Rice) name as the game loads it, and finds a
  pack's replacement by it when the pack's `rt64.json` has `"autoPath": "rice"`, so a pack made for GLideN64 needs no
  dumped textures. From Banjo-Tooie Recompiled's, made over this game's `rt64-1` and `rt64-3`.
- `RecompFrontend-5-game-file-extensions.patch`: a file the game handles itself, here a GLideN64 `.htc` or `.hts`, is
  copied into the mods folder as it is by the Mods menu's installer (`recompui::register_mod_file_extension`), where it
  rejected anything but a zip ("is not a valid zip or mod"), and the game is called before the menu rescans the mods
  folder (`register_mod_scan_callback`), where it starts converting a new pack.
- `rt64-9-stereo-right-eye-current.patch`: a frame whose workload ran no right-eye pass (the first screens after a start, a
  screen drawn without a workload stereo can draw again) is shown with the left eye in both halves, instead of the right
  eye's stale or empty image.
- `rt64-10-stereo-left-only-for-cpu-framebuffers.patch`: a picture the CPU wrote (the game's own framebuffer, as the first title
  screens, or a framebuffer it wrote into, as a transition) is shown with the left eye in both halves: the right eye's
  pass doesn't have those writes and showed black.
- `rt64-11-stereo-depth-sampler-outlives-the-device.patch`: the stereo depth sampler, which holds GPU readback buffers, is
  allocated once and never freed, instead of a function-local static. A static was destroyed when the process exits, after
  the device is gone, and releasing a buffer then crashed on a normal quit.
- `rt64-12-texrect-fit-tile.patch`: a small texture rectangle whose coordinates stop up to two texels short of its tile's window is stretched to span the whole window, at the same size on screen. The text's glyphs are drawn from a 16-texel cell by a rectangle that reads s 0.5..15.0 and, flipped, t 15.0..0.5, so the console never shows the cell's last column and first row; smooth sampling at a higher resolution made that the cut-off right of a "D" and flat tops on the letters. `RT64_TEXRECT_FIT=0` in the environment turns it off.
