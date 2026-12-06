// CAIStateGroup_BalverineCornered::Alloc() -- the AI state-group factory: new CAIStateGroup_BalverineCornered (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the out-of-line default constructor 0x009004E0 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BalverineCornered@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090265A, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BalverineCornered@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_BalverineCornered) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BalverineCornered@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009004E0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED_ALLOC_DECLS
#include "engine/CAIStateGroup_BalverineCornered.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BalverineCornered::Alloc()
{
    return new CAIStateGroup_BalverineCornered;
}