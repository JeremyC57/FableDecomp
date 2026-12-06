// CAIStateGroup_KidWanderNearKids::Alloc() -- the AI state-group factory: new CAIStateGroup_KidWanderNearKids (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_KidWanderNearKids vftable 0x01289798
// Leaf: ?Alloc@CAIStateGroup_KidWanderNearKids@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FFB64, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_KidWanderNearKids@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_KidWanderNearKids) (Ego_r.pdb, header assert); vftable 0x01289798 (RTTI .?AVCAIStateGroup_KidWanderNearKids@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_KidWanderNearKids's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_KidWanderNearKids` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupKidWanderNearKids_AllowPriorityOverlap_008fd99e.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_KIDWANDERNEARKIDS_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_KidWanderNearKids.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_KidWanderNearKids::Alloc()
{
    return new CAIStateGroup_KidWanderNearKids;
}