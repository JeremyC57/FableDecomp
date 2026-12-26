// CAIStateGroup_NymphFloatAround::Alloc() -- the AI state-group factory: new CAIStateGroup_NymphFloatAround (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x0090059C when the block is not null
// Leaf: ?Alloc@CAIStateGroup_NymphFloatAround@@SIPAVCAIStateGroupBase@@XZ
// The deleting destructor of CIntelligentPointer<CThingCreatureBase> is size-mode code in Fable.exe (0x004D6915); the switch must stand before the pragma.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "engine/CIntelligentPointer.h"
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902686, 22 bytes (/Os: push 0x24 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_NymphFloatAround@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_NymphFloatAround) (Ego_r.pdb 36 bytes);
//   ctor ??0CAIStateGroup_NymphFloatAround@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090059C (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_NymphFloatAround.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x0090059C, the class table 0x0128C134 and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_NymphFloatAround.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_NymphFloatAround::Alloc()
{
    return new CAIStateGroup_NymphFloatAround;
}
