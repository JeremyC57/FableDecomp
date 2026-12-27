// CAIStateGroup_CreatureGoUnderground::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureGoUnderground (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_CreatureGoUnderground vftable 0x0128A5D8
// Leaf: ?Alloc@CAIStateGroup_CreatureGoUnderground@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00900FFA, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureGoUnderground@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_CreatureGoUnderground)
//   (Ego_r.pdb: no own members); vftable 0x0128A5D8 (RTTI .?AVCAIStateGroup_CreatureGoUnderground@@ : CAIStateGroupBase).
// Class (account C, 2026-12-26): engine/CAIStateGroup_CreatureGoUnderground.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FE30C, the class table 0x0128A5D8 and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_CreatureGoUnderground.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureGoUnderground::Alloc()
{
    return new CAIStateGroup_CreatureGoUnderground;
}
