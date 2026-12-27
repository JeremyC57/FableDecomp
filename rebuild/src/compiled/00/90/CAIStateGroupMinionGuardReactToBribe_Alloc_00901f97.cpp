// CAIStateGroup_MinionGuardReactToBribe::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardReactToBribe (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x008FED51 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionGuardReactToBribe@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901F97, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardReactToBribe@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MinionGuardReactToBribe) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionGuardReactToBribe@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FED51.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOBRIBE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOBRIBE_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingPlayerCreature> is speed-mode code in Fable.exe (0x0044AA60), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingPlayerCreature
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionGuardReactToBribe.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardReactToBribe::Alloc()
{
    return new CAIStateGroup_MinionGuardReactToBribe;
}