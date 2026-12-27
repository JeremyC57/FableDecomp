// CAIStateGroup_SleepOnFloor::Alloc() -- the AI state-group factory: new CAIStateGroup_SleepOnFloor (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x0090181D when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SleepOnFloor@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902C13, 22 bytes (/Os: push 0x20 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SleepOnFloor@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_SleepOnFloor) (Ego_r.pdb 32 bytes);
//   ctor ??0CAIStateGroup_SleepOnFloor@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090181D (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_SleepOnFloor.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x0090181D, the class table 0x0128CD8C and slot 0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_SleepOnFloor.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SleepOnFloor::Alloc()
{
    return new CAIStateGroup_SleepOnFloor;
}
