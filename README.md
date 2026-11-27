# Call of Duty: Black Ops Rewrite

> [!IMPORTANT]
> ## Benchmark: Any360 against ReXGlue (2026-11-27, uncapped)
>
> Fixed scene: Operation 40, the player standing in the bar after its scripted scene (from 185 s to 230 s after launch).
>
> | | **Any360** | **ReXGlue** | **Any360 vs ReXGlue** | **Rank test z** |
> |---|---:|---:|---:|---:|
> | **Average FPS** (mean of periods; median of periods) | **182.3** (187.9) | **204.2** (204.8) | **-11%** | -5.80 |
> | **10% low FPS** (mean; median of periods) | **123.2** (125.6) | **178.0** (178.2) | **-31%** | -5.80 |
> | **1% low FPS** (mean; median of periods) | **90.9** (92.1) | **160.2** (160.6) | **-43%** | -5.80 |
> | **Private memory** (mean; max) | **3,651 MB**; 3,701 MB | **3,756 MB**; 3,976 MB | **-3%** | |
>
> With the scripted bar scene included (from 100 s): Any360 112.4 / 77.2 / 54.8 FPS (average / 10% / 1% low), 4,196 MB;
> ReXGlue 144.2 / 118.5 / 77.1 FPS, 3,734 MB (z -3.62, -3.27, +1.36: the 1% lows do not differ).
> Five launches a variant, alternating, frame rate uncapped on both (the game's `com_maxfps` and `r_vsync` off with
> `--codbo_max_fps=0 --codbo_r_vsync=0`, 1000 vertical blanks a second, no present vsync; no variant on a cap), no
> profiler on either. Route: New Game to the first level (`--any360_input_script`). ReXGlue = `--any360_gpu=false
> --any360_sys_groups=input --any360_xdk_natives=false` (its kernel and D3D12 GPU; Any360's input only, so the scripted
> route reaches the game). Any360 [81b3a4b](https://github.com/GaetanVigner/Any360/commit/81b3a4b).
> AMD Ryzen 7 7800X3D (game on logical processors 0-7), NVIDIA GeForce RTX 5070 Ti, 32 GB, Windows 11, 720p render.
> Raw logs and method: [docs/perf/2026-11-27-any360-vs-rexglue](docs/perf/2026-11-27-any360-vs-rexglue/NOTES.md).

**Call of Duty: Black Ops (Xbox 360, 2010), statically recompiled to native PC code and rewritten, step by step, onto [Any360](https://github.com/GaetanVigner/Any360).** It starts from a recompilation of the campaign and Zombies executable with ReXGlue v0.10.0, built directly on Any360 from its first day: the fifth title the toolkit runs, and the first ported with nothing written for it in Any360 but the system calls no title before it used.

**No game data and no game binaries are here.** You need your own copy of the game (the USA/Europe disc, title 41560855); the recompiled C++ is generated on your machine from your disc's `default.xex`.

## Where the rewrite stands

<!-- progress:begin -->
[![Call of Duty: Black Ops: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 255 of 255 on `any360::sys` |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 283 of 323 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 3 of 18,915 functions rewritten in C++ (0.02%) |

Updated 2026-11-27. Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

## What this is

The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` (the campaign and Zombies) fully translated (18,886 functions; the ones reached only through pointers are declared in [config/](config/)); `default_mp.xex`, the multiplayer, is not recompiled yet |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default; no call reaches ReXGlue's kernel, its local server's sockets on Any360's network (loopback: nothing leaves the machine) |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default; menus, a campaign level and Zombies drawn through `any360::gfx` at 60 FPS (1,700 to 1,800 draws a frame), 10 minutes in a level without a GPU reset |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | not started: the C runtime and XDK functions Any360 already has for the other titles are to be found in this executable and checked in game before they are bound |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

## Any360

[Any360](https://github.com/GaetanVigner/Any360) is the toolkit this rewrite is built on: a system layer, a renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next, and each piece is checked in the games before it is trusted.

- **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
- **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
- **`any360::xdk`**: the functions games link from the XDK (the C runtime's `memcpy`, `memmove`, `memset`, the vector copy), each with a reference model, unit tests and a benchmark, and compared with the game's own code on every call in game before it is bound.

The games rewritten on it, each with the same report of where it stands:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite) (this repository)

How it is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

## Running it on Any360

Both bindings are on by default: `codbo.exe` draws through `any360::gfx` and makes every Xbox system call on `any360::sys`. To run on ReXGlue's runtime instead, as recompiled:

```
codbo.exe --any360_gpu=false --any360_sys_groups=none
```

`--any360_sys_groups` also takes a list of groups (`stateless,files,objects,threads,memory,xam,input,audio`), to put only some of them on `any360::sys`.

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

## Building

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`) and an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), so that `game\default.xex` exists.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360>` builds `out\build\codbo.exe`.
4. Run `out\build\codbo.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

Code reached only through vtables or data pointers is invisible to the codegen: [tools/find-missing-functions.py](tools/find-missing-functions.py) scans the decrypted image (`out\image\default_image.bin`) for such targets and writes them to [config/discovered-functions.toml](config/discovered-functions.toml); the ones only a run of the game reveals are in [config/overrides.toml](config/overrides.toml).

## Credits

- Call of Duty: Black Ops by Treyarch, published by Activision (2010).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Activision or Treyarch. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.
