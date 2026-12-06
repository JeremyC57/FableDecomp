// CAIStateGroup_MinionGuardGreetPlayer::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardGreetPlayer (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionGuardGreetPlayer vftable 0x0128AE20
// Leaf: ?Alloc@CAIStateGroup_MinionGuardGreetPlayer@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901D13, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardGreetPlayer@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_MinionGuardGreetPlayer) (Ego_r.pdb, header assert); vftable 0x0128AE20 (RTTI .?AVCAIStateGroup_MinionGuardGreetPlayer@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionGuardGreetPlayer's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionGuardGreetPlayer` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupMinionGuardGreetPlayer_Initialise_00929640.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDGREETPLAYER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_MinionGuardGreetPlayer.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardGreetPlayer::Alloc()
{
    return new CAIStateGroup_MinionGuardGreetPlayer;
}