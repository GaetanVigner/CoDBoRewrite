// Functions of the XDK's libraries done by Any360's host code (any360/host/xdk_natives.h, any360/host/d3d_draw.h)
// instead of their recompiled code. Each binding keeps the function's own code as its fallback; --any360_xdk_natives=false
// runs the functions' own code alone. The addresses are this title's builds of the functions (Any360's
// titles/codbo/modules.json and d3d_names.json: each sits in a library range).
#include <bit>
#include <cstring>

#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

// The D3D device layout of this title's runtime (src/d3d_layout.h, generated from Any360's titles/codbo/d3d_layout.json),
// set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(codbo_d3d::kLayout), true);

// The guest function at `address` runs Any360's D3D handler `handler` (any360::host::rexglue::d3d_draw), with its
// own code as the fallback.
#define CODBO_BIND_D3D(address, handler)                                                                   \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    ::any360::host::rexglue::d3d_draw::handler(ctx, base, &__imp__sub_##address);                          \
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
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace xf = ::any360::xdk::d3d_fields;
}  // namespace

// The C runtime: the same instructions as Mirror's Edge's and (but memset, _stricmp) Crackdown's. The others Any360
// has natives for are found in the generated code by their instructions and bound at build time
// (any360_bind_xdk_crt in CMakeLists.txt).
ANY360_XDK_BIND(825FB0C0, CrtStrrchr)
ANY360_XDK_BIND(825FB2D0, CrtMemset)
ANY360_XDK_BIND(825FD3B0, CrtStricmp)
ANY360_XDK_BIND(825FD628, CrtWcslen)
ANY360_XDK_BIND(82600200, CrtGetExp)
ANY360_XDK_BIND(82609B58, CrtMbtowc)

// The D3D runtime on this title's layout: resources' type and reference counts, the format block table, a texture's
// dimensions, the viewport and blend enables, the shaders' link, the dirty registers' upload.
ANY360_XDK_BIND(824A4518, D3dState<xs::ResourceType>)
ANY360_XDK_BIND(824A0378, D3dState<xs::FormatBlock>)
ANY360_XDK_BIND(824A01B8, D3dState<xs::TextureDimensions>)
ANY360_XDK_BIND(824A8E48, D3dState<xs::ViewportEnable>)
ANY360_XDK_BIND(824A7CB0, D3dState<xs::BlendEnable>)
ANY360_XDK_BIND(824A8040, D3dState<xs::SeparateAlphaBlend>)
CODBO_BIND_D3D(824A4810, ResourceAddRefOrOriginal)
CODBO_BIND_D3D(824A5638, ResourceReleaseOrOriginal)
CODBO_BIND_D3D(824B2D88, LinkShadersOrOriginal)
// Its scheduling of the first three instructions aside, the same instructions as Mirror's Edge's sub_82815D78.
ANY360_XDK_BIND_WITH(824B20F0, D3dDirtyWords, codbo_d3d::kLayout.command_cursor)

// The D3D runtime's render state setters, through the device fields of this title's layout (mode_control,
// color_control, depth_control, depth_word, reset_index, wrapping, state_dirty). Each has the same instructions as
// Mirror's Edge's, offsets and dirty bits included (the newer XDK's fields sit where Mirror's Edge's do).
ANY360_XDK_BIND(824A7C18, D3dState<xs::CullMode>)
ANY360_XDK_BIND(824A7C78, D3dState<xs::AlphaTestEnable>)
ANY360_XDK_BIND(824A8138, D3dState<xs::AlphaFunc>)
ANY360_XDK_BIND(824A8380, D3dState<xs::ZWriteEnable>)
ANY360_XDK_BIND(824A7C48, D3dState<xs::Field<xf::kFillMode>>)
ANY360_XDK_BIND(824A8890, D3dState<xs::Field<xf::kMultiSampleAntiAlias>>)
ANY360_XDK_BIND(824A91D8, D3dState<xs::Field<xf::kPrimitiveResetEnable>>)
ANY360_XDK_BIND(824A9208, D3dState<xs::Field<xf::kPrimitiveResetIndex>>)
ANY360_XDK_BIND(824A83B0, D3dState<xs::Field<xf::kZFunc>>)
ANY360_XDK_BIND(824A8428, D3dState<xs::Field<xf::kTwoSidedStencilMode>>)
ANY360_XDK_BIND(824A8460, D3dState<xs::Field<xf::kStencilFunc>>)
ANY360_XDK_BIND(824A8490, D3dState<xs::Field<xf::kStencilFail>>)
ANY360_XDK_BIND(824A8500, D3dState<xs::Field<xf::kStencilPass>>)
ANY360_XDK_BIND(824A84C8, D3dState<xs::Field<xf::kStencilZFail>>)
ANY360_XDK_BIND(824A8530, D3dState<xs::Field<xf::kCcwStencilFunc>>)
ANY360_XDK_BIND(824A8560, D3dState<xs::Field<xf::kCcwStencilFail>>)
ANY360_XDK_BIND(824A85D0, D3dState<xs::Field<xf::kCcwStencilPass>>)
ANY360_XDK_BIND(824A8598, D3dState<xs::Field<xf::kCcwStencilZFail>>)
ANY360_XDK_BIND(824A9230, D3dState<xs::Field<xf::kAlphaToMaskEnable>>)
ANY360_XDK_BIND(824A9260, D3dState<xs::Field<xf::kAlphaToMaskOffsets>>)
ANY360_XDK_BIND(824A8AE8, D3dState<xs::Field<xf::kWrap0>>)
ANY360_XDK_BIND(824A8BF8, D3dState<xs::Field<xf::kWrap7>>)
// Found by body in the REA pass (unnamed for this title in Any360's DB; the same instructions as Crackdown's, offsets
// and dirty bits mapped through the layout): the stencil reference and masks, Wrap1-6. Wrap8-15 are not bound: their
// SQ_WRAPPING_1 word is dirty as 0x1000 in this XDK, 0x2000 in the native's (d3d_fields::Wrap).
ANY360_XDK_BIND(824A8600, D3dState<xs::Field<xf::kStencilRef>>)
ANY360_XDK_BIND(824A8620, D3dState<xs::Field<xf::kStencilMask>>)
ANY360_XDK_BIND(824A8640, D3dState<xs::Field<xf::kStencilWriteMask>>)
ANY360_XDK_BIND(824A8660, D3dState<xs::Field<xf::kCcwStencilRef>>)
ANY360_XDK_BIND(824A8680, D3dState<xs::Field<xf::kCcwStencilMask>>)
ANY360_XDK_BIND(824A86A0, D3dState<xs::Field<xf::kCcwStencilWriteMask>>)
ANY360_XDK_BIND(824A8B08, D3dState<xs::Field<xf::kWrap1>>)
ANY360_XDK_BIND(824A8B30, D3dState<xs::Field<xf::kWrap2>>)
ANY360_XDK_BIND(824A8B58, D3dState<xs::Field<xf::kWrap3>>)
ANY360_XDK_BIND(824A8B80, D3dState<xs::Field<xf::kWrap4>>)
ANY360_XDK_BIND(824A8BA8, D3dState<xs::Field<xf::kWrap5>>)
ANY360_XDK_BIND(824A8BD0, D3dState<xs::Field<xf::kWrap6>>)

// The render state, HiZ and sampler getters, recognised by body against Crackdown's (tools/native_recognise.py: the same
// instructions, or the same with fields moved as the two layouts name them); each reads only fields CoD's layout has.
ANY360_XDK_BIND(824A7C38, D3dState<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kCullMode>>)  // D3DDevice_GetRenderState_CullMode
ANY360_XDK_BIND(824A7C68, D3dState<xs::Field<xf::kGetFillMode>>)  // D3DDevice_GetRenderState_FillMode
ANY360_XDK_BIND(824A7CA0, D3dState<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaTestEnable>>)  // D3DDevice_GetRenderState_AlphaTestEnable
ANY360_XDK_BIND(824A7D30, D3dState<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kBlendEnable>>)  // D3DDevice_GetRenderState_AlphaBlendEnable
ANY360_XDK_BIND(824A7DC0, D3dState<xs::Field<xf::kGetBlendOp>>)  // D3DDevice_GetRenderState_BlendOp
ANY360_XDK_BIND(824A7E50, D3dState<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kSrcBlend>>)  // D3DDevice_GetRenderState_SrcBlend
ANY360_XDK_BIND(824A7EE0, D3dState<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kDestBlend>>)  // D3DDevice_GetRenderState_DestBlend
ANY360_XDK_BIND(824A7F50, D3dState<xs::Field<xf::kGetBlendOpAlpha>>)  // D3DDevice_GetRenderState_BlendOpAlpha
ANY360_XDK_BIND(824A8158, D3dState<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaFunc>>)  // D3DDevice_GetRenderState_AlphaFunc
ANY360_XDK_BIND(824A83A0, D3dState<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kZWriteEnable>>)  // D3DDevice_GetRenderState_ZWriteEnable
ANY360_XDK_BIND(824A83D8, D3dState<xs::Field<xf::kGetZFunc>>)  // D3DDevice_GetRenderState_ZFunc
ANY360_XDK_BIND(824A8450, D3dState<xs::Field<xf::kGetTwoSidedStencilMode>>)  // D3DDevice_GetRenderState_TwoSidedStencilMode
ANY360_XDK_BIND(824A8480, D3dState<xs::Field<xf::kGetStencilFunc>>)  // D3DDevice_GetRenderState_StencilFunc
ANY360_XDK_BIND(824A84B8, D3dState<xs::Field<xf::kGetStencilFail>>)  // D3DDevice_GetRenderState_StencilFail
ANY360_XDK_BIND(824A84F0, D3dState<xs::Field<xf::kGetStencilZFail>>)  // D3DDevice_GetRenderState_StencilZFail
ANY360_XDK_BIND(824A8520, D3dState<xs::Field<xf::kGetStencilPass>>)  // D3DDevice_GetRenderState_StencilPass
ANY360_XDK_BIND(824A8550, D3dState<xs::Field<xf::kGetCcwStencilFunc>>)  // D3DDevice_GetRenderState_CCW_StencilFunc
ANY360_XDK_BIND(824A8588, D3dState<xs::Field<xf::kGetCcwStencilFail>>)  // D3DDevice_GetRenderState_CCW_StencilFail
ANY360_XDK_BIND(824A85C0, D3dState<xs::Field<xf::kGetCcwStencilZFail>>)  // D3DDevice_GetRenderState_CCW_StencilZFail
ANY360_XDK_BIND(824A85F0, D3dState<xs::Field<xf::kGetCcwStencilPass>>)  // D3DDevice_GetRenderState_CCW_StencilPass
ANY360_XDK_BIND(824A88B0, D3dState<xs::Field<xf::kGetMultiSampleAntiAlias>>)  // D3DDevice_GetRenderState_MultiSampleAntiAlias
ANY360_XDK_BIND(824A8D58, D3dState<xs::Field<xf::kGetWrap1>>)  // D3DDevice_GetRenderState_Wrap1
ANY360_XDK_BIND(824A8D68, D3dState<xs::Field<xf::kGetWrap2>>)  // D3DDevice_GetRenderState_Wrap2
ANY360_XDK_BIND(824A8D78, D3dState<xs::Field<xf::kGetWrap3>>)  // D3DDevice_GetRenderState_Wrap3
ANY360_XDK_BIND(824A8D98, D3dState<xs::Field<xf::kGetWrap5>>)  // D3DDevice_GetRenderState_Wrap5
ANY360_XDK_BIND(824A8DB8, D3dState<xs::Field<xf::kGetWrap7>>)  // D3DDevice_GetRenderState_Wrap7
ANY360_XDK_BIND(824A91F8, D3dState<xs::Field<xf::kGetPrimitiveResetEnable>>)  // D3DDevice_GetRenderState_PrimitiveResetEnable
ANY360_XDK_BIND(824A9250, D3dState<xs::Field<xf::kGetAlphaToMaskEnable>>)  // D3DDevice_GetRenderState_AlphaToMaskEnable
ANY360_XDK_BIND(824A93F8, D3dState<xs::Field<xf::kGetHiZControlBit3>>)  // D3D_GetHiZControlBit3
ANY360_XDK_BIND(824A9428, D3dState<xs::Field<xf::kGetHiZControlBit2>>)  // D3D_GetHiZControlBit2
ANY360_XDK_BIND(824A9458, D3dState<xs::Field<xf::kGetHiZControlBit5>>)  // D3D_GetHiZControlBit5
ANY360_XDK_BIND(824A9968, D3dState<xs::Field<xf::kGetMaxAnisotropy>>)  // D3DDevice_GetSamplerState_MaxAnisotropy
ANY360_XDK_BIND(824A9B30, D3dState<xs::Field<xf::kGetMaxMipLevel>>)  // D3DDevice_GetSamplerState_MaxMipLevel

// XAudio's XMA submit (xdk::XAudioXmaSubmit): the same instructions as Split/Second's; no stack slot kept (Any360's
// xdk_xaudio_xma_builds_tests: codbo 8253C0B0 kNone).
ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT(8253C0B0, kNone)
ANY360_XDK_BIND(824A93D8, D3dState<xs::Field<xf::kHiZControlBit3>>)
ANY360_XDK_BIND(824A9408, D3dState<xs::Field<xf::kHiZControlBit2>>)
ANY360_XDK_BIND(824A9438, D3dState<xs::Field<xf::kHiZControlBit5>>)
ANY360_XDK_BIND(824A9468, D3dState<xs::Field<xf::kHiZControlByte1>>)

// floor (432 static call sites), matched on Any360 0.1.1222. Any360 declares the native unchecked: CoD's own code runs
// until that changes or the title runs with any360_xdk_unchecked; any360_xdk_verify compares both sides either way.
ANY360_XDK_BIND(825F82E0, CrtFloorNative)  // floor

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
ANY360_D3D_CASE(dirty_words, "dirty words", __imp__sub_824B20F0, DirtyUpload<48, true>);
