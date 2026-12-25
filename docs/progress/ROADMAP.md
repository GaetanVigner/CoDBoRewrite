# Call of Duty: Black Ops: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

243 of 255 imports run on `any360::sys`; 12 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| xam | 1 | 0 | 0 | 0 | 1 |
| video | 11 | 0 | 0 | 11 | 0 |

<details><summary>xam: 1 calls</summary>

`NetDll_XNetGetConnectStatus` (stub)

</details>

<details><summary>video: 11 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU); menus, a campaign level and Zombies drawn through `any360::gfx` at 60 FPS, 10 minutes in a level with no GPU reset since the translator's forward jumps stay in one pass.

- Models that flicker in the first seconds of a level (draws skipped while their pipelines compile in the background).
- Short green artifacts at the start of a level, and lighting that shifts with the camera's rotation.
- Dotted artifacts on some items (also on ReXGlue's Vulkan backend: the shared translator).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK audio (XAudio, XMA) | 713 | 40,271 | 1 | 0 | 712 |
| XDK D3D runtime | 564 | 32,844 | 82 | 0 | 482 |
| XAPI (Win32 layer over the kernel and XAM) | 388 | 23,799 | 2 | 0 | 386 |
| C runtime (CRT) | 359 | 23,360 | 7 | 0 | 352 |
| XDK D3DX and XGraphics (shader compiler) | 272 | 13,890 | 0 | 0 | 272 |
| XDK Xbox Live and voice (XOnline, XHV) | 142 | 9,356 | 0 | 0 | 142 |
| zlib 1.2.3 | 32 | 5,091 | 0 | 0 | 32 |
| library functions among the game code | 2 | 292 | 0 | 0 | 2 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Bink video | 130 | 15,759 |

## 5. Game code as portable C++

16,311 of 16,313 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 823xxxxx | 3,983 | 253,458 | 2 | 0 |
| code 822xxxxx | 3,793 | 259,828 | 0 | 0 |
| code 825xxxxx | 3,270 | 226,472 | 0 | 0 |
| code 821xxxxx | 2,610 | 226,810 | 0 | 0 |
| code 824xxxxx | 2,359 | 168,887 | 0 | 0 |
| code 826xxxxx | 296 | 5,997 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Play the campaign past its first level and Zombies past a few rounds on the default binding: saves, sound, the gamepad.
- Recompile `default_mp.xex`, the multiplayer executable.
- Find the XDK and C runtime functions Any360 already has (`memcpy`, `memset`, the string functions) in this executable and bind them after a check in game.

## Known problems

- With only some system groups switched, the game can report a missing asset (`couldn't find shell shock 'flashbang'`) or stop drawing: each group alone needs the others' objects (events, APCs, completion ports), so those runs say little; the full binding is what counts.
