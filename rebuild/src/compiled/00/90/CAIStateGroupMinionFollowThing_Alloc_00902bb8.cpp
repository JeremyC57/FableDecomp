// CAIStateGroup_MinionFollowThing::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionFollowThing (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x0090148C when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionFollowThing@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902BB8, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionFollowThing@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_MinionFollowThing) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionFollowThing@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090148C.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFOLLOWTHING
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFOLLOWTHING_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFOLLOWTHING_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_MinionFollowThing.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionFollowThing::Alloc()
{
    return new CAIStateGroup_MinionFollowThing;
}