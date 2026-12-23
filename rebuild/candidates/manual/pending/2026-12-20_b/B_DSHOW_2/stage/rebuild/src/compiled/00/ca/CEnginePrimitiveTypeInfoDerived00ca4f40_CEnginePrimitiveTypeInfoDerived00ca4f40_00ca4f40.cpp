// CRendererInputPin::CRendererInputPin(CBaseRenderer* pRenderer, HRESULT* phr, LPCWSTR pPinName) -- strmbase renbase.cpp: the base pin on the renderer and its interface lock, then the renderer kept
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ??0CRendererInputPin@@QAE@PAVCBaseRenderer@@PAJPBG@Z -- 75 bytes verified against Fable.exe 0x00CA4F40
// Leaf: ??0CRendererInputPin@@QAE@PAVCBaseRenderer@@PAJPBG@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA4F40, 75 bytes, thiscall, `ret 0Ch`; caller CBaseRenderer::GetPin 0x00CA6A30.
// Callee: CBaseInputPin::CBaseInputPin 0x00CAC260 with (no name, pRenderer, &pRenderer->m_InterfaceLock +0x7C, phr, pPinName).
// Tables stored: 0x012BF408 (+0x00), 0x012BF3C0 (+0x0C), 0x012BF3AC (+0x10), 0x012BF388 (+0x98). CBaseInputPin and CBasePin are AM_NOVTABLE.
// Layout: engine/CRendererInputPin.h.
#include "engine/CRendererInputPin.h"

CRendererInputPin::CRendererInputPin(CBaseRenderer* pRenderer, long* phr, const unsigned short* pPinName)
    : CBaseInputPin(0, pRenderer, &pRenderer->m_InterfaceLock, phr, pPinName)
{
    m_pRenderer = pRenderer;
}
