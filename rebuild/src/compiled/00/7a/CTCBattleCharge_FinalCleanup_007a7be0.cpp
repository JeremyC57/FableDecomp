// CTCBattleCharge::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCBattleCharge@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A7BE0, thiscall, tail jump to FinalCleanup 0x007A75F0 (no ret).
// Identity (P4A_R11B4H; rulings R11b, R11d item e, F1-H2): CTCBattleCharge vftable 0x0126CBFC slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCBattleCharge; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCBattleCharge_FinalCleanup -> ForwardTarget_007a75f0 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCBattleCharge.h, the guarded override FABLE_RETAIL_CTCBATTLECHARGE_ONREMOVE (declaration only; the sibling OnKill row CTCBattleCharge_OnKill_007a7bd0.cpp makes the same tail call).
#define FABLE_RETAIL_CTCBATTLECHARGE_ONREMOVE
#define FABLE_RETAIL_CTCBATTLECHARGE_VSLOTS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CTCBattleCharge.h"
void CTCBattleCharge::OnRemove()
{
    FinalCleanup();
}
