// CAIStateGroup_ScreamerPursueTarget::Alloc() -- the AI state-group factory: new CAIStateGroup_ScreamerPursueTarget (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x00901A89 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_ScreamerPursueTarget@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902CED, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ScreamerPursueTarget@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_ScreamerPursueTarget) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_ScreamerPursueTarget@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901A89.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SCREAMERPURSUETARGET_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SCREAMERPURSUETARGET_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_ScreamerPursueTarget.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ScreamerPursueTarget::Alloc()
{
    return new CAIStateGroup_ScreamerPursueTarget;
}