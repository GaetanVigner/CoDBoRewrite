// The game's own fatal errors in the log. sub_82332180 is the routine every fatal error of the game goes through
// (code in r3, a printf format in r4, its arguments from r5); it ends the game with a write to a read-only page,
// which says nothing about the error. Its message is written to the log first, then the game's own routine runs.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include <rex/logging.h>
#include <rex/platform.h>
#include <rex/ppc/context.h>
#include <rex/ppc/func.h>

REX_EXTERN(__imp__sub_82332180);

namespace {

const uint8_t* Host(const uint8_t* base, uint32_t address) {
#if REX_PLATFORM_WIN32
  return base + address + (address >= 0xE0000000u ? 0x1000u : 0u);  // the runtime's physical heaps, a page on
#else
  return base + address;
#endif
}

// A guest C string, at most `limit` bytes; empty for a null or implausible address.
std::string GuestString(const uint8_t* base, uint32_t address, size_t limit = 1024) {
  if (address < 0x10000) return "(null)";
  const char* text = reinterpret_cast<const char*>(Host(base, address));
  return std::string(text, strnlen(text, limit));
}

// The format with its first arguments in place: %s, %d / %i / %u, %x and %c from r5 to r10 (the rest are on the
// stack and shown as they stand), enough for the game's messages.
std::string Format(const PPCContext& ctx, const uint8_t* base) {
  const std::string format = GuestString(base, ctx.r4.u32);
  const uint32_t args[] = {ctx.r5.u32, ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, ctx.r9.u32, ctx.r10.u32};
  size_t next = 0;
  std::string out;
  for (size_t i = 0; i < format.size(); ++i) {
    const char c = format[i];
    if (static_cast<unsigned char>(c) < 0x20 && c != '\n') continue;  // the game's colour and channel codes
    if (c != '%' || i + 1 >= format.size()) {
      out += c;
      continue;
    }
    size_t j = i + 1;
    while (j < format.size() && std::strchr("-+ #0123456789.l", format[j])) ++j;
    const char kind = j < format.size() ? format[j] : '%';
    if (kind == '%') {
      out += '%';
    } else if (next >= 6) {
      out += format.substr(i, j - i + 1);
    } else {
      const uint32_t value = args[next++];
      char text[16];
      switch (kind) {
        case 's': out += GuestString(base, value); break;
        case 'd': case 'i': out += std::to_string(static_cast<int32_t>(value)); break;
        case 'u': out += std::to_string(value); break;
        case 'x': case 'X': std::snprintf(text, sizeof text, "%X", value); out += text; break;
        case 'c': out += static_cast<char>(value); break;
        default: out += format.substr(i, j - i + 1); break;
      }
    }
    i = j;
  }
  return out;
}

}  // namespace

extern "C" REX_FUNC(sub_82332180) {
  REXLOG_ERROR("Call of Duty: Black Ops fatal error {} (from {:08X}): {}", ctx.r3.u32, static_cast<uint32_t>(ctx.lr),
               Format(ctx, base));
  __imp__sub_82332180(ctx, base);
}
