// CAIStateGroup_GoToBed::Alloc() -- the AI state-group factory: new CAIStateGroup_GoToBed (operator new 0x00BFEA1A, 0x60 bytes), then a tail jump to the out-of-line default constructor 0x008FEB6B when the block is not null
// Leaf: ?Alloc@CAIStateGroup_GoToBed@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901EF7, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_GoToBed@@SIPAVCAIStateGroupBase@@XZ; push 0x60 = sizeof(CAIStateGroup_GoToBed) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_GoToBed@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FEB6B.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED_ALLOC_DECLS
#include "engine/CAIStateGroup_GoToBed.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_GoToBed::Alloc()
{
    return new CAIStateGroup_GoToBed;
}