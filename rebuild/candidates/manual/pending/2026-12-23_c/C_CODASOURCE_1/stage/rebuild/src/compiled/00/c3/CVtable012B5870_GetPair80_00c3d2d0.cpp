// CCodaContext::GetPlayCallback(ppfnCallback, pCallbackData) -- hand out the context's play callback and its data word
// Leaf: ?GetPlayCallback@CCodaContext@@QAEXPAP6GXPAXII@ZPAI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D2D0, 27 bytes, thiscall `ret 8`. Only caller: CCodaSource::Create 0x00C42DD0, on CODA 0x0143BB58.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaContext.obj: the same 27 bytes, but the two members stand 8 bytes higher there; CCodaSource::Create calls it at
//   the same place (one source, descriptive_names line). Members m_pfnPlayCallback +0x80 and m_PlayCallbackData +0x84 of engine/CCodaContext.h.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_PLAYCALLBACK
#include "engine/CCodaContext.h"

void CCodaContext::GetPlayCallback(void (FABLE_STDCALL **ppfnCallback)(void*, unsigned int, unsigned int), unsigned int* pCallbackData)
{
    *ppfnCallback = m_pfnPlayCallback;
    *pCallbackData = m_PlayCallbackData;
}
