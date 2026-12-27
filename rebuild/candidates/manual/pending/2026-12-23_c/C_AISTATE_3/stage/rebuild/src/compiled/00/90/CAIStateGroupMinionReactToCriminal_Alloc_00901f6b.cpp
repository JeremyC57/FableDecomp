// CAIStateGroup_MinionReactToCriminal::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToCriminal (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x008FEC9C when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionReactToCriminal@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901F6B, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToCriminal@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_MinionReactToCriminal) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionReactToCriminal@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FEC9C.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_MINION_CRIMINAL_NATIVE_CTOR_PASS31
#define FABLE_RETAIL_MINION_CRIMINAL_UPDATE_PASS24
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL_IMPLICIT_CTOR   // R1
// The deleting destructors of CIntelligentPointer<CThingBuilding> and CIntelligentPointer<CThingPlayerCreature> are speed-mode code in Fable.exe (0x0050F3A0, 0x0044AA60), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingBuilding
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingPlayerCreature
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL_INITSTATEGROUP_DECL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL_OVERRIDES
#include "engine/CAIStateGroup_MinionReactToCriminal.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToCriminal::Alloc()
{
    return new CAIStateGroup_MinionReactToCriminal;
}