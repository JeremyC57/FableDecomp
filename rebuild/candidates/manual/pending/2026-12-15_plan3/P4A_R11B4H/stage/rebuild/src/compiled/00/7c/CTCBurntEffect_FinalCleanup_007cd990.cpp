// CTCBurntEffect::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCBurntEffect@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CD990, thiscall, tail jump to FinalCleanup 0x007CD930 (no ret).
// Identity (P4A_R11B4H; rulings R11b, R11d item e, F1-H2): CTCBurntEffect vftable 0x0126EFBC slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCBurntEffect; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCBurntEffect_FinalCleanup -> ForwardTarget_007cd930 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCBurntEffect.h, the guarded override FABLE_RETAIL_CTCBURNTEFFECT_ONREMOVE (declaration only; the sibling OnKill row CTCBurntEffect_OnKill_007cd980.cpp makes the same tail call).
#define FABLE_RETAIL_CTCBURNTEFFECT_ONREMOVE
#define FABLE_RETAIL_CTC_BURNT_EFFECT_FLASH_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBurntEffect.h"
void CTCBurntEffect::OnRemove()
{
    FinalCleanup();
}
