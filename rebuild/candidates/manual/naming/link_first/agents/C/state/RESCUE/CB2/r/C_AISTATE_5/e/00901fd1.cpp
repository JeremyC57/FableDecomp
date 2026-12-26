// CAIStateGroup_MinionMotherProtectFamily::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionMotherProtectFamily (operator new 0x00BFEA1A, 0x1C bytes), then a tail jump to the out-of-line default constructor 0x008FEE89 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionMotherProtectFamily@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901FD1, 22 bytes (/Os: push 0x1c ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionMotherProtectFamily@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionMotherProtectFamily) (Ego_r.pdb 28 bytes);
//   ctor ??0CAIStateGroup_MinionMotherProtectFamily@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FEE89 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionMotherProtectFamily.h. Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated, so the class declares none (rule R1)
//   and this object holds it.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_MINION_MOTHER_PROTECT_PASS33
#define FABLE_RETAIL_CAISTATEGROUP_MINIONMOTHERPROTECTFAMILY_ALLOC_UNIT
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
// The deleting destructor of CIntelligentPointer<const CThingCreatureBase> is speed-mode code in Fable.exe, this file is size-mode code.
class CThingCreatureBase;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThingCreatureBase
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionMotherProtectFamily.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionMotherProtectFamily::Alloc()
{
    return new CAIStateGroup_MinionMotherProtectFamily;
}
