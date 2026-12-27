// CAIStateGroup_MinionGuardFollowPlayer::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardFollowPlayer (operator new 0x00BFEA1A, 0x1C bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255 (out of line), then the CAIStateGroup_MinionGuardFollowPlayer vftable 0x01288DCC
// Leaf: ?Alloc@CAIStateGroup_MinionGuardFollowPlayer@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FED9B, 36 bytes (/Os: push esi ; push 0x1c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardFollowPlayer@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionGuardFollowPlayer) (Ego_r.pdb); vftable 0x01288DCC (RTTI .?AVCAIStateGroup_MinionGuardFollowPlayer@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionGuardFollowPlayer's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionGuardFollowPlayer` inlines the implicit one, as retail does. Layout: no engine header models CAIStateGroup_MinionGuardFollowPlayer, so it is declared here on engine/CAIStateGroupBase.h (its base CAIStateGroupBase; Ego_r.pdb sizeof 0x1c: the 0x14 base plus the two members below); virtuals: one per retail vftable slot bound to a CAIStateGroup_MinionGuardFollowPlayer spelling, with that spelling's access.
//   Direct base CAIStateGroupBase (inlined call to 0x008FD255, as in retail). Own members from Ego_r.pdb at +0x14 / +0x18 (sizeof 0x1C; plain
//     scalars the implicit ctor leaves alone). Slot 14 IsStillValidInternal is the class's own new virtual (MBE, Ego_r + FableWin).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
class CAIStateGroup_MinionGuardFollowPlayer : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x008FED9B Ego_r.pdb + FableWin.pdb
    virtual void Initialise(class CAIBrain &, class CThingAICreature &, long, enum EScriptAIPriority, class CCharString const &);// slot 1 0x0090C160 ?Initialise@CAIStateGroup_MinionGuardFollowPlayer@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z, the landed row
    virtual bool IsStillValid() const;                                  // slot 5 0x0090C190 ?IsStillValid@CAIStateGroup_MinionGuardFollowPlayer@@UBE_NXZ, the landed row
    virtual void OnReplace();                                           // slot 10 0x0090C670 ?OnReplace@CAIStateGroup_MinionGuardFollowPlayer@@UAEXXZ, the landed row
    virtual bool IsRunnable();                                          // slot 11 0x0090C1A0 ?IsRunnable@CAIStateGroup_MinionGuardFollowPlayer@@UAE_NXZ, the landed row
    virtual void Update();                                              // slot 12 0x0090C540 ?Update@CAIStateGroup_MinionGuardFollowPlayer@@UAEXXZ, the landed row
protected:
    virtual bool IsStillValidInternal(bool) const;                      // slot 14 0x0090C2D0 ?IsStillValidInternal@CAIStateGroup_MinionGuardFollowPlayer@@MBE_N_N@Z, the landed row
public:
    float StartTime;                                                    // +0x14 Ego_r.pdb (struct_layouts_egor.tsv)
    unsigned long FrameToNextCheckIsRunnable;                           // +0x18 Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionGuardFollowPlayer) == 0x1c);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardFollowPlayer::Alloc()
{
    return new CAIStateGroup_MinionGuardFollowPlayer;
}