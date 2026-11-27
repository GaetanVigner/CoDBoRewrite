# Any360 against ReXGlue, uncapped (2026-11-27)

The same build of the title (CoDBoRewrite cea3f4b + the frame limiter settings, Any360 81b3a4b), the same route, five
launches a variant, alternating (`runs.txt`, in launch order). Raw logs in `logs/`, private memory sampled every 5 s
in `logs/*.mem.csv`, the aggregation in `frame_lows.txt`.

Machine: AMD Ryzen 7 7800X3D (game on cores 0-7, nothing else launched meanwhile), NVIDIA GeForce RTX 5070 Ti
(driver 610.88), 32 GB, Windows 11; 2560x1440 window, the console's 1280x720 render (scale 1, no MSAA).

## Route

`--any360_input_script="14:start,18:start,22:start,26:start,32:start"`: Press START, Campaign, New Game, the default
difficulty. The intro video plays, then the first level (Operation 40, Cuba) starts with its scripted scene in the bar,
then the player stands where the scene leaves him. Nothing in the window is random enough to change the route; the
measured window is every period logged from 100 s after the log's start to the end of the launch (230 s), so the bar
scene and the player standing in it, on both variants.

## Uncapped, the same way on both runtimes

- The game's own limiters: `--codbo_max_fps=0 --codbo_r_vsync=0` (src/frame_limit.cpp). The game waits for
  1000 / `com_maxfps` ms a frame (85 by default) and, while `r_vsync` is on (its default), paces its frames to the
  display's refresh: an average of exactly 60 FPS with frames carried over, on both runtimes, whatever the vblank rate.
  The settings write those two dvars before each of the game's frames; they are the game's code, so the same on both.
- The vblank rate the title waits on: `--vsync=false` (1000 vertical blanks a second on the runtime's GPU and on
  Any360's, which follows that setting) and `--any360_gpu_vblank_hz=1000` (Any360's explicitly).
- The host's present vsync: `ANY360_PRESENT_MODE=immediate` in the environment of every launch (the log says
  "swapchain ..., immediate"); the runtime's GPU follows `--vsync=false`.
- Checked in the logs: no plateau at 60 or at any rate; the measured periods range from 42 to 170 FPS on Any360 and
  from 32 to 210 FPS on ReXGlue.

## Variants

- **Any360**: the defaults (all eight `any360::sys` groups, `any360::gfx`, the bound XDK function).
- **ReXGlue**: `--any360_gpu=false --any360_sys_groups=input --any360_xdk_natives=false`: the runtime's kernel and its
  GPU (D3D12), with only Any360's input group, because the runtime's own input does not see the input script
  (`--any360_sys_groups=none` stays in the main menu, checked in a launch: steady ~130 FPS for three minutes, no video,
  no load). The input group does no work a frame beyond reading the pad.
- Both with `--any360_gpu_profile=profile.txt`: the runtime's GPU logs its frame line only with it, so both variants
  run the same sampler.

## Result

`python tools/frame_lows.py runs.txt logs --after 100` (Any360's tool; one line every 10 s on Any360 with the
diagnostics off, every 5 s on the runtime's GPU):

| | Any360 | ReXGlue | Any360 vs ReXGlue | Rank test z |
|---|---:|---:|---:|---:|
| Average FPS (periods' mean, median) | 97.3 (81.7) | 134.1 (149.6) | -27% | -3.97 |
| 10% low FPS (mean, median) | 66.6 (75.3) | 109.7 (153.4) | -39% | -3.63 |
| 1% low FPS (mean, median) | 47.6 (30.2) | 70.2 (17.5) | -32% (median +73%) | +1.33 (no difference) |
| Worst stall a launch (1% low, slowest frame) | 18.1 FPS, 186 ms | 13.7 FPS, 76 ms | | +2.61 (1% low) |
| Private memory (mean, max) | 4,491 MB, 5,350 MB | 4,126 MB, 4,534 MB | +9% | |

Any360 is slower in this scene on average and in the 10% lows (both past |z| 2). The 1% lows show no difference:
Any360's are higher in most periods (median), ReXGlue's mean is pulled up by its fast periods. Each launch's worst
period has a higher 1% low on Any360. Where Any360 loses its time in this scene was not profiled in this refresh.
