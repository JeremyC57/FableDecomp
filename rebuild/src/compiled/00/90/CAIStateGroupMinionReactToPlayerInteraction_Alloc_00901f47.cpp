// CAIStateGroup_MinionReactToPlayerInteraction::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToPlayerInteraction (operator new 0x00BFEA1A, 0x3C bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionReactToPlayerInteraction vftable 0x0128B1B8
// Leaf: ?Alloc@CAIStateGroup_MinionReactToPlayerInteraction@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901F47, 36 bytes (/Os: push esi ; push 0x3c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToPlayerInteraction@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_MinionReactToPlayerInteraction) (Ego_r.pdb, header assert); vftable 0x0128B1B8 (RTTI .?AVCAIStateGroup_MinionReactToPlayerInteraction@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionReactToPlayerInteraction's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionReactToPlayerInteraction` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupMinionReactToPlayerInteraction_IsTimingCritical_008fec7d.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOPLAYERINTERACTION_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_MinionReactToPlayerInteraction.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToPlayerInteraction::Alloc()
{
    return new CAIStateGroup_MinionReactToPlayerInteraction;
}