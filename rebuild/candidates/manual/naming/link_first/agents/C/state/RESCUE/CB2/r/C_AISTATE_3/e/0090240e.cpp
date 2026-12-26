// CAIStateGroup_VillageTaskHorn::Alloc() -- the AI state-group factory: new CAIStateGroup_VillageTaskHorn (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x008FFB1A when the block is not null
// Leaf: ?Alloc@CAIStateGroup_VillageTaskHorn@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090240E, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_VillageTaskHorn@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_VillageTaskHorn) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_VillageTaskHorn@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFB1A.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKHORN_IMPLICIT_CTOR   // R1
#include "engine/CIntelligentPointer.h"      // the class header names CIntelligentPointer without including it
#include "engine/CAIStateGroup_VillageTaskHorn.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_VillageTaskHorn::Alloc()
{
    return new CAIStateGroup_VillageTaskHorn;
}