// CAIStateGroup_KidHurtSelfRunToMother::Alloc() -- the AI state-group factory: new CAIStateGroup_KidHurtSelfRunToMother (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_KidHurtSelfRunToMother vftable 0x01289824
// Leaf: ?Alloc@CAIStateGroup_KidHurtSelfRunToMother@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FFC38, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_KidHurtSelfRunToMother@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_KidHurtSelfRunToMother) (Ego_r.pdb, header assert); vftable 0x01289824 (RTTI .?AVCAIStateGroup_KidHurtSelfRunToMother@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_KidHurtSelfRunToMother's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_KidHurtSelfRunToMother` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupKidHurtSelfRunToMother_OnActivate_00914ef0.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_KID_HURT_SELF_PASS23
#include "engine/CAIStateGroup_KidHurtSelfRunToMother.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_KidHurtSelfRunToMother::Alloc()
{
    return new CAIStateGroup_KidHurtSelfRunToMother;
}