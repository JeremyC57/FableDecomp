// CTCHealLife::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCHealLife@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C4420, thiscall, tail jump to FinalCleanup 0x007C4320 (no ret).
// Identity (P4A_R11B4H; rulings R11b, R11d item e, F1-H2): CTCHealLife vftable 0x0126E36C slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCHealLife; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCHealLife_FinalCleanup -> ForwardTarget_007c4320 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCHealLife.h, the guarded override FABLE_RETAIL_CTCHEALLIFE_ONREMOVE (declaration only; the sibling OnKill row CTCHealLife_OnKill_007c4410.cpp makes the same tail call).
#define FABLE_RETAIL_CTCHEALLIFE_ONREMOVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHealLife.h"
void CTCHealLife::OnRemove()
{
    FinalCleanup();
}
