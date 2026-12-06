// CAIStateGroup_OpinionReactionRoot::Alloc() -- the AI state-group factory: new CAIStateGroup_OpinionReactionRoot (operator new 0x00BFEA1A, 0x98 bytes), then a tail jump to the out-of-line default constructor 0x0090110E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_OpinionReactionRoot@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901139, 25 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_OpinionReactionRoot@@SIPAVCAIStateGroupBase@@XZ; push 0x98 = sizeof(CAIStateGroup_OpinionReactionRoot) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_OpinionReactionRoot@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090110E.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_ALLOC_DECLS
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_OpinionReactionRoot::Alloc()
{
    return new CAIStateGroup_OpinionReactionRoot;
}