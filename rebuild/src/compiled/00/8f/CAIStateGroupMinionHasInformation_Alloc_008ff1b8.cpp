// CAIStateGroup_MinionHasInformation::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionHasInformation (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionHasInformation vftable 0x012890C8
// Leaf: ?Alloc@CAIStateGroup_MinionHasInformation@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF1B8, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionHasInformation@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MinionHasInformation) (Ego_r.pdb, header assert); vftable 0x012890C8 (RTTI .?AVCAIStateGroup_MinionHasInformation@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionHasInformation's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionHasInformation` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupMinionHasInformation_IsRunnable_0090f460.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_MINIONHASINFORMATION_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_MinionHasInformation.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionHasInformation::Alloc()
{
    return new CAIStateGroup_MinionHasInformation;
}