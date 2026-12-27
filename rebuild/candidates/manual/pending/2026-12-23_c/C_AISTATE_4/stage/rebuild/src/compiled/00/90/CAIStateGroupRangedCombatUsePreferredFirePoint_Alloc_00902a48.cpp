// CAIStateGroup_RangedCombatUsePreferredFirePoint::Alloc() -- the AI state-group factory: new CAIStateGroup_RangedCombatUsePreferredFirePoint (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x00900EEC when the block is not null
// Leaf: ?Alloc@CAIStateGroup_RangedCombatUsePreferredFirePoint@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902A48, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_RangedCombatUsePreferredFirePoint@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_RangedCombatUsePreferredFirePoint) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_RangedCombatUsePreferredFirePoint@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900EEC.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_RangedCombatUsePreferredFirePoint.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_RangedCombatUsePreferredFirePoint::Alloc()
{
    return new CAIStateGroup_RangedCombatUsePreferredFirePoint;
}