# Call of Duty: Black Ops Rewrite

**Call of Duty: Black Ops (Xbox 360, 2010), statically recompiled to native PC code and rewritten, step by step, onto [Any360](https://github.com/GaetanVigner/Any360).** It starts from a recompilation of the campaign and Zombies executable with ReXGlue v0.10.0, built directly on Any360 from its first day: the fifth title the toolkit runs, and the first ported with nothing written for it in Any360 but the system calls no title before it used.

**No game data and no game binaries are here.** You need your own copy of the game (the USA/Europe disc, title 41560855); the recompiled C++ is generated on your machine from your disc's `default.xex`.

## Where the rewrite stands

<!-- progress:begin -->
[![Call of Duty: Black Ops: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 21 of 255 on `any360::sys`, 234 more ready in Any360 (opt-in) |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 283 of 323 Xbox 360 GPU features (opt-in) |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 1 of 18,915 functions rewritten in C++ (0.01%) |

Updated 2026-11-11. Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

## What this is

The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` (the campaign and Zombies) fully translated (18,886 functions; the ones reached only through pointers are declared in [config/](config/)); `default_mp.xex`, the multiplayer, is not recompiled yet |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | every call the game imports exists in `any360::sys` (the four only this game uses were added for it), but the game does not run on the full binding yet: it stops after its first network calls (see known problems). Opt-in: `--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio` |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | opt-in: `--any360_gpu=true`; the game draws its first scenes through `any360::gfx` at 60 FPS (1,400 to 1,700 draws a frame), on ReXGlue's kernel |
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

Both bindings are opt-in:

```
codbo.exe --any360_gpu=true --any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio
```

`--any360_gpu=true` draws the game through `any360::gfx`; `--any360_sys_groups` puts the Xbox system calls on `any360::sys`. Without them the game runs on ReXGlue's runtime, as recompiled.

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
