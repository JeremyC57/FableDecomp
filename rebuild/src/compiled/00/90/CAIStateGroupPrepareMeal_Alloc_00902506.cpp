// CAIStateGroup_PrepareMeal::Alloc() -- the AI state-group factory: new CAIStateGroup_PrepareMeal (operator new 0x00BFEA1A, 0x44 bytes), then a tail jump to the out-of-line default constructor 0x008FFFBE when the block is not null
// Leaf: ?Alloc@CAIStateGroup_PrepareMeal@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902506, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_PrepareMeal@@SIPAVCAIStateGroupBase@@XZ; push 0x44 = sizeof(CAIStateGroup_PrepareMeal) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_PrepareMeal@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFFBE.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL
#define FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_OVERRIDES
#include "engine/CAIStateGroup_PrepareMeal.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_PrepareMeal::Alloc()
{
    return new CAIStateGroup_PrepareMeal;
}