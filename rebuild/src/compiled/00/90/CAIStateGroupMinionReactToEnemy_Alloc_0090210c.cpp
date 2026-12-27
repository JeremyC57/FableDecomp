// CAIStateGroup_MinionReactToEnemy::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToEnemy (operator new 0x00BFEA1A, 0x1C bytes), then a tail jump to the out-of-line default constructor 0x008FF12E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionReactToEnemy@@SIPAVCAIStateGroupBase@@XZ
// The deleting destructor of CIntelligentPointer<CThingCreatureBase> is size-mode code in Fable.exe (0x004D6915); the switch must stand before the pragma.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "engine/CIntelligentPointer.h"
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090210C, 22 bytes (/Os: push 0x1c ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToEnemy@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionReactToEnemy) (Ego_r.pdb 28 bytes);
//   ctor ??0CAIStateGroup_MinionReactToEnemy@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF12E (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionReactToEnemy.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FF12E, the class table 0x0128B500 and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_MinionReactToEnemy.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToEnemy::Alloc()
{
    return new CAIStateGroup_MinionReactToEnemy;
}
