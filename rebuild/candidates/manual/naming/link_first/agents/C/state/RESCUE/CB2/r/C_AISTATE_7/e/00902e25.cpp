// CAIStateGroup_MinionBehaviourSad::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionBehaviourSad (operator new 0x00BFEA1A, 0x44 bytes), then a tail jump to the out-of-line default constructor 0x00902825 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionBehaviourSad@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902E25, 22 bytes (/Os: push 0x44 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionBehaviourSad@@SIPAVCAIStateGroupBase@@XZ; push 0x44 = sizeof(CAIStateGroup_MinionBehaviourSad) (Ego_r.pdb 68 bytes);
//   ctor ??0CAIStateGroup_MinionBehaviourSad@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00902825 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionBehaviourSad.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x00902825, the class table 0x0128D11C and slot 0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_WRITTEN_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
// The deleting destructor of CIntelligentPointer<const CThing> is speed-mode code in Fable.exe (0x0048A4F0), this file is size-mode code.
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
class CThing;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroup_MinionBehaviourSad.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionBehaviourSad::Alloc()
{
    return new CAIStateGroup_MinionBehaviourSad;
}
