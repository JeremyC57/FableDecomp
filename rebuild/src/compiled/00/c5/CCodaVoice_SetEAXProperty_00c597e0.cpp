// CSalBaseVoice::EAXSet(const _GUID* guid, int property, void* pValue, int size) -- write an EAX 4 source property of this voice
//   through the context's software EAX (CODA.GetEAX()->SetEAX4Source on the voice's EAX source) when the voice is a software voice;
//   else -9 (the GameCODA "unsupported" result)
// Leaf: ?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C597E0, 55 bytes, thiscall, `ret 10h`; slot 15 (+0x3c) of the voice vtables
//   0x012B5C10, 0x012B5C60, 0x012B5CD0, 0x012B5D70 and 0x012B8AE0 (FINDINGS chunk 440). Slot 4 (+0x10) is IsSoftware (the base
//   0x00C3F430 returns false, the software voice 0x00C3F500 true); the voice's EAX source is m_pEAXSource (+0x50, copied there
//   by Create 0x00C596E0); the CCodaEAX pointer is the CODA context's m_EAX (0x0143BB58 + 0x18); the callee is
//   CCodaEAX::SetEAX4Source 0x00C51F00.
// Name (park50 P50EAX, 2026-12-03): GameCODA 2.10 SDK CODAApi.lib SalBaseVoice.obj defines ?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z
//   at this slot (engine/CSalVoice.h / CSalBaseVoice.h, the SDK virtual order). The 2.10 release body is `return -9;` alone: the
//   native GameCODA build forwards to the context's EAX, which engine/CCodaEAX.h allows with its inferred friend (opt-in
//   FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30). No PDB set names it (DESCRIPTIVE one-source:gamecoda-sdk). Was the descriptive
//   CCodaVoice::SetEAXProperty on a row-local model.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30
#include "engine/CSalBaseVoice.h"
#include "engine/CCodaContext.h"
#include "engine/CCodaEAX.h"

int CSalBaseVoice::EAXSet(const _GUID* guid, int property, void* pValue, int size)
{
    if (IsSoftware())
        return CODA.GetEAX()->SetEAX4Source(property, pValue, size, m_pEAXSource);
    return -9;
}
