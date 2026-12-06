// CAIStateGroup_StandStill::Alloc() -- the AI state-group factory: new CAIStateGroup_StandStill (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_StandStill vftable 0x01289D88
// Leaf: ?Alloc@CAIStateGroup_StandStill@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00900460, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_StandStill@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_StandStill) (Ego_r.pdb, header assert); vftable 0x01289D88 (RTTI .?AVCAIStateGroup_StandStill@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_StandStill's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_StandStill` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupStandStill_CAIStateGroupStandStill_008fde1b.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_STANDSTILL_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_STANDSTILL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_StandStill.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_StandStill::Alloc()
{
    return new CAIStateGroup_StandStill;
}