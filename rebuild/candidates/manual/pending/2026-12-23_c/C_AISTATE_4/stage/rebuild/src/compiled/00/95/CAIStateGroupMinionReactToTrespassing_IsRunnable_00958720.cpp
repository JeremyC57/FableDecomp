// CAIStateGroup_MinionReactToTrespassing::IsRunnable() -- IsStillRunnable, without the frame check
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToTrespassing@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00958720, 8 bytes, thiscall; slot 11 of the class table 0x0128C51C. Name and access: Ego_r.pdb and FableWin.pdb.
// Callee: CAIStateGroup_MinionReactToTrespassing::IsStillRunnable(bool) (Ego_r.pdb and FableWin.pdb, private).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionReactToTrespassing.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_MINION_TRESPASS_UPDATE_PASS24
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOTRESPASSING_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOTRESPASSING_ALLOC_DECLS
#include "engine/CAIStateGroup_MinionReactToTrespassing.h"

bool CAIStateGroup_MinionReactToTrespassing::IsRunnable()
{
    return IsStillRunnable(true);
}
