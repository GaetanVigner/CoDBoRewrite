// Functions of the XDK's libraries done by Any360's host code (any360/host/xdk_natives.h, any360/host/d3d_draw.h)
// instead of their recompiled code. Each binding keeps the function's own code as its fallback; --any360_xdk_natives=false
// runs the functions' own code alone. The addresses are this title's builds of the functions (Any360's
// titles/codbo/modules.json and d3d_names.json: each sits in a library range).
#include <bit>
#include <cstring>

#include <rex/cvar.h>

#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

REXCVAR_DEFINE_BOOL(codbo_xdk_natives_unchecked, false, "Game",
                    "The XDK natives bound here and not checked in this title's game yet (the D3D self-test and an "
                    "in-game run, 0 different): off, their functions' own code runs");

// The D3D device layout of this title's runtime (src/d3d_layout.h, generated from Any360's titles/codbo/d3d_layout.json),
// set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(codbo_d3d::kLayout), true);

// The guest function at `address` runs `handler(ctx, base, original)` once codbo_xdk_natives_unchecked is on, else its
// own code.
#define CODBO_BIND_UNCHECKED(address, ...)                                                                 \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    if (REXCVAR_GET(codbo_xdk_natives_unchecked)) {                                                        \
      __VA_ARGS__(ctx, base, &__imp__sub_##address);                                                       \
    } else {                                                                                               \
      __imp__sub_##address(ctx, base);                                                                     \
    }                                                                                                      \
  }

// The D3D runtime's GPU wait step (eight db16cyc pauses, then the device's stop flag at 10941, the ring's read
// pointer through 10896, the hang check through sub_824BE528): its six callers in the runtime (the swap's
// sub_824B4F60 among them) loop on it while the GPU has not passed a ring position or written a fence. On the
// console the pauses give the hardware thread's time away; recompiled they are nothing and the loop spins a
// processor. With the graphics on Any360 it sleeps until the GPU moves on instead (any360_d3d_wait_sleep). r3: a
// structure whose first word is the device. The D3D self-test (any360_d3d_selftest, Any360's docs/D3D.md: the D3D
// functions bound below, both ways on generated inputs) starts from here.
extern "C" void __imp__sub_824B3F38(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_824B3F38(PPCContext& __restrict ctx, uint8_t* base) {
  uint32_t device;
  std::memcpy(&device, base + ctx.r3.u32, 4);
  ::any360::host::rexglue::d3d::SawDevice(ctx, base, std::byteswap(device));
  ::any360::host::rexglue::xdk::D3dGpuWaitStep(ctx, base, &__imp__sub_824B3F38);
}

namespace {
namespace xn = ::any360::host::rexglue::xdk;
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace dd = ::any360::host::rexglue::d3d_draw;
}  // namespace

// The C runtime: the same instructions as Mirror's Edge's and (but memset, _stricmp) Crackdown's.
CODBO_BIND_UNCHECKED(825FB0C0, xn::CrtStrrchr)
CODBO_BIND_UNCHECKED(825FB2D0, xn::CrtMemset)
CODBO_BIND_UNCHECKED(825FD3B0, xn::CrtStricmp)
CODBO_BIND_UNCHECKED(825FD628, xn::CrtWcslen)
CODBO_BIND_UNCHECKED(82600200, xn::CrtGetExp)
CODBO_BIND_UNCHECKED(82609B58, xn::CrtMbtowc)

// The D3D runtime on this title's layout: resources' type and reference counts, the format block table, a texture's
// dimensions, the viewport and blend enables, the HiZ control's second byte, the shaders' link.
CODBO_BIND_UNCHECKED(824A4518, xn::D3dState<xs::ResourceType>)
CODBO_BIND_UNCHECKED(824A0378, xn::D3dState<xs::FormatBlock>)
CODBO_BIND_UNCHECKED(824A01B8, xn::D3dState<xs::TextureDimensions>)
CODBO_BIND_UNCHECKED(824A8E48, xn::D3dState<xs::ViewportEnable>)
CODBO_BIND_UNCHECKED(824A7CB0, xn::D3dState<xs::BlendEnable>)
CODBO_BIND_UNCHECKED(824A8040, xn::D3dState<xs::SeparateAlphaBlend>)
CODBO_BIND_UNCHECKED(824A9468, xn::D3dState<xs::Field<::any360::xdk::d3d_fields::kHiZControlByte1>>)
CODBO_BIND_UNCHECKED(824A4810, dd::ResourceAddRefOrOriginal)
CODBO_BIND_UNCHECKED(824A5638, dd::ResourceReleaseOrOriginal)
CODBO_BIND_UNCHECKED(824B2D88, dd::LinkShadersOrOriginal)

// The function D3DResource_Release calls on a resource whose count reached 0.
extern "C" void sub_824A50D0(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_824A50D0, true);

// The D3D self-test's cases: each bound function against its own code on generated inputs.
namespace {
namespace cs = ::any360::host::rexglue::d3d::state;
}  // namespace
ANY360_D3D_CASE(resource_type, "D3DResource GetType", __imp__sub_824A4518, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(format_block, "Format block", __imp__sub_824A0378, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(texture_dimensions, "Texture dimensions", __imp__sub_824A01B8,
                State<xs::TextureDimensions, cs::TextureDimensionInputs>);
ANY360_D3D_CASE(viewport_enable, "ViewportEnable", __imp__sub_824A8E48, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(blend_enable, "blend enable", __imp__sub_824A7CB0, State<xs::BlendEnable, cs::Blend>);
ANY360_D3D_CASE(separate_alpha_blend, "separate alpha blend", __imp__sub_824A8040,
                State<xs::SeparateAlphaBlend, cs::Blend>);
ANY360_D3D_CASE(hiz_control_byte1, "Field_D3D_SetHiZControlByte1", __imp__sub_824A9468,
                State<xs::Field<::any360::xdk::d3d_fields::kHiZControlByte1>,
                      cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlByte1>>);
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_824A4810, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_824A5638, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(shader_link, "shader link", __imp__sub_824B2D88, state::ShaderLink);
