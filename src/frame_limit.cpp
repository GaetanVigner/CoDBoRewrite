// The game's own frame limiters, as settings. sub_823341E0 (the game's frame) waits until 1000 / com_maxfps
// milliseconds have passed since the last frame (com_maxfps <= 0: 1 ms at most) and, while the r_vsync dvar is on,
// paces frames to the display's refresh (1000 / 60 ms a frame on average, carried over from frame to frame).
// --codbo_max_fps=N and --codbo_r_vsync=0|1 set those dvars before each frame; -1 (the default) leaves the game's
// values. Both are the game's own code, so they act the same on every runtime: benchmarks run with
// --codbo_max_fps=0 --codbo_r_vsync=0 on Any360 and on the runtime's GPU alike.
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/platform.h>
#include <rex/ppc/context.h>
#include <rex/ppc/func.h>

REXCVAR_DEFINE_INT32(codbo_max_fps, -1, "Game",
                     "Call of Duty: Black Ops: the game's frame limiter, frames a second (com_maxfps; 0: none, -1: the "
                     "game's own value)");
REXCVAR_DEFINE_INT32(codbo_r_vsync, -1, "Game",
                     "Call of Duty: Black Ops: the game paces its frames to the display's refresh (r_vsync; 0: off, 1: "
                     "on, -1: the game's own value)");

REX_EXTERN(__imp__sub_823341E0);

namespace {

constexpr uint32_t kComMaxFps = 0x831483BC;  // the dvar_t* of com_maxfps (an int, registered at 85, 0-1000)
constexpr uint32_t kRVsync = 0x83CF67E8;     // the dvar_t* of r_vsync (a bool, registered on)
constexpr uint32_t kDvarCurrent = 24;        // a dvar's current value: an int (big-endian) or a bool (one byte)

bool Plausible(uint32_t address) { return address >= 0x10000 && address < 0xE0000000u; }

uint32_t Load(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, 4);
  return __builtin_bswap32(v);
}

void Store(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

void Note(bool& logged, const char* name, int32_t from, int32_t to) {
  if (logged) return;
  REXLOG_INFO("Call of Duty: Black Ops: {} {} -> {} (setting)", name, from, to);
  logged = true;
}

}  // namespace

extern "C" REX_FUNC(sub_823341E0) {
  if (const int32_t wanted = REXCVAR_GET(codbo_max_fps); wanted >= 0) {
    if (const uint32_t dvar = Load(base, kComMaxFps); Plausible(dvar)) {
      const int32_t current = static_cast<int32_t>(Load(base, dvar + kDvarCurrent));
      if (current != wanted) {
        static bool logged = false;
        Note(logged, "com_maxfps", current, wanted);
        Store(base, dvar + kDvarCurrent, static_cast<uint32_t>(wanted));
      }
    }
  }
  if (const int32_t wanted = REXCVAR_GET(codbo_r_vsync); wanted >= 0) {
    if (const uint32_t dvar = Load(base, kRVsync); Plausible(dvar)) {
      uint8_t& current = base[dvar + kDvarCurrent];
      if (current != uint8_t(wanted != 0)) {
        static bool logged = false;
        Note(logged, "r_vsync", current, wanted != 0);
        current = uint8_t(wanted != 0);
      }
    }
  }
  __imp__sub_823341E0(ctx, base);
}
