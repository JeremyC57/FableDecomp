// CAIStateGroup_MinionFindPersonalSpace::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionFindPersonalSpace (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FEC21 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionFindPersonalSpace@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901F31, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionFindPersonalSpace@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionFindPersonalSpace) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionFindPersonalSpace@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FEC21.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_OVERRIDES
#include "engine/CAIStateGroup_MinionFindPersonalSpace.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionFindPersonalSpace::Alloc()
{
    return new CAIStateGroup_MinionFindPersonalSpace;
}