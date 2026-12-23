// CBaseVideoRenderer::~CBaseVideoRenderer() -- DirectShow base-class video renderer destructor: the empty SDK body (its ASSERT compiles away) stores this class's five vtables, then the CBaseRenderer destructor runs
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ??1CBaseVideoRenderer@@UAE@XZ -- 45 bytes verified against Fable.exe 0x00CA7310
// Leaf: ??1CBaseVideoRenderer@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA7310, 45 bytes, thiscall, tail jump to ~CBaseRenderer.
// Identity (proven): the DirectShow strmbase renbase.cpp (DX9 SDK) CBaseVideoRenderer destructor. (1) The five vtables it stores
//   are CBaseVideoRenderer's: 0x012BF5D8 (+0x00) has slot 0 = the landed CBaseVideoRenderer::NonDelegatingQueryInterface 0x00CA6080
//   and slot 3 = this class's ??_G 0x00CA73D0 (the caller that inlines nothing but this dtor + delete); 0x012BF560 (+0xE0, the
//   IQualProp subobject) holds the landed CBaseVideoRenderer::get_FramesDroppedInRenderer 0x00CA5D50 .. getDevSyncOffset 0x00CA6020;
//   0x012BF54C (+0xE4) is IQualityControl. (2) The base it chains to, 0x00CA6370, is the SDK ~CBaseRenderer body (StopStreaming
//   0x00CA4E30, ClearPendingSample 0x00CA4BF0, delete m_pPosition / m_pInputPin, the three CAMEvent and three CCritSec members).
//   The ctor 0x00CA7360 stores the same five vtables after CBaseRenderer's ctor 0x00CA61D0. The catalog label "CTCStealth::OnCreate"
//   is wrong; the derived Fable renderer's dtor (0x00A3B9C4, CTextureRenderer) tail-jumps here too.
// Callee: CBaseRenderer::~CBaseRenderer() 0x00CA6370 (virtual through CUnknown's virtual destructor).
// Layout: engine/CBaseVideoRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the overrides that fill the five class tables).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CBaseVideoRenderer.h"

CBaseVideoRenderer::~CBaseVideoRenderer()
{
}
