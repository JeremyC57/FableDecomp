// CAIStateGroup_WorkSawingWood::Alloc() -- the AI state-group factory: new CAIStateGroup_WorkSawingWood (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x008FFD84 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_WorkSawingWood@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009024C4, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_WorkSawingWood@@SIPAVCAIStateGroupBase@@XZ; push 0x48 = sizeof(CAIStateGroup_WorkSawingWood) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_WorkSawingWood@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFD84.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_CLASS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_OVERRIDES
#include "engine/CAIStateGroup_WorkSawingWood.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_WorkSawingWood::Alloc()
{
    return new CAIStateGroup_WorkSawingWood;
}