// CAIStateGroup_BriarRose::Alloc() -- the AI state-group factory: new CAIStateGroup_BriarRose (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x009008C1 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BriarRose@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009027E3, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BriarRose@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_BriarRose) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BriarRose@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009008C1.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSE_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_BriarRose.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BriarRose::Alloc()
{
    return new CAIStateGroup_BriarRose;
}