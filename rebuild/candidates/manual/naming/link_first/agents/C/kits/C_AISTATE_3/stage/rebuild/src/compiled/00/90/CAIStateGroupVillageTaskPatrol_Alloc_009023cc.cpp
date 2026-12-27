// CAIStateGroup_VillageTaskPatrol::Alloc() -- the AI state-group factory: new CAIStateGroup_VillageTaskPatrol (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x008FFA3C when the block is not null
// Leaf: ?Alloc@CAIStateGroup_VillageTaskPatrol@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009023CC, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_VillageTaskPatrol@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_VillageTaskPatrol) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_VillageTaskPatrol@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFA3C.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPATROL_IMPLICIT_CTOR   // R1
#include "engine/CIntelligentPointer.h"           // the class header names CIntelligentPointer without including it
#include "engine/CAIStateGroup_VillageTaskPatrol.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_VillageTaskPatrol::Alloc()
{
    return new CAIStateGroup_VillageTaskPatrol;
}