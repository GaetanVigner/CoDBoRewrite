# Any360's ready natives bound: verify and A/B (2026-12-23/24)

Two builds of the title on the same Any360 checkout, v0.1.1152 (b7ff2284), so they differ only in the port's binds:
- **before**: CoDBoRewrite main (b077182): the GPU wait step bound, the 16 earlier natives behind
  `--codbo_xdk_natives_unchecked` (off: their own code runs).
- **after**: the binds of this change: the 16 earlier natives on by default, 26 render state setters and the dirty
  words upload (ROADMAP's ready list), 12 more setters found by body (stencil reference and masks, Wrap1-6), 33 render
  state / HiZ / sampler getters, XAudio's XMA submit, D3DDevice_CreateTexture, and the C runtime found by shape
  (asin/acos, ceil, 5 ctype, exp, pow, strtol and its core). memcpy (825F8A40) is left to its own code.

## Verify (`verify/`)

Untimed, minimized, route1 replay, 150 s, `--any360_xdk_verify=true --any360_xdk_unchecked=true --any360_d3d_selftest=true`.

| run | build | GPU, cores | calls verified | different |
|---|---|---|---:|---:|
| verify1-rtx.log | the after build before the getters, XMA submit and CreateTexture, memcpy bound | RTX 5070 Ti, 8-11 | 138,000,000 | 1,328, all memcpy |
| verify2-radeon.log | after (as measured below) | Radeon iGPU, 12-15 | 4,000,000 | 0 |

memcpy: 1,328 of 120.3 M calls different, every logged one a 14,864-byte copy from 83F00200 / 83EF19C0 onto a game
thread's stack. Cause suspected (the source rewritten by another thread between the two copies), not proven; Any360's
unit test of this build's memcpy (601,587 calls, these sizes and alignments) gives 0 different. memcpy stays unbound
until an in-game verify with the verify mode's "source rewritten meanwhile" count (Any360 0.1.1204). Verify 1 also counts 8,776 memcpy
calls different at first and the same when run again (another thread wrote meanwhile), which points the same way.

The D3D self-test did not finish in either run: it works in slices beside the game and the 150 s ended on its 8th
case (verify 1: up to Resource AddRef) and its 6th (verify 2), so it reported nothing. The earlier natives' 10 cases
passed it on 2026-12-03 (0 different, archived in Any360's docs/perf/archive/2026-12-03-codbo-d3d-selftest);
the dirty words, the setters, the getters and CreateTexture have no self-test result here, only the verify mode's.

Bound and not called on the route in either run: wcslen (825FD628) and mbtowc (82609B58). Not compared by the verify
mode, which does not cover them: AddRef, Release and the shaders' link (their 2026-12-03 self-test result stands). The
38 setters and 33 getters are counted together (render state, D3D state field), not address by address.

Calls per native (verify 1, then 2): dirty words 6.88 M / 1.16 M, character class 1.83 M / 864 k, memset 2.05 M / 426 k,
D3D state field 1.82 M / 387 k, render state 1.36 M / 241 k, XMA submit - / 225 k, pow 876 k / 151 k, _get_exp 810 k /
148 k, format block 858 k / 85 k, ceil 539 k / 78 k, u64 to double 186 k / 159 k, exp 165 k / 44 k, resource type 233 k /
15 k, D3D blend 63 k / 12 k, strtol 41 k / 7.6 k, _stricmp 2,260 / 295, asin/acos 392 / 0, texture size 14 / 8,
CreateTexture - / 2, strrchr 2 / 1.

The texture at 1D9D0000 (format 23, depth, a resolve's destination) that 0.1.983 uploaded again and again (5,059 ms of
untile and swap in 45 s): uploaded once in verify 1's 150 s (0.48 ms); in verify 2 (the Radeon at ~7.5 FPS, another
part of the route) 14-38 times a 10 s period, 41 ms in all.

## A/B (`runs.txt`, `logs/`, `frame_lows.txt`)

Lot G: logical processors 8-11 (`--any360_cpu_affinity=0xF00`), the RTX 5070 Ti; 2560x1440 (scale 2), uncapped
(`--vsync=false --any360_gpu_vblank_hz=1000 --codbo_max_fps=0 --codbo_r_vsync=0`, present mode immediate); route1
replay, 90 s a launch, five launches a build, alternating. `tools/frame_lows.py` (Any360) over the periods without
diagnostics.

| | steady FPS mean (median) | 10% low | 1% low | private MB | CPU% of the allowed | GPU% | FPS per CPU% |
|---|---:|---:|---:|---:|---:|---:|---:|
| before | 79.1 (87.0) | 52.5 | 31.0 | 4,674 | 98 | 57 | 0.20 |
| after | 63.2 (70.4) | 45.4 | 23.5 | 4,381 | 99 | 53 | 0.16 |

Rank test, before against after: FPS z +1.30, 10% low +0.82, 1% low +1.18; dips' 1% low +0.73, slowest frame -0.52;
CPU -0.41, GPU +0.59. No difference is beyond the launches' spread (|z| > 2). The means above mix periods that are
unequal in number and in place on the route, and two launches disturbed from outside (below): not a measure of the builds. The series is thin: 90 s of route1 leaves 6 (before)
and 9 (after) clean periods over five launches, none in one launch of each build, with steady FPS from 18 to 99
depending on where on the route the period falls, and the four processors are saturated on both builds. Resolving a few percent takes a longer window of the route or more launches.

Read second by second (fn-handler, 2026-12-24): launches 1 and 2 (before_01, after_02) were disturbed by a process
outside the game, cause unknown, from about 00:10:25 to 00:12:13, both builds at 16-23 FPS then. On the same clean
seconds of the route in launches 3-10 (46-52 s), before 98.5 FPS, after 97.8. The gap in the table above comes mostly
from where each build's clean periods fall, not from the builds. A rerun on the 150 s bar scene, the same seconds
compared in both builds, the five busiest processes logged every 10 s, disturbed launches replaced, and a profile of
each build is required before a release.

The self-test of AddRef, Release and the shaders' link (2026-12-03): each ran CoD's own function (sub_824A4810,
sub_824A5638, sub_824B2D88, the link with its r3-r6 arguments) against the native, 3,000 calls on generated inputs on a
copy of CoD's device in game, 0 different. The native link has changed since only by the fix that run made (9c885894).

Scratch paths are replaced by `userdata` and `C:/Users/<user>`.

## Rerun on the bar scene (`bar-scene/`, 2026-12-24 00:59-01:31)

The same two builds, lot G, uncapped, 2560x1440, route1 replay 150 s a launch (menus, the intro, then the bar scene
from about 90 s), alternating. Every 10 s the five busiest processes and the whole machine's processor time outside the
game were sampled; a launch where the processes outside the game used more than one core over a 10 s sample is marked
DISTURBED in runs.txt and left out (before_01: a unit test at 99 % of a core at the start; before_11-13: the desktop in
use, up to 2.8 cores; the sample counts the whole machine, not only lot G's cores). The clean launches used at most
0.78 cores outside the game. Clean: before 03, 05, 07, 09; after 02, 04, 06, 08, 10.

Compared on the same seconds of the route in both builds (`same_seconds.py`: each launch's periods without diagnostics,
by seconds from the log's first line), each launch's mean over the window, rank test across launches:

| 90-150 s (the bar scene) | after | before | z (after against before) |
|---|---:|---:|---:|
| FPS | 66.2 | 66.5 | +0.98 |
| 10% low | 38.1 | 44.4 | -0.49 |
| 1% low | 20.8 | 24.0 | -0.24 |

Over 50-150 s: FPS 66.3 against 70.3 (z +0.24), 10% low 39.2 against 47.2 (z -1.22), 1% low 20.0 against 24.8 (z -0.49).
One before launch (before_07: 91.6 FPS, 1% low 41.1 over 90-150 s) pulls the before means up; the other three sit with
the after launches (medians over launches, FPS / 10% / 1% low: after 65.0 / 33.9 / 22.5, before 60.2 / 39.6 / 20.5).
No difference on the bar scene: 4 + 5 clean launches, every z within ±1.22.

Profiles of the bar scene (`bar-scene/profile-*`, `--any360_profile_after=85 --any360_profile_seconds=60`, one untimed
launch a build, lot G; the machine was busy outside the game meanwhile, up to 3.8 and 5.6 cores): the same picture in
both builds. 40% (before) and 42% (after) of the processor time sampled is spent in functions that take the runtime's global lock, which the
recompiled code enters for `mfmsr` / `mtmsrd r13` around a reservation (`ldarx` / `stdcx.`): first sub_825450A8,
sub_82545308, sub_82546470, sub_82546628, sub_825462F8, sub_825463E0 and sub_82545618 (33.1% before, 35.7% after), a
lock-free list (a 64-bit compare and swap with a counter, retried until it holds; elements copied with memcpy) outside
every library range of titles/codbo/modules.json. The host side is the lock's: SRW lock acquire, release and sleep,
`Mtx_lock`, `global_critical_region::mutex`. The natives bound here are not in the picture; memcpy (still its own code)
is 2.2% and 1.8%.
