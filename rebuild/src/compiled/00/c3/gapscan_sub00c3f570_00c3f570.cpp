// CSalSwBaseVoice::GetPlatformBufferEnd -- retail: mov eax,[ecx+64h]; ret (m_BufferDesc +0x58, cbSize +0xC)
// Leaf: ?GetPlatformBufferEnd@CSalSwBaseVoice@@MAEIXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F570, 4 bytes, thiscall. Vftable slot 21 of the four software voice vftables.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalSwBaseVoice.obj defines this symbol; same code, member offset +8 (native CSalBaseVoice adds m_pEAXSource at +0x50)); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?Get@T@@QAEHXZ (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalSwBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

unsigned int CSalSwBaseVoice::GetPlatformBufferEnd()
{
    return m_BufferDesc.cbSize;
}
