// CSalSw3DVoice::Is3D -- retail: mov al,1; ret
// Leaf: ?Is3D@CSalSw3DVoice@@UBE_NXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C551A0, 3 bytes, thiscall. Vftable slot 5 of 0x012B8AE0.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalSw3DVoice.obj defines this symbol with byte-identical code); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?Get@T@@QAE_NXZ (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalSw3DVoice.h (shared header, add-only opt-in FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#include "engine/CSalSw3DVoice.h"

bool CSalSw3DVoice::Is3D() const
{
    return true;
}
