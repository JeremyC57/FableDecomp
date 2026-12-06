// CAIStateGroup_GoToPub::Alloc() -- the AI state-group factory: new CAIStateGroup_GoToPub (operator new 0x00BFEA1A, 0xa8 bytes), then a tail jump to the out-of-line default constructor 0x00900173 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_GoToPub@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902582, 25 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_GoToPub@@SIPAVCAIStateGroupBase@@XZ; push 0xa8 = sizeof(CAIStateGroup_GoToPub) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_GoToPub@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900173.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_ALLOC_DECLS
#include "engine/CAIStateGroup_GoToPub.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_GoToPub::Alloc()
{
    return new CAIStateGroup_GoToPub;
}