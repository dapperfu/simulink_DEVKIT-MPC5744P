# Standalone source export inside the _rtw folder

Prompt: Do both Coder and TLC emit both a Makefile and Cmake so the build process can be divorced from Simulink and treated and source code in its own repository? / Plan the export

## Goal

After each code generation on either path (Coder and TLC), the `<model>_*_rtw` folder holds everything needed to build the flash image without MATLAB or this repository. The model folder (for example `examples/HelloWorld2_coder/`) is meant to be a git repository of its own. `git clone && make` at its root, or `make` inside `_rtw` alone, produces `<model>.elf`, `<model>.hex` and `<model>.a2l`.

Today `dkEmitCmake.m` and Simulink's `<model>.mk` both point by absolute path at `devkit_MPC5744P_*/shared`, `third_party/FreeRTOS`, `build/e200_ewl2/lib`, `/opt/MATLAB` and `/opt/e200-toolchain`.

## Decisions

1. Trigger: every build. The export runs inside `PostCodeGenCommand` (`dk_add_runtime`), after `dkEmitCmake`, on both paths. The two copies of the code stay identical.
2. Location: everything goes inside `_rtw`. Nothing the build needs lives outside it.
3. Copy scope: only what is used. Sources, linker scripts and startup files come from `buildInfo`. Headers come from a compiler dependency scan (`clang -MM` with the build's flags) over every source.
4. Layout: model code stays at the top of `_rtw`. Copies keep their relative tree under `devkit/` (from `devkit_MPC5744P_*/shared` and `src`), `third_party/FreeRTOS/`, `third_party/ewl/` and `matlab/`, so `#include` lines are unchanged.
5. EWL: copy the EWL source needed for libc99, libm and librt, and build those libraries inside the export. Reuse the rules `runtime.mk` uses for its `ewl` target, so both builds compile the library the same way.
6. MATLAB headers: copy only the `$(MATLAB_ROOT)` headers the dependency scan shows are included, into `matlab/`. Drop the `MATLAB_ROOT` include paths from the exported build.
7. Make entry: a new plain `_rtw/Makefile` with relative paths, written from the same `buildInfo`. Simulink keeps using `<model>.mk` unchanged.
8. Root forwarder: write `<model folder>/Makefile` with `all`, `flash` and `clean` forwarding to `$(MAKE) -C <rtw dir>`. Write it only when the file is missing or carries the generated marker. Never overwrite a hand-written Makefile.
9. CMake: `dkEmitCmake` writes paths relative to `CMAKE_CURRENT_LIST_DIR` and the export's copies, so the CMake build is standalone too. DP-012-7's same-sources property still holds.
10. Outputs: `make` builds ELF, HEX and A2L and fails when `xcp-a2l` is not found. `make flash` programs over OpenSDA the same way the Simulink path does. Toolchain locations stay overridable with `DK_LLVM`, `DK_XCP_TOOLS` and `PATH`, with the same defaults.
11. Ignore file: emit `_rtw/.gitignore` for MATLAB-only artifacts (`buildInfo.mat`, `codeInfo.mat`, `rtw_proj.tmw`, `html/`, `*.obj`/`*.o`, `build/`, the built EWL libraries) and for build outputs.
12. Repository creation (git init, submodules) is out of scope. Examples in this repo stay tracked as they are.
13. No absolute paths: after export, a scan of `Makefile`, `CMakeLists.txt` and the toolchain file fails the build if any path resolves outside `_rtw`. Toolchain variables are the only exception.
14. Comparison: the standalone build and the Simulink build are compared by their Intel HEX images, the bytes that are flashed. The ELFs differ in DWARF source paths, and changing the Simulink build's flags to hide that is out of scope.
15. Requirements: add DP-012-8 (standalone export) and its test plan entries in a commit before any code.

## TODOs

- [x] Save this plan to `plans/`
- [x] Add requirement DP-012-8 to `reqs/srs/SRS-001_dual_path_system.sdoc` and its test plan entries to `reqs/tp/TP-001_verification_plan.sdoc`
- [x] `dkExportDeps.m`: list every file the build uses (buildInfo files and linker scripts plus the `clang -MM` header scan) and map each to its place in the export
- [x] `dkExportCopy.m`: copy the mapped files into `_rtw`, add the EWL library sources, and write `.gitignore`
- [x] `dkEmitMakefile.m`: write `_rtw/Makefile` (relative paths, EWL library rules, ELF/HEX/A2L, `flash`, `clean`) and the root forwarder
- [x] `dkEmitCmake.m`: write relative paths and add the EWL library target
- [x] Hook the export into `dk_add_runtime.m` on both paths, plus the no-absolute-path check
- [ ] Clone test: copy `_rtw` to a temp dir outside the repo; `make` and `cmake` both build ELF/HEX/A2L there
- [ ] ELF comparison test: the exported build matches the Simulink build apart from listed fields
- [ ] QEMU test: the exported HelloWorld2 ELF boots and shows the LED and CAN behavior
- [ ] Regenerate all Coder and TLC examples and run the clone test on each
- [ ] Document the export (README and docs site page)
