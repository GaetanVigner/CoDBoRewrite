<!-- title_readme:icon begin 9c0aa1f1 -->
<img src="docs/icon.png" alt="Call of Duty: Black Ops icon" width="128" height="128" align="right"/>

<!-- title_readme:icon end -->
<!-- title_readme:header begin 6a55b32d -->
# Call of Duty: Black Ops (Xbox 360) — native PC recompilation (static recomp) on Any360

**Call of Duty: Black Ops on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It starts from a recompilation of the campaign and Zombies executable with ReXGlue v0.10.0, built directly on Any360 from its first day: the fifth title the toolkit runs, and the first ported with nothing written for it in Any360 but the system calls no title before it used.

<!-- title_readme:header end -->
<!-- title_readme:badges begin ddc5872d -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/CoDBoRewrite?label=release)](https://github.com/GaetanVigner/CoDBoRewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.808-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey) [![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/4096-call-of-duty-black-ops/)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin 0df058d4 -->
## Screenshots

<p align="center">
<img src="docs/screenshots/kino-theater-1440p.jpg" width="720" alt="Call of Duty: Black Ops Xbox 360 recompiled PC screenshot – Zombies in the theater at 1440p, Any360 0.1.808"/>
</p>

Drawn by Any360's Vulkan renderer from our own runs of the recompiled game.

<!-- title_readme:screenshots end -->
<!-- title_readme:play begin 8d2ed7c9 -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/CoDBoRewrite/releases/latest](https://github.com/GaetanVigner/CoDBoRewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the game (the USA/Europe disc, title 41560855); the recompiled C++ is generated on your machine from your disc's `default.xex`.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin 914832c1 -->
## Benchmark

Frame rate uncapped, the same route every launch (a scripted input route (`--any360_input_script`): New Game to the first level, Operation 40; gameplay only: the periods logged from 185 s to 230 s after launch, the player standing in the bar after its scripted scene, so no menu, intro video or cutscene is in the window); Ryzen 7 7800X3D (the game on logical processors 0-7), RTX 5070 Ti, 32 GB, Windows 11. Each column is one Any360 version, newest on the right; older columns are kept as measured. The lows are the frame rates of the 90th and 99th percentile frame times: the stutter an average hides.

| | Any360 none (2026-11-27) | Any360 pre-0.1.568 (2026-11-27) |
|---|---:|---:|
| Average FPS | 204.2 | **182.3** |
| Median FPS | 204.8 | **187.9** |
| 10% low FPS | 178.0 | **123.2** |
| 1% low FPS | 160.2 | **90.9** |
| Private memory | 3.8 GB | **3.6 GB** |
| Render resolution | 1280x720 (1x) | **1280x720 (1x)** |
| Launches | 5 | **5** |
| Raw runs | [logs](docs/perf/2026-11-27-any360-vs-rexglue/NOTES.md) | [logs](docs/perf/2026-11-27-any360-vs-rexglue/NOTES.md) |

- Any360 none: ReXGlue only: the same build on ReXGlue's own kernel and Direct3D 12 GPU (`--any360_gpu=false --any360_sys_groups=input --any360_xdk_natives=false`; Any360's input only, so the scripted route reaches the game), for comparison. Alternating with the next column; private memory 3.76 GB mean, 3.98 GB max.
- Any360 pre-0.1.568: All eight `any360::sys` groups and `any360::gfx`. Against ReXGlue: -11% average, -31% 10% low, -43% 1% low (rank test z -5.80 on each); private memory 3.65 GB mean, 3.70 GB max. Not measured again for v2026.12.14 (no release benchmarks that night).

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![Call of Duty: Black Ops: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 243 of 255 on `any360::sys`, 11 more in Any360 but not bound yet (ReXGlue answers them), 1 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 2 of 16,313 functions rewritten in C++ (0.01%) |

Updated 2026-12-25, built and tested with Any360 0.1.1473 (8a5ff999). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

<!-- title_readme:stages begin 43528266 -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` (the campaign and Zombies) fully translated (18,886 functions; the ones reached only through pointers are declared in [config/](config/)); `default_mp.xex`, the multiplayer, is not recompiled yet |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel); ReXGlue's runtime still answers the video calls that no Any360 binding has yet; its local server's sockets on Any360's network (loopback: nothing leaves the machine); played 10 minutes in a level |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default (`--any360_gpu=false` for ReXGlue's GPU); menus, a campaign level and Zombies drawn through `any360::gfx` at 60 FPS, 10 minutes in a level with no GPU reset since the translator's forward jumps stay in one pass |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | the 16 XDK functions found earlier, now on by default; 38 render state setters, 33 render state, HiZ and sampler getters, the command buffer's dirty words, XAudio's XMA submit and D3DDevice_CreateTexture, found by their bodies; GetLastError and SetLastError (proven on the game's own code by Any360 0.1.1439); and the C runtime functions Any360 has for the other titles, found by their instructions (asin/acos, ceil, the character classes, exp, pow, strtol), memcpy, memmove, the forward copy, strncmp and floor. Verify mode on the route with Any360 0.1.1391: 155 M calls, 0 different, counted address by address (wcslen, mbtowc, the asin/acos core and the strtol core never called there); D3D self-test: 82 cases, 0 different; FPS: no difference on the bar scene, 4 + 5 clean launches compared on the same seconds, every z within ±1.22 ([2026-12-24](docs/perf/2026-12-24-ready-natives/NOTES.md)) |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->

## What still runs on ReXGlue

Offline audit of main against Any360 0.1.1452 (2026-12-25): of the game's 255 imports, 244 are bound to `any360::sys` and
`any360::gfx` by Any360's binding includes. The other 11 are video calls that `any360::sys` has but the includes do not
bind yet, so ReXGlue's runtime still answers them until Any360 binds them (its F95): VdEnableDisableClockGating,
VdGetCurrentDisplayGamma, VdGetCurrentDisplayInformation, VdIsHSIOTrainingSucceeded, VdPersistDisplay,
VdQueryVideoFlags, VdQueryVideoMode, VdRetrainEDRAM, VdRetrainEDRAMWorker, VdSetDisplayMode, XGetVideoMode. No
import is missing from Any360, and none is online-only. Also still on ReXGlue: the runtime base (the recompiled code's
context and memory, startup, logging, settings, the loader, threads and window). Button prompts are still the game's
own (no glyph adapter yet: its button materials sit in signed fastfiles).
<!-- title_readme:built-on begin c44949cd -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite) (this repository)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->
<!-- title_readme:running begin 6d7e4f36 -->
## Running it

Both bindings are on by default: `codbo.exe` draws through `any360::gfx` (Vulkan) and makes its Xbox system calls on `any360::sys`, but for the video calls that no Any360 binding has yet (ReXGlue's runtime answers them), as Any360Launcher starts it. To run on ReXGlue's runtime instead, as recompiled:

```
codbo.exe --any360_gpu=false --any360_sys_groups=none
```

`--any360_sys_groups` also takes a list of groups (`stateless,files,objects,threads,memory,xam,input,audio`), to put only some of them on `any360::sys`. `--any360_gpu_scale=2` renders at 2560x1440; `--codbo_max_fps=N` and `--codbo_r_vsync=0|1` set the game's own frame limiters (`com_maxfps`, `r_vsync`).

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 28fe1039 -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`) and an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), so that `game\default.xex` exists.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360>` builds `out\build\codbo.exe`.
4. Run `out\build\codbo.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

Code reached only through vtables or data pointers is invisible to the codegen: [tools/find-missing-functions.py](tools/find-missing-functions.py) scans the decrypted image (`out\image\default_image.bin`) for such targets and writes them to [config/discovered-functions.toml](config/discovered-functions.toml); the ones only a run of the game reveals are in [config/overrides.toml](config/overrides.toml).

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin d19ab030 -->
## Credits

- Call of Duty: Black Ops by Treyarch, published by Activision (2010).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin 4ac93aeb -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Activision or Treyarch. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

License: [GNU Affero General Public License v3.0](LICENSE) for this project's own code. Third-party components keep their own licences; the game's data and assets belong to their owners and are not included.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->