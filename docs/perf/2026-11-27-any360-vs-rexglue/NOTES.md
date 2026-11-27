# Any360 against ReXGlue, uncapped (2026-11-27)

The same build of the title (CoDBoRewrite: the D3D GPU wait step bound, the game's frame limiter settings, the
runtime's frame report without the sampler; on Any360 81b3a4b), the same route, five launches a variant, alternating
(`runs.txt`, in launch order). Raw logs in `logs/`, private memory sampled every 5 s in `logs/*.mem.csv`, the
aggregation in `frame_lows.txt`. Scratch paths are replaced by `userdata` / `profile.txt` / `C:/Users/<user>`.

Machine: AMD Ryzen 7 7800X3D (the game on logical processors 0-7, nothing else launched meanwhile), NVIDIA GeForce
RTX 5070 Ti (driver 610.88), 32 GB, Windows 11; 2560x1440 window, the console's 1280x720 render (scale 1, no MSAA).

## Route

`--any360_input_script="14:start,18:start,22:start,26:start,32:start"`: Press START, Campaign, New Game, the default
difficulty. The intro video plays, then the first level (Operation 40, Cuba) starts with its scripted scene in the bar
(about 90-180 s after launch), then the player stands where the scene leaves him ("Checkpoint Reached"). A profile
copied from the owner's (`--user_data_root`, so the owner's own is not touched), already through the first-launch
screens.

Two windows, from the log's first line to the end of the launch (230 s):
- **from 185 s: the fixed scene**, the player standing in the bar, the same frames on both variants (the reference
  reaches the level about 10 s earlier, so a fixed time inside the bar scene would hold a different share of it);
- from 100 s: the bar scene and the standing tail together.

## Uncapped, the same way on both runtimes

- The game's own limiters: `--codbo_max_fps=0 --codbo_r_vsync=0` (src/frame_limit.cpp). The game waits for
  1000 / `com_maxfps` ms a frame (85 by default) and, while `r_vsync` is on (its default), paces its frames to the
  display's refresh: an average of exactly 60 FPS with frames carried over, on both runtimes, whatever the vblank rate.
  The settings write those two dvars before each of the game's frames; they are the game's code, so the same on both.
- The vblank rate the title waits on: `--vsync=false` (1000 vertical blanks a second on the runtime's GPU and on
  Any360's, which follows that setting) and `--any360_gpu_vblank_hz=1000` (Any360's explicitly).
- The host's present vsync: `ANY360_PRESENT_MODE=immediate` in the environment of every launch (the log says
  "swapchain ..., immediate"); the runtime's GPU follows `--vsync=false`.
- Checked in the logs: no plateau at 60 or at any rate; in the fixed scene the periods range from 159 to 194 FPS on
  Any360 and from 195 to 206 FPS on ReXGlue.

## Variants

- **Any360**: the defaults (all eight `any360::sys` groups, `any360::gfx`, the bound XDK function).
- **ReXGlue**: `--any360_gpu=false --any360_sys_groups=input --any360_xdk_natives=false`: the runtime's kernel and its
  GPU (D3D12), with only Any360's input group, because the runtime's own input does not see the input script
  (`--any360_sys_groups=none` stays in the main menu, checked in a launch: steady ~130 FPS for three minutes, no video,
  no load). The input group does no work a frame beyond reading the pad.
- Neither runs the CPU sampler (`--any360_gpu_profile`): see below.

## Result

`python tools/frame_lows.py runs.txt logs --after 185` (Any360's tool; one line every 10 s on Any360 with the
diagnostics off, every 5 s on the runtime's GPU; "median" = the median of the periods):

| Fixed scene (from 185 s) | Any360 | ReXGlue | Any360 vs ReXGlue | Rank test z |
|---|---:|---:|---:|---:|
| Average FPS (periods' mean; median) | 182.3 (187.9) | 204.2 (204.8) | -11% | -5.80 |
| 10% low FPS (mean; median) | 123.2 (125.6) | 178.0 (178.2) | -31% | -5.80 |
| 1% low FPS (mean; median) | 90.9 (92.1) | 160.2 (160.6) | -43% | -5.80 |
| Private memory (mean; max) | 3,651 MB; 3,701 MB | 3,756 MB; 3,976 MB | -3% | |

| Bar scene + fixed scene (from 100 s) | Any360 | ReXGlue | Any360 vs ReXGlue | Rank test z |
|---|---:|---:|---:|---:|
| Average FPS (mean; median) | 112.4 (95.1) | 144.2 (172.4) | -22% | -3.62 |
| 10% low FPS (mean; median) | 77.2 (84.4) | 118.5 (168.2) | -35% | -3.27 |
| 1% low FPS (mean; median) | 54.8 (36.2) | 77.1 (18.7) | no difference | +1.36 |
| Worst stall a launch (1% low; slowest frame) | 19.7 FPS; 253 ms | 14.7 FPS; 72 ms | higher 1% low | +2.61 |
| Private memory (mean; max) | 4,196 MB; 5,312 MB | 3,734 MB; 4,224 MB | +12% | |

Any360 is slower than ReXGlue on this route, most of all in its lows: in the fixed scene its frame times spread
(10% / 1% lows well under the average) where ReXGlue's stay tight. One Any360 launch (codbo_031) ran the fixed scene
at 159-166 FPS against 182-194 for the other four. Where Any360 loses its time here was not profiled in this refresh.

## The sampler: a first set discarded

A first set of five pairs (`with-sampler/`) ran with `--any360_gpu_profile` on both variants, because the runtime's
frame line was then logged only with it. Three Any360 launches with and three without it, alternating (the first pair
stayed in the menus on a freshly copied profile; the other two pairs followed the route), showed that it costs Any360
about 10% in the fixed scene (155-161 FPS with it, 172-180 without, ranges apart); what it costs the
runtime's GPU was not measured. The runtime's frame line no longer needs it (src/any360_graphics.cpp), and the
result above ran without it on both. For the record, the first set gave in the fixed scene Any360 154.7 / 105.6 /
81.2 FPS (average / 10% / 1% low) against ReXGlue 193.1 / 166.3 / 146.8.
