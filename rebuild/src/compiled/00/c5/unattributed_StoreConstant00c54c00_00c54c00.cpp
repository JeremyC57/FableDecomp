// CSalSw3DVoice::StartRunOut -- retail: mov dword ptr [ecx+0D4h],1; ret 8 (m_nRunOutFrames)
// Leaf: ?StartRunOut@CSalSw3DVoice@@UAEX_J@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54C00, 13 bytes, thiscall. Vftable slot 27 of 0x012B8AE0.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalSw3DVoice.obj defines this symbol; same code, member offset +8 (native CSalBaseVoice adds m_pEAXSource at +0x50)); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?StoreConstant_00c54c00@CClass_00c54c00@@QAEXJJ@Z (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalSw3DVoice.h (shared header, add-only opt-in FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#include "engine/CSalSw3DVoice.h"

void CSalSw3DVoice::StartRunOut(CREFTIME )
{
    m_nRunOutFrames = 1;
}
