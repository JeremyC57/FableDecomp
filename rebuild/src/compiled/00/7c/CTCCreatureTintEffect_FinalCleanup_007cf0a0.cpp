// CTCCreatureTintEffect::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCCreatureTintEffect@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CF0A0, thiscall, tail jump to FinalCleanup 0x007CF040 (no ret).
// Identity (P4A_R11B4H; rulings R11b, R11d item e, F1-H2): CTCCreatureTintEffect vftable 0x0126F13C slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCCreatureTintEffect; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCCreatureTintEffect_FinalCleanup -> ForwardTarget_007cf040 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCCreatureTintEffect.h, the guarded override FABLE_RETAIL_CTCCREATURETINTEFFECT_ONREMOVE (declaration only; the sibling OnKill row CTCCreatureTintEffect_OnKill_007cf090.cpp makes the same tail call).
#define FABLE_RETAIL_CTCCREATURETINTEFFECT_ONREMOVE
#define FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureTintEffect.h"
void CTCCreatureTintEffect::OnRemove()
{
    FinalCleanup();
}
