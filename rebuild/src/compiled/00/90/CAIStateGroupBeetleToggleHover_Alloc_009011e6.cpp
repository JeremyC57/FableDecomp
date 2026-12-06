// CAIStateGroup_BeetleToggleHover::Alloc() -- the AI state-group factory: new CAIStateGroup_BeetleToggleHover (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_BeetleToggleHover vftable 0x0128A6EC
// Leaf: ?Alloc@CAIStateGroup_BeetleToggleHover@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009011E6, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BeetleToggleHover@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_BeetleToggleHover) (Ego_r.pdb, header assert); vftable 0x0128A6EC (RTTI .?AVCAIStateGroup_BeetleToggleHover@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_BeetleToggleHover's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_BeetleToggleHover` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupBeetleToggleHover_IsRunnable_009210a0.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#include "engine/CAIStateGroup_BeetleToggleHover.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BeetleToggleHover::Alloc()
{
    return new CAIStateGroup_BeetleToggleHover;
}