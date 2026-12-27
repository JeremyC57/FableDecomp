// CAIStateGroup_MinionGuardReactToCriminal::IsStillValid() const -- whether PHero still points at a thing
// Leaf: ?IsStillValid@CAIStateGroup_MinionGuardReactToCriminal@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00932980, 14 bytes, thiscall; slot 5 of the class table 0x0128B230. Name and access: Ego_r.pdb and FableWin.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionGuardReactToCriminal.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_IMPLICIT_CTOR   // PHero in its PDB type
#include "engine/CAIStateGroup_MinionGuardReactToCriminal.h"

bool CAIStateGroup_MinionGuardReactToCriminal::IsStillValid() const
{
    return ((int)PHero.GetPItem()) ? true : false;
}
