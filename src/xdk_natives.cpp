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

// The D3D device layout of this title's runtime (d3d_layout.h, written by the build from Any360's titles/codbo/d3d_layout.json),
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

// XAPI: the thread's last error (xdk::XapiGetLastError, xdk::XapiSetLastError).
ANY360_XDK_BIND(824DD628, XapiGetLastError)
ANY360_XDK_BIND(824DD5D8, XapiSetLastError)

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
ANY360_D3D_BIND(824B2D88, LinkShadersWith<3, 8, 20, 9>)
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

// floor (432 static call sites), a build tools/xdk_crt.py does not match.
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
ANY360_D3D_CASE(shader_link, "shader link", __imp__sub_824B2D88, state::ShaderLinkWith<3, 8, 20, 9>);
ANY360_D3D_CASE(dirty_words, "dirty words", __imp__sub_824B20F0, DirtyUpload<48, true>);

// The render-state getters, each against its own code (no proof on this title before, fn-handler 2026-12-24).
ANY360_D3D_CASE(get_824a7c38, "GetRenderState CullMode", __imp__sub_824A7C38,
                State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kCullMode>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_824a7c68, "GetFillMode", __imp__sub_824A7C68, State<xs::Field<xf::kGetFillMode>, cs::FieldInputs<xf::kGetFillMode>>);
ANY360_D3D_CASE(get_824a7ca0, "GetRenderState AlphaTestEnable", __imp__sub_824A7CA0,
                State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaTestEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_824a7d30, "GetRenderState BlendEnable", __imp__sub_824A7D30,
                State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kBlendEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_824a7dc0, "GetBlendOp", __imp__sub_824A7DC0, State<xs::Field<xf::kGetBlendOp>, cs::FieldInputs<xf::kGetBlendOp>>);
ANY360_D3D_CASE(get_824a7e50, "GetRenderState SrcBlend", __imp__sub_824A7E50,
                State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kSrcBlend>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_824a7ee0, "GetRenderState DestBlend", __imp__sub_824A7EE0,
                State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kDestBlend>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_824a7f50, "GetBlendOpAlpha", __imp__sub_824A7F50, State<xs::Field<xf::kGetBlendOpAlpha>, cs::FieldInputs<xf::kGetBlendOpAlpha>>);
ANY360_D3D_CASE(get_824a8158, "GetRenderState AlphaFunc", __imp__sub_824A8158,
                State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaFunc>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_824a83a0, "GetRenderState ZWriteEnable", __imp__sub_824A83A0,
                State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kZWriteEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_824a83d8, "GetZFunc", __imp__sub_824A83D8, State<xs::Field<xf::kGetZFunc>, cs::FieldInputs<xf::kGetZFunc>>);
ANY360_D3D_CASE(get_824a8450, "GetTwoSidedStencilMode", __imp__sub_824A8450, State<xs::Field<xf::kGetTwoSidedStencilMode>, cs::FieldInputs<xf::kGetTwoSidedStencilMode>>);
ANY360_D3D_CASE(get_824a8480, "GetStencilFunc", __imp__sub_824A8480, State<xs::Field<xf::kGetStencilFunc>, cs::FieldInputs<xf::kGetStencilFunc>>);
ANY360_D3D_CASE(get_824a84b8, "GetStencilFail", __imp__sub_824A84B8, State<xs::Field<xf::kGetStencilFail>, cs::FieldInputs<xf::kGetStencilFail>>);
ANY360_D3D_CASE(get_824a84f0, "GetStencilZFail", __imp__sub_824A84F0, State<xs::Field<xf::kGetStencilZFail>, cs::FieldInputs<xf::kGetStencilZFail>>);
ANY360_D3D_CASE(get_824a8520, "GetStencilPass", __imp__sub_824A8520, State<xs::Field<xf::kGetStencilPass>, cs::FieldInputs<xf::kGetStencilPass>>);
ANY360_D3D_CASE(get_824a8550, "GetCcwStencilFunc", __imp__sub_824A8550, State<xs::Field<xf::kGetCcwStencilFunc>, cs::FieldInputs<xf::kGetCcwStencilFunc>>);
ANY360_D3D_CASE(get_824a8588, "GetCcwStencilFail", __imp__sub_824A8588, State<xs::Field<xf::kGetCcwStencilFail>, cs::FieldInputs<xf::kGetCcwStencilFail>>);
ANY360_D3D_CASE(get_824a85c0, "GetCcwStencilZFail", __imp__sub_824A85C0, State<xs::Field<xf::kGetCcwStencilZFail>, cs::FieldInputs<xf::kGetCcwStencilZFail>>);
ANY360_D3D_CASE(get_824a85f0, "GetCcwStencilPass", __imp__sub_824A85F0, State<xs::Field<xf::kGetCcwStencilPass>, cs::FieldInputs<xf::kGetCcwStencilPass>>);
ANY360_D3D_CASE(get_824a88b0, "GetMultiSampleAntiAlias", __imp__sub_824A88B0, State<xs::Field<xf::kGetMultiSampleAntiAlias>, cs::FieldInputs<xf::kGetMultiSampleAntiAlias>>);
ANY360_D3D_CASE(get_824a8d58, "GetWrap1", __imp__sub_824A8D58, State<xs::Field<xf::kGetWrap1>, cs::FieldInputs<xf::kGetWrap1>>);
ANY360_D3D_CASE(get_824a8d68, "GetWrap2", __imp__sub_824A8D68, State<xs::Field<xf::kGetWrap2>, cs::FieldInputs<xf::kGetWrap2>>);
ANY360_D3D_CASE(get_824a8d78, "GetWrap3", __imp__sub_824A8D78, State<xs::Field<xf::kGetWrap3>, cs::FieldInputs<xf::kGetWrap3>>);
ANY360_D3D_CASE(get_824a8d98, "GetWrap5", __imp__sub_824A8D98, State<xs::Field<xf::kGetWrap5>, cs::FieldInputs<xf::kGetWrap5>>);
ANY360_D3D_CASE(get_824a8db8, "GetWrap7", __imp__sub_824A8DB8, State<xs::Field<xf::kGetWrap7>, cs::FieldInputs<xf::kGetWrap7>>);
ANY360_D3D_CASE(get_824a91f8, "GetPrimitiveResetEnable", __imp__sub_824A91F8, State<xs::Field<xf::kGetPrimitiveResetEnable>, cs::FieldInputs<xf::kGetPrimitiveResetEnable>>);
ANY360_D3D_CASE(get_824a9250, "GetAlphaToMaskEnable", __imp__sub_824A9250, State<xs::Field<xf::kGetAlphaToMaskEnable>, cs::FieldInputs<xf::kGetAlphaToMaskEnable>>);
ANY360_D3D_CASE(get_824a93f8, "GetHiZControlBit3", __imp__sub_824A93F8, State<xs::Field<xf::kGetHiZControlBit3>, cs::FieldInputs<xf::kGetHiZControlBit3>>);
ANY360_D3D_CASE(get_824a9428, "GetHiZControlBit2", __imp__sub_824A9428, State<xs::Field<xf::kGetHiZControlBit2>, cs::FieldInputs<xf::kGetHiZControlBit2>>);
ANY360_D3D_CASE(get_824a9458, "GetHiZControlBit5", __imp__sub_824A9458, State<xs::Field<xf::kGetHiZControlBit5>, cs::FieldInputs<xf::kGetHiZControlBit5>>);
ANY360_D3D_CASE(get_824a9968, "GetMaxAnisotropy", __imp__sub_824A9968, State<xs::Field<xf::kGetMaxAnisotropy>, cs::FieldInputs<xf::kGetMaxAnisotropy>>);
ANY360_D3D_CASE(get_824a9b30, "GetMaxMipLevel", __imp__sub_824A9B30, State<xs::Field<xf::kGetMaxMipLevel>, cs::FieldInputs<xf::kGetMaxMipLevel>>);

// The render-state setters, each against its own code (no case of its own before: a shared verify count proves none).
ANY360_D3D_CASE(set_824a7c18, "SetRenderState CullMode", __imp__sub_824A7C18, State<xs::CullMode, cs::RenderStateFields>);
ANY360_D3D_CASE(set_824a7c78, "SetRenderState AlphaTestEnable", __imp__sub_824A7C78, State<xs::AlphaTestEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(set_824a8138, "SetRenderState AlphaFunc", __imp__sub_824A8138, State<xs::AlphaFunc, cs::RenderStateFields>);
ANY360_D3D_CASE(set_824a8380, "SetRenderState ZWriteEnable", __imp__sub_824A8380, State<xs::ZWriteEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(set_824a7c48, "FillMode", __imp__sub_824A7C48, State<xs::Field<xf::kFillMode>, cs::FieldInputs<xf::kFillMode>>);
ANY360_D3D_CASE(set_824a8890, "MultiSampleAntiAlias", __imp__sub_824A8890, State<xs::Field<xf::kMultiSampleAntiAlias>, cs::FieldInputs<xf::kMultiSampleAntiAlias>>);
ANY360_D3D_CASE(set_824a91d8, "PrimitiveResetEnable", __imp__sub_824A91D8, State<xs::Field<xf::kPrimitiveResetEnable>, cs::FieldInputs<xf::kPrimitiveResetEnable>>);
ANY360_D3D_CASE(set_824a9208, "PrimitiveResetIndex", __imp__sub_824A9208, State<xs::Field<xf::kPrimitiveResetIndex>, cs::FieldInputs<xf::kPrimitiveResetIndex>>);
ANY360_D3D_CASE(set_824a83b0, "ZFunc", __imp__sub_824A83B0, State<xs::Field<xf::kZFunc>, cs::FieldInputs<xf::kZFunc>>);
ANY360_D3D_CASE(set_824a8428, "TwoSidedStencilMode", __imp__sub_824A8428, State<xs::Field<xf::kTwoSidedStencilMode>, cs::FieldInputs<xf::kTwoSidedStencilMode>>);
ANY360_D3D_CASE(set_824a8460, "StencilFunc", __imp__sub_824A8460, State<xs::Field<xf::kStencilFunc>, cs::FieldInputs<xf::kStencilFunc>>);
ANY360_D3D_CASE(set_824a8490, "StencilFail", __imp__sub_824A8490, State<xs::Field<xf::kStencilFail>, cs::FieldInputs<xf::kStencilFail>>);
ANY360_D3D_CASE(set_824a8500, "StencilPass", __imp__sub_824A8500, State<xs::Field<xf::kStencilPass>, cs::FieldInputs<xf::kStencilPass>>);
ANY360_D3D_CASE(set_824a84c8, "StencilZFail", __imp__sub_824A84C8, State<xs::Field<xf::kStencilZFail>, cs::FieldInputs<xf::kStencilZFail>>);
ANY360_D3D_CASE(set_824a8530, "CcwStencilFunc", __imp__sub_824A8530, State<xs::Field<xf::kCcwStencilFunc>, cs::FieldInputs<xf::kCcwStencilFunc>>);
ANY360_D3D_CASE(set_824a8560, "CcwStencilFail", __imp__sub_824A8560, State<xs::Field<xf::kCcwStencilFail>, cs::FieldInputs<xf::kCcwStencilFail>>);
ANY360_D3D_CASE(set_824a85d0, "CcwStencilPass", __imp__sub_824A85D0, State<xs::Field<xf::kCcwStencilPass>, cs::FieldInputs<xf::kCcwStencilPass>>);
ANY360_D3D_CASE(set_824a8598, "CcwStencilZFail", __imp__sub_824A8598, State<xs::Field<xf::kCcwStencilZFail>, cs::FieldInputs<xf::kCcwStencilZFail>>);
ANY360_D3D_CASE(set_824a9230, "AlphaToMaskEnable", __imp__sub_824A9230, State<xs::Field<xf::kAlphaToMaskEnable>, cs::FieldInputs<xf::kAlphaToMaskEnable>>);
ANY360_D3D_CASE(set_824a9260, "AlphaToMaskOffsets", __imp__sub_824A9260, State<xs::Field<xf::kAlphaToMaskOffsets>, cs::FieldInputs<xf::kAlphaToMaskOffsets>>);
ANY360_D3D_CASE(set_824a8ae8, "Wrap0", __imp__sub_824A8AE8, State<xs::Field<xf::kWrap0>, cs::FieldInputs<xf::kWrap0>>);
ANY360_D3D_CASE(set_824a8bf8, "Wrap7", __imp__sub_824A8BF8, State<xs::Field<xf::kWrap7>, cs::FieldInputs<xf::kWrap7>>);
ANY360_D3D_CASE(set_824a8600, "StencilRef", __imp__sub_824A8600, State<xs::Field<xf::kStencilRef>, cs::FieldInputs<xf::kStencilRef>>);
ANY360_D3D_CASE(set_824a8620, "StencilMask", __imp__sub_824A8620, State<xs::Field<xf::kStencilMask>, cs::FieldInputs<xf::kStencilMask>>);
ANY360_D3D_CASE(set_824a8640, "StencilWriteMask", __imp__sub_824A8640, State<xs::Field<xf::kStencilWriteMask>, cs::FieldInputs<xf::kStencilWriteMask>>);
ANY360_D3D_CASE(set_824a8660, "CcwStencilRef", __imp__sub_824A8660, State<xs::Field<xf::kCcwStencilRef>, cs::FieldInputs<xf::kCcwStencilRef>>);
ANY360_D3D_CASE(set_824a8680, "CcwStencilMask", __imp__sub_824A8680, State<xs::Field<xf::kCcwStencilMask>, cs::FieldInputs<xf::kCcwStencilMask>>);
ANY360_D3D_CASE(set_824a86a0, "CcwStencilWriteMask", __imp__sub_824A86A0, State<xs::Field<xf::kCcwStencilWriteMask>, cs::FieldInputs<xf::kCcwStencilWriteMask>>);
ANY360_D3D_CASE(set_824a8b08, "Wrap1", __imp__sub_824A8B08, State<xs::Field<xf::kWrap1>, cs::FieldInputs<xf::kWrap1>>);
ANY360_D3D_CASE(set_824a8b30, "Wrap2", __imp__sub_824A8B30, State<xs::Field<xf::kWrap2>, cs::FieldInputs<xf::kWrap2>>);
ANY360_D3D_CASE(set_824a8b58, "Wrap3", __imp__sub_824A8B58, State<xs::Field<xf::kWrap3>, cs::FieldInputs<xf::kWrap3>>);
ANY360_D3D_CASE(set_824a8b80, "Wrap4", __imp__sub_824A8B80, State<xs::Field<xf::kWrap4>, cs::FieldInputs<xf::kWrap4>>);
ANY360_D3D_CASE(set_824a8ba8, "Wrap5", __imp__sub_824A8BA8, State<xs::Field<xf::kWrap5>, cs::FieldInputs<xf::kWrap5>>);
ANY360_D3D_CASE(set_824a8bd0, "Wrap6", __imp__sub_824A8BD0, State<xs::Field<xf::kWrap6>, cs::FieldInputs<xf::kWrap6>>);
ANY360_D3D_CASE(set_824a93d8, "HiZControlBit3", __imp__sub_824A93D8, State<xs::Field<xf::kHiZControlBit3>, cs::FieldInputs<xf::kHiZControlBit3>>);
ANY360_D3D_CASE(set_824a9408, "HiZControlBit2", __imp__sub_824A9408, State<xs::Field<xf::kHiZControlBit2>, cs::FieldInputs<xf::kHiZControlBit2>>);
ANY360_D3D_CASE(set_824a9438, "HiZControlBit5", __imp__sub_824A9438, State<xs::Field<xf::kHiZControlBit5>, cs::FieldInputs<xf::kHiZControlBit5>>);
