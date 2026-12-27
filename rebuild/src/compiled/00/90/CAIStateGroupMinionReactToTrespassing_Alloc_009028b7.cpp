// CAIStateGroup_MinionReactToTrespassing::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToTrespassing (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x00900AB7 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionReactToTrespassing@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009028B7, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToTrespassing@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MinionReactToTrespassing) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionReactToTrespassing@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900AB7.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_MINION_TRESPASS_UPDATE_PASS24
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOTRESPASSING_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOTRESPASSING_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOTRESPASSING_OVERRIDES
#include "engine/CAIStateGroup_MinionReactToTrespassing.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToTrespassing::Alloc()
{
    return new CAIStateGroup_MinionReactToTrespassing;
}