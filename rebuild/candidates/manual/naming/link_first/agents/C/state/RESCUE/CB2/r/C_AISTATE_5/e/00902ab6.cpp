// CAIStateGroup_DeedReactionRoot::Alloc() -- the AI state-group factory: new CAIStateGroup_DeedReactionRoot (operator new 0x00BFEA1A, 0x38 bytes), then a tail jump to the out-of-line default constructor 0x00901178 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_DeedReactionRoot@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902AB6, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_DeedReactionRoot@@SIPAVCAIStateGroupBase@@XZ; push 0x38 = sizeof(CAIStateGroup_DeedReactionRoot) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_DeedReactionRoot@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901178.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT
#define FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_DeedReactionRoot.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_DeedReactionRoot::Alloc()
{
    return new CAIStateGroup_DeedReactionRoot;
}