// Test routes started on a screen of the game rather than at a time (all off by default):
//   --codbo_menu_trace: every menu the game opens written to the log, with the seconds since the start;
//   --codbo_replay_file=<recording> --codbo_replay_anchor=<menu name, or * for the first menu>: the recording (an
//     any360_input_replay file) played on the first controller from the first time that menu opens, its first press
//     --codbo_replay_anchor_ms after it (any360::sys::Xam::SetInputReplay, on the input clock of
//     any360_input_frame_cap_ms);
//   --codbo_open_xboxlive_on=<menu name>: the first time that menu opens, the game opens menu_xboxlive too, as its own
//     "openmenu menu_xboxlive" would.
//
// sub_8236DDA0 (local client, UI context, menu) opens a menu; a menu's name is its first word. sub_8236DF18 (local
// client, UI context, name) opens a menu by its name; 8205194C is the game's string "menu_xboxlive".
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/ppc/func.h>

#include "any360/sys/input.h"
#include "any360/sys/xam.h"

REXCVAR_DEFINE_BOOL(codbo_menu_trace, false, "Game",
                    "Call of Duty: Black Ops: log every menu the game opens, with the seconds since the start");
REXCVAR_DEFINE_STRING(codbo_replay_file, "", "Game",
                      "Call of Duty: Black Ops: an input recording played from the first opening of "
                      "codbo_replay_anchor");
REXCVAR_DEFINE_STRING(codbo_replay_anchor, "", "Game",
                      "Call of Duty: Black Ops: the menu whose first opening starts codbo_replay_file (*: the first "
                      "menu)");
REXCVAR_DEFINE_INT32(codbo_replay_anchor_ms, 1000, "Game",
                     "Call of Duty: Black Ops: the milliseconds from the anchor menu's opening to the recording's first "
                     "press");
REXCVAR_DEFINE_STRING(codbo_open_xboxlive_on, "", "Game",
                      "Call of Duty: Black Ops: the menu whose first opening also opens menu_xboxlive");

REX_EXTERN(__imp__sub_8236DDA0);
REX_EXTERN(sub_8236DF18);

namespace {

constexpr uint32_t kMenuXboxLive = 0x8205194C;

const auto g_start = std::chrono::steady_clock::now();
std::atomic<bool> g_anchored{false};
std::atomic<bool> g_xboxlive_opened{false};

uint32_t Load(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, 4);
  return __builtin_bswap32(v);
}

bool Plausible(uint32_t address) { return address >= 0x40000000u && address < 0xF0000000u; }

std::string Text(const uint8_t* base, uint32_t address) {
  std::string s;
  if (!Plausible(address)) return s;
  for (size_t i = 0; i < 64; ++i) {
    const char c = char(base[address + i]);
    if (!c) break;
    s.push_back(c >= 0x20 && c < 0x7F ? c : '?');
  }
  return s;
}

double Seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now() - g_start).count(); }

bool Matches(const std::string& wanted, const std::string& name) { return wanted == "*" || wanted == name; }

void StartReplay(const std::string& menu) {
  const std::string path = REXCVAR_GET(codbo_replay_file);
  std::ifstream in(path, std::ios::binary);
  const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  any360::sys::InputRecording recording;
  std::string error;
  if (!any360::sys::InputRecording::Parse(text, recording, &error)) {
    REXLOG_WARN("Call of Duty: Black Ops route: {} not read: {}", path, error);
    return;
  }
  auto first = std::chrono::steady_clock::duration::zero();
  for (const auto& event : recording.events()) {
    if (!(event.state == any360::sys::GamepadState{})) {
      first = event.at;
      break;
    }
  }
  const auto from = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                        std::chrono::milliseconds(REXCVAR_GET(codbo_replay_anchor_ms))) -
                    first;
  REXLOG_INFO("Call of Duty: Black Ops route: {} ({} changes) from menu {} at {:.2f} s, its first press {} ms later",
              path, recording.events().size(), menu, Seconds(), REXCVAR_GET(codbo_replay_anchor_ms));
  any360::sys::XamState().SetInputReplay(std::move(recording), from);
}

}  // namespace

extern "C" REX_FUNC(sub_8236DDA0) {
  const uint32_t client = ctx.r3.u32, ui = ctx.r4.u32, menu = ctx.r5.u32;
  const uint32_t r1 = ctx.r1.u32;
  __imp__sub_8236DDA0(ctx, base);
  bool open_xboxlive = false;
  {
    const std::string name = Plausible(menu) ? Text(base, Load(base, menu)) : std::string();
    if (REXCVAR_GET(codbo_menu_trace)) {
      REXLOG_INFO("Call of Duty: Black Ops menu: {} opened at {:.2f} s (client {})", name, Seconds(), client);
    }
    const std::string anchor = REXCVAR_GET(codbo_replay_anchor);
    if (!anchor.empty() && !REXCVAR_GET(codbo_replay_file).empty() && Matches(anchor, name) &&
        !g_anchored.exchange(true)) {
      StartReplay(name);
    }
    const std::string on = REXCVAR_GET(codbo_open_xboxlive_on);
    if (!on.empty() && Matches(on, name) && !g_xboxlive_opened.exchange(true)) {
      REXLOG_INFO("Call of Duty: Black Ops route: opening menu_xboxlive on menu {} at {:.2f} s", name, Seconds());
      open_xboxlive = true;
    }
  }
  if (!open_xboxlive) return;
  PPCContext open = ctx;
  open.r1.u32 = r1;
  open.r3.u32 = client;
  open.r4.u32 = ui;
  open.r5.u32 = kMenuXboxLive;
  sub_8236DF18(open, base);
  REXLOG_INFO("Call of Duty: Black Ops route: menu_xboxlive {}", open.r3.u32 ? "opened" : "not found");
}
