// CAIStateGroup_WorkInWarehouse::Alloc() -- the AI state-group factory: new CAIStateGroup_WorkInWarehouse (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x008FFD3A when the block is not null
// Leaf: ?Alloc@CAIStateGroup_WorkInWarehouse@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009024AE, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_WorkInWarehouse@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_WorkInWarehouse) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_WorkInWarehouse@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFD3A.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKINWAREHOUSE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKINWAREHOUSE_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_WorkInWarehouse.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_WorkInWarehouse::Alloc()
{
    return new CAIStateGroup_WorkInWarehouse;
}