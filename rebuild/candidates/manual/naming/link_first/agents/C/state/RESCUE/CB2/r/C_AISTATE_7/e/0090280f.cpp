// CAIStateGroup_MinionBehaviourGreetCreature::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionBehaviourGreetCreature (operator new 0x00BFEA1A, 0x1C bytes), then a tail jump to the out-of-line default constructor 0x0090095D when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionBehaviourGreetCreature@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090280F, 22 bytes (/Os: push 0x1c ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionBehaviourGreetCreature@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionBehaviourGreetCreature) (Ego_r.pdb 28 bytes);
//   ctor ??0CAIStateGroup_MinionBehaviourGreetCreature@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090095D (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionBehaviourGreetCreature.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x0090095D, the class table 0x0128C404 and slot 0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
// The deleting destructor of CIntelligentPointer<const CThing> is speed-mode code in Fable.exe (0x0048A4F0), this file is size-mode code.
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
class CThing;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionBehaviourGreetCreature.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionBehaviourGreetCreature::Alloc()
{
    return new CAIStateGroup_MinionBehaviourGreetCreature;
}
