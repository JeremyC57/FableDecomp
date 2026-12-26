// CAIStateGroup_CreatureIdleUnderground::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureIdleUnderground (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_CreatureIdleUnderground vftable 0x128A634
// Leaf: ?Alloc@CAIStateGroup_CreatureIdleUnderground@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090103A, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureIdleUnderground@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_CreatureIdleUnderground) (Ego_r.pdb 20 bytes); vftable 0x128A634 (RTTI .?AVCAIStateGroup_CreatureIdleUnderground@@ : CAIStateGroupBase).
// Class (account C, 2026-12-26): engine/CAIStateGroup_CreatureIdleUnderground.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FE331, the class table 0x0128A634 and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_CreatureIdleUnderground.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureIdleUnderground::Alloc()
{
    return new CAIStateGroup_CreatureIdleUnderground;
}
