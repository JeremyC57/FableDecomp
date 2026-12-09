// CSalVoice::IsSoftware -- retail: xor al,al; ret
// Leaf: ?IsSoftware@CSalVoice@@UBE_NXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F430, 3 bytes, thiscall. Vftable slot 4 of 0x012B5C10.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalPlatform.obj (inline COMDAT) defines this symbol with byte-identical code); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?Get@T@@QAE_NXZ (gapscan stand-in, shared by five addresses) (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalVoice.h"

bool CSalVoice::IsSoftware() const
{
    return false;
}
