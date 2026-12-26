// CAIStateGroup_MinionGuardFollowPlayer::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardFollowPlayer (operator new 0x00BFEA1A, 0x1C bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255 (out of line), then the CAIStateGroup_MinionGuardFollowPlayer vftable 0x01288DCC
// Leaf: ?Alloc@CAIStateGroup_MinionGuardFollowPlayer@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FED9B, 36 bytes (/Os: push esi ; push 0x1c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardFollowPlayer@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionGuardFollowPlayer) (Ego_r.pdb); vftable 0x01288DCC (RTTI .?AVCAIStateGroup_MinionGuardFollowPlayer@@).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionGuardFollowPlayer.h. Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated, so the class declares none (rule R1)
//   and this object holds it.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDFOLLOWPLAYER_ALLOC_UNIT
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CAIStateGroup_MinionGuardFollowPlayer.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardFollowPlayer::Alloc()
{
    return new CAIStateGroup_MinionGuardFollowPlayer;
}
