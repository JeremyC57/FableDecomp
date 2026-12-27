// CAIStateGroup_StayNearFoodHall::Alloc() -- the AI state-group factory: new CAIStateGroup_StayNearFoodHall (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x00900129 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_StayNearFoodHall@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090256C, 22 bytes (/Os: push 0x28 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_StayNearFoodHall@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_StayNearFoodHall) (Ego_r.pdb 40 bytes);
//   ctor ??0CAIStateGroup_StayNearFoodHall@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900129 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_StayNearFoodHall.h. Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated, so the class declares none (rule R1)
//   and this object holds it.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
// The deleting destructor of CIntelligentPointer<CThingBuilding> is speed-mode code in Fable.exe, this file is size-mode code.
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingBuilding
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_StayNearFoodHall.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_StayNearFoodHall::Alloc()
{
    return new CAIStateGroup_StayNearFoodHall;
}
