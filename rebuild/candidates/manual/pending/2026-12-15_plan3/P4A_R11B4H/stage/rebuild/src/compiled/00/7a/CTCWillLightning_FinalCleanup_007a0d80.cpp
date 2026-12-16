// CTCWillLightning::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCWillLightning@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A0D80, thiscall, tail jump to FinalCleanup 0x007A0950 (no ret).
// Identity (P4A_R11B4H; rulings R11b, R11d item e, F1-H2): CTCWillLightning vftable 0x0126C724 slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCWillLightning; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCWillLightning_FinalCleanup -> ForwardTarget_007a0950 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCWillLightning.h, the guarded override FABLE_RETAIL_CTCWILLLIGHTNING_ONREMOVE (declaration only; the sibling OnKill row CTCWillLightning_OnKill_007a0d70.cpp makes the same tail call).
#define FABLE_RETAIL_CTCWILLLIGHTNING_ONREMOVE
#define FABLE_RETAIL_CTCWILLLIGHTNING_VSLOTS3
#define FABLE_RETAIL_CTCWILLLIGHTNING_VSLOTS
#define FABLE_RETAIL_CTCWILLLIGHTNING_AICASTING
#include "engine/CTCWillLightning.h"
void CTCWillLightning::OnRemove()
{
    FinalCleanup();
}
