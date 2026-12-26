// The button assets of each fastfile the game loads, written to the log when --codbo_glyph_trace is set (off by
// default): for each asset whose name holds "button", its type, its name, its header and that header's first 0x60
// bytes, plus the name an image keeps at +148. docs/GLYPHS.md, step 2: it names the button materials and images (such
// as ui_button_xenon_3d_a_32x32) as the zone loads and shows where their D3D headers sit, for the glyph adapter.
//
// sub_8220BC90 (asset, allow override) links one loaded asset into the asset pool: the asset's type at +0, its header
// at +4. sub_821F6DA0 (asset) gives an asset's name, whatever its type. sub_8259AE10 builds a streamed image's path
// "images\%d\%s" from the image's byte at +145 and its name at +148. sub_825951F8 (name) registers a material by
// its name (the material asset, type 6) and returns its header: the button prompts' materials (ui_button_xenon_*) come
// through it, not through the asset link.
#include <cctype>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <set>
#include <string>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/ppc/func.h>

REXCVAR_DEFINE_BOOL(codbo_glyph_trace, false, "Game",
                    "Call of Duty: Black Ops: log the button assets of each fastfile as it loads (type, name, header)");

REX_EXTERN(__imp__sub_8220BC90);
REX_EXTERN(sub_821F6DA0);
REX_EXTERN(__imp__sub_825951F8);

namespace {

constexpr uint32_t kImageName = 148;

uint32_t Load(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, 4);
  return __builtin_bswap32(v);
}

bool Plausible(uint32_t address) { return address >= 0x40000000u && address < 0xF0000000u; }

std::string Text(const uint8_t* base, uint32_t address, size_t limit) {
  std::string s;
  if (!Plausible(address)) return s;
  for (size_t i = 0; i < limit; ++i) {
    const char c = char(base[address + i]);
    if (!c) break;
    s.push_back(c >= 0x20 && c < 0x7F ? c : '?');
  }
  return s;
}

bool HasButton(std::string name) {
  for (char& c : name) c = char(std::tolower(static_cast<unsigned char>(c)));
  return name.find("button") != std::string::npos;
}

}  // namespace

extern "C" REX_FUNC(sub_8220BC90) {
  // Read before the link, as the game's own override pass does (sub_8220E8E8 takes the name, then links): once linked,
  // an overridden asset's header can already be freed (a guest read fault on 0.1.1495 when read after).
  if (REXCVAR_GET(codbo_glyph_trace) && Plausible(ctx.r3.u32)) {
    const uint32_t asset = ctx.r3.u32;
    PPCContext probe = ctx;
    sub_821F6DA0(probe, base);
    const std::string name = Text(base, probe.r3.u32, 128);
    if (HasButton(name)) {
      const uint32_t type = Load(base, asset), header = Load(base, asset + 4);
      std::string words;
      if (Plausible(header)) {
        for (uint32_t w = 0; w < 0x60; w += 4) words += fmt::format(" {:08X}", Load(base, header + w));
      }
      const std::string image_name = Plausible(header) ? Text(base, Load(base, header + kImageName), 128) : std::string();
      REXLOG_INFO("Call of Duty: Black Ops glyph trace: type {} {} header {:08X} (+148: {}):{}", type, name, header,
                  image_name, words);
    }
  }
  __imp__sub_8220BC90(ctx, base);
}

extern "C" REX_FUNC(sub_825951F8) {
  const uint32_t name_address = ctx.r3.u32;
  __imp__sub_825951F8(ctx, base);
  if (!REXCVAR_GET(codbo_glyph_trace)) return;
  const std::string name = Text(base, name_address, 128);
  if (!HasButton(name)) return;
  {
    static std::mutex mutex;
    static std::set<std::string> seen;
    std::lock_guard lock(mutex);
    if (!seen.insert(name).second) return;
  }
  const uint32_t header = ctx.r3.u32;
  std::string words;
  if (Plausible(header)) {
    for (uint32_t w = 0; w < 0x60; w += 4) words += fmt::format(" {:08X}", Load(base, header + w));
  }
  REXLOG_INFO("Call of Duty: Black Ops glyph trace: material {} header {:08X}:{}", name, header, words);
}
