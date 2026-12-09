// CSalBaseVoice::ReleaseEnvelopes -- body as the SDK release build
// Leaf: ?ReleaseEnvelopes@CSalBaseVoice@@UAEX_J@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C597B0, 38 bytes, thiscall. Vftable slot 12 of all five voice vftables and the OpenAL voice vftables.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalBaseVoice.obj defines this symbol with byte-identical code); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?SetPositionC@CCodaVoice@@UAEX_J@Z (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"

void CSalBaseVoice::ReleaseEnvelopes(CREFTIME rtRelease)
{
    if (!IsReleasingEnvelopes()) {
        m_ffParams |= 0x200;
        m_rtRelease = rtRelease;
    }
}
