// CTCPhysicalShieldSpell::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCPhysicalShieldSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079EC80, thiscall, tail jump to FinalCleanup 0x0079EAA0 (no ret).
// Identity (P4A_R11B4; rulings R11b, R11d item e): CTCPhysicalShieldSpell vftable 0x0126C53C slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCPhysicalShieldSpell; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCPhysicalShieldSpell_FinalCleanup -> ForwardTarget_0079eaa0 (the file keeps its name, ruling NAME-R1).
// Opt-ins as in the landed sibling row CTCPhysicalShieldSpell_OnKill_0079ec70.cpp (OnKill, slot 14, the same tail call).
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicalShieldSpell.h"
void CTCPhysicalShieldSpell::OnRemove()
{
    FinalCleanup();
}
