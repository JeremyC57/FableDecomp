// CSalBaseVoice::Resume -- body as the SDK release build
// Leaf: ?Resume@CSalBaseVoice@@UAEI_J@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59770, 54 bytes, thiscall. Vftable slot 10 of all five voice vftables and the OpenAL voice vftables.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalBaseVoice.obj defines this symbol with byte-identical code); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?CheckPosition@CCodaVoice@@UAEJ_J@Z (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"

unsigned int CSalBaseVoice::Resume(CREFTIME rtResume)
{
    m_ffStatus |= 1;
    if (rtResume >= m_rtBufferPlay) {
        m_ffParams &= ~0x100;
        return 2;
    }
    return 0x10;
}
