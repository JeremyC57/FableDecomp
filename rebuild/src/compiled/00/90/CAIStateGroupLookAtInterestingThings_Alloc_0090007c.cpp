// CAIStateGroup_LookAtInterestingThings::Alloc() -- the AI state-group factory: new CAIStateGroup_LookAtInterestingThings (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_LookAtInterestingThings vftable 0x01289BBC
// Leaf: ?Alloc@CAIStateGroup_LookAtInterestingThings@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090007C, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_LookAtInterestingThings@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_LookAtInterestingThings) (Ego_r.pdb, header assert); vftable 0x01289BBC (RTTI .?AVCAIStateGroup_LookAtInterestingThings@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_LookAtInterestingThings's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_LookAtInterestingThings` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupLookAtInterestingThings_AllowPriorityOverlap_008fdc8e.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_LOOKATINTERESTINGTHINGS_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_LookAtInterestingThings.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_LookAtInterestingThings::Alloc()
{
    return new CAIStateGroup_LookAtInterestingThings;
}