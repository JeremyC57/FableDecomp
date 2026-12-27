// CAIStateGroup_VillageTaskPickCrops::Alloc() -- the AI state-group factory: new CAIStateGroup_VillageTaskPickCrops (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FFAD0 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_VillageTaskPickCrops@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009023F8, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_VillageTaskPickCrops@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_VillageTaskPickCrops) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_VillageTaskPickCrops@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFAD0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPICKCROPS_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPICKCROPS_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPICKCROPS_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_VillageTaskPickCrops.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_VillageTaskPickCrops::Alloc()
{
    return new CAIStateGroup_VillageTaskPickCrops;
}