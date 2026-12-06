// CAIStateGroup_MinionGuardReactToBodyFoundMessage::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardReactToBodyFoundMessage (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionGuardReactToBodyFoundMessage vftable 0x012892B8
// Leaf: ?Alloc@CAIStateGroup_MinionGuardReactToBodyFoundMessage@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF462, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardReactToBodyFoundMessage@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_MinionGuardReactToBodyFoundMessage) (Ego_r.pdb, header assert); vftable 0x012892B8 (RTTI .?AVCAIStateGroup_MinionGuardReactToBodyFoundMessage@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionGuardReactToBodyFoundMessage's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionGuardReactToBodyFoundMessage` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupMinionGuardReactToBodyFoundMessage_Update_00911300.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#include "engine/CAIStateGroup_MinionGuardReactToBodyFoundMessage.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardReactToBodyFoundMessage::Alloc()
{
    return new CAIStateGroup_MinionGuardReactToBodyFoundMessage;
}