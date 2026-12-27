// CAIStateGroup_MinionGuardReactToCriminal::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardReactToCriminal (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the out-of-line default constructor 0x008FED07 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionGuardReactToCriminal@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901F81, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardReactToCriminal@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_MinionGuardReactToCriminal) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionGuardReactToCriminal@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FED07.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingPlayerCreature> is speed-mode code in Fable.exe (0x0044AA60), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingPlayerCreature
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionGuardReactToCriminal.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardReactToCriminal::Alloc()
{
    return new CAIStateGroup_MinionGuardReactToCriminal;
}