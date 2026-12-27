// CAIStateGroup_VillageTaskSecuritySweep::Alloc() -- the AI state-group factory: new CAIStateGroup_VillageTaskSecuritySweep (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x008FFA86 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_VillageTaskSecuritySweep@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009023E2, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_VillageTaskSecuritySweep@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_VillageTaskSecuritySweep) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_VillageTaskSecuritySweep@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFA86.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_VILLAGETASK_SECURITYSWEEP_UPDATE_PASS24
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_IMPLICIT_CTOR   // R1
#include "engine/CIntelligentPointer.h"      // the class header names CIntelligentPointer without including it
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_OVERRIDES
#include "engine/CAIStateGroup_VillageTaskSecuritySweep.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_VillageTaskSecuritySweep::Alloc()
{
    return new CAIStateGroup_VillageTaskSecuritySweep;
}