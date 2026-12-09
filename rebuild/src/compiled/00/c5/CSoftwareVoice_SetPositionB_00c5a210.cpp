// CSalSwBaseVoice::Stop -- body as the SDK release build
// Leaf: ?Stop@CSalSwBaseVoice@@UAE_N_J@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A210, 55 bytes, thiscall. Vftable slot 11 of the four software voice vftables.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalSwBaseVoice.obj defines this symbol with byte-identical code); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?SetPositionB@CSoftwareVoice@@UAE_NKK@Z (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalSwBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

bool CSalSwBaseVoice::Stop(CREFTIME rtStop)
{
    if (0 == rtStop) {
        m_ffParams = (m_ffParams & ~0x80) | 0x100;
        return true;
    }
    else {
        m_ffParams |= 0x80;
        m_rtStop = rtStop;
        return false;
    }
}
