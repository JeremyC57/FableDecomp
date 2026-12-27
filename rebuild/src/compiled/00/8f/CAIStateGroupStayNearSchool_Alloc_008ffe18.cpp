// CAIStateGroup_StayNearSchool::Alloc() -- the AI state-group factory: new CAIStateGroup_StayNearSchool (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_StayNearSchool vftable 0x1289970
// Leaf: ?Alloc@CAIStateGroup_StayNearSchool@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FFE18, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_StayNearSchool@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_StayNearSchool) (Ego_r.pdb 20 bytes); vftable 0x1289970 (RTTI .?AVCAIStateGroup_StayNearSchool@@ : CAIStateGroupBase).
// Class (account C, 2026-12-26): engine/CAIStateGroup_StayNearSchool.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FDAC8, the class table 0x01289970 and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_StayNearSchool.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_StayNearSchool::Alloc()
{
    return new CAIStateGroup_StayNearSchool;
}
