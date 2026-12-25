// CBaseVideoRenderer::CBaseVideoRenderer(REFCLSID, LPCTSTR, LPUNKNOWN, HRESULT*) -- DirectShow strmbase video renderer constructor: CBaseRenderer from the four arguments, this class's five vtables, the three counters cleared, then ResetStreamingTimes()
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ??0CBaseVideoRenderer@@QAE@ABU_GUID@@PAGPAUIUnknown@@PAJ@Z -- 103 bytes verified against Fable.exe 0x00CA7360
// Leaf: ??0CBaseVideoRenderer@@QAE@ABU_GUID@@PBGPAUIUnknown@@PAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA7360, 103 bytes, thiscall, `ret 10h`; no EH frame (default flags).
// Identity (proven): the DX9 SDK strmbase renbase.cpp constructor. (1) It stores the same five vtables as the chunk 704 ~CBaseVideoRenderer
//   0x00CA7310 (0x012BF5D8 +0x00, 0x012BF598 +0x0C, 0x012BF584 +0x10, 0x012BF560 +0xE0, 0x012BF54C +0xE4). (2) Its base call 0x00CA61D0
//   stores CBaseRenderer's vtables 0x012BF498 / 458 / 444 (the landed CBaseFilter::QueryInterface 0x00CA62D0 names 0x012BF458 CBaseRenderer's
//   IBaseFilter vtable) and is the SDK CBaseRenderer ctor body. (3) The body is renbase.cpp's: init list m_bSupplierHandlingQuality(FALSE)
//   +0xEC, m_cFramesDropped(0) +0x120, m_cFramesDrawn(0) +0x124 (emitted in declaration order), then ResetStreamingTimes() -- virtual
//   (slot 47 of 0x012BF5D8), called directly as in any constructor. (4) Its only caller is CTextureRenderer::CTextureRenderer 0x00A3B510
//   (CLSID 0x0129D150, name L"Texture Renderer": UNICODE strmbase, LPCTSTR = const WCHAR*). The catalog label "CSpellContainerList::
//   CSpellContainerList" and the CVolumeDerived_00ca7360 model were wrong.
// Callees: CBaseRenderer::CBaseRenderer 0x00CA61D0, CBaseVideoRenderer::ResetStreamingTimes 0x00CA52A0.
// Layout: engine/CBaseVideoRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the overrides that fill the five class tables).
// History: landed as CVolumeDerived_00ca7360 (classes named by address); re-authored on the strmbase hierarchy in naming wave 32 (dshow).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CBaseVideoRenderer.h"

CBaseVideoRenderer::CBaseVideoRenderer(const GUID& RenderClass, const unsigned short* pName, IUnknown* pUnk, long* phr)
    : CBaseRenderer(RenderClass, pName, pUnk, phr),
      m_cFramesDropped(0),
      m_cFramesDrawn(0),
      m_bSupplierHandlingQuality(0)
{
    ResetStreamingTimes();
}
