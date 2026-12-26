// CAIStateGroup_SitForMeal::Alloc() -- the AI state-group factory: new CAIStateGroup_SitForMeal (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x008FFF74 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SitForMeal@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009024F0, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SitForMeal@@SIPAVCAIStateGroupBase@@XZ; push 0x48 = sizeof(CAIStateGroup_SitForMeal) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SitForMeal@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFF74.
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_OVERRIDES
#include "engine/CAIStateGroup_SitForMeal.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SitForMeal::Alloc()
{
    return new CAIStateGroup_SitForMeal;
}