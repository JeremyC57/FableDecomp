// CAIStateGroup_MinionReactToCrime::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToCrime (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x00900B41 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionReactToCrime@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009028CD, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToCrime@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MinionReactToCrime) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionReactToCrime@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900B41.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingBuilding> is speed-mode code in Fable.exe (0x0050F3A0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingBuilding
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionReactToCrime.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToCrime::Alloc()
{
    return new CAIStateGroup_MinionReactToCrime;
}