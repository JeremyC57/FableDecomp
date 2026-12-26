// CAIStateGroup_MinionWatchFires::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionWatchFires (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FF04D when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionWatchFires@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009020CA, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionWatchFires@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionWatchFires) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionWatchFires@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF04D.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWATCHFIRES_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWATCHFIRES_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWATCHFIRES_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingBuilding> is speed-mode code in Fable.exe (0x0050F3A0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingBuilding
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionWatchFires.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionWatchFires::Alloc()
{
    return new CAIStateGroup_MinionWatchFires;
}