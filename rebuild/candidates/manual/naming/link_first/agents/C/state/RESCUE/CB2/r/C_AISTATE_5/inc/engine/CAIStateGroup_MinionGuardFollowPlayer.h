#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONGUARDFOLLOWPLAYER_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONGUARDFOLLOWPLAYER_H
#include "engine/CAIStateGroupBase.h"
// Ego_r.pdb CAIStateGroup_MinionGuardFollowPlayer (28 bytes: StartTime +0x14, FrameToNextCheckIsRunnable +0x18); member spellings and
// access from Ego_r.pdb + FableWin.pdb. IsStillValidInternal opens vtable slot 14 (retail `call [eax+38h]`, 0x0090C298).
class CAIStateGroup_MinionGuardFollowPlayer : public CAIStateGroupBase {
public:
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDFOLLOWPLAYER_ALLOC_UNIT   // opt-in (account C, 2026-12-26), off by default: the other members that Ego_r.pdb and FableWin.pdb name and the Alloc file needs; declarations only, no layout change
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();          // 0x008FED9B
#endif
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority script_priority,
                            const CCharString& name);                    // slot 1  0x0090C160
    virtual bool IsStillValid() const;                                   // slot 5  0x0090C190
    virtual void OnReplace();                                            // slot 10 0x0090C670
    virtual bool IsRunnable();                                           // slot 11 0x0090C1A0
    virtual void Update();                                               // slot 12 0x0090C540
protected:
    virtual bool IsStillValidInternal(bool) const;                       // slot 14 0x0090C2D0
    float StartTime;                                                     // +0x14
    unsigned long FrameToNextCheckIsRunnable;                            // +0x18
};
FABLE_STATIC_ASSERT_AT(19, sizeof(CAIStateGroup_MinionGuardFollowPlayer) == 0x1c);
#endif
