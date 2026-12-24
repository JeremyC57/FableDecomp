// CCodaContext::SetHFReference(unsigned int uiFrequency) -- set the reference frequency of the high frequency levels and note the change
// Leaf: ?SetHFReference@CCodaContext@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D2F0, 31 bytes, thiscall `ret 4`. One reference: the jump at 0x00C335F5 in the wrapper 0x00C335F0 (no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaContext.obj: the same 31 bytes, but the two members stand 8 bytes higher there (one source,
//   descriptive_names line). Members m_uiHFReference +0x88 and
//   m_ffUpdate +0xA4 of engine/CCodaContext.h; CCoda3DSource::Create 0x00C41060 reads the first one by GetHFReference.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_PLAYCALLBACK
#include "engine/CCodaContext.h"

void CCodaContext::SetHFReference(unsigned int uiFrequency)
{
    if (m_uiHFReference != uiFrequency) {
        m_uiHFReference = uiFrequency;
        m_ffUpdate |= 0x400000;
    }
}
