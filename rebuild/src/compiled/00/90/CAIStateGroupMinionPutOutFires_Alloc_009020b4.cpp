// CAIStateGroup_MinionPutOutFires::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionPutOutFires (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FF003 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionPutOutFires@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009020B4, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionPutOutFires@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionPutOutFires) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionPutOutFires@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF003.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_MINIONPUTOUTFIRES_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingBuilding> is speed-mode code in Fable.exe (0x0050F3A0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingBuilding
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_ISRUNNABLE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_OVERRIDES
#include "engine/CAIStateGroup_MinionPutOutFires.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionPutOutFires::Alloc()
{
    return new CAIStateGroup_MinionPutOutFires;
}