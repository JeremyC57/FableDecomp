// NScript::CExpression_FollowScript::FollowThread() -- the Expression_Follow spawned thread: take the hero's targeted thing; if it is
// alive, script it to follow the hero until the thread terminates; otherwise deactivate the active quest
// Leaf: ?FollowThread@CExpression_FollowScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEA240, 384 bytes, thiscall, plain `ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?FollowThread@CExpression_FollowScript@NScript@@QAEXXZ; the landed Main 0x00EEA020 spawns it
//   ("FollowThread" literal 0x012F55E8, member pointer 0x00EEA240).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CScriptThing dtor 0x004AA840 (called at the early exits, expanded at
//   the follow exit), CBaseObject ctor / dtor 0x0099A380 / 0x0099A430, CScriptGameResourceObjectScriptedThingBase::FollowThing
//   0x007E7320, ~CCharString 0x0099EAE0, operator delete 0x00BFE9BC; CGameScriptInterfaceBase slots 7 NewScriptFrame,
//   8 StartScriptingEntity, 70 GetHero, 71 GetHeroTargetedThing, 281 DeactivateQuestLater, 655 GetActiveQuestName; CScriptThing
//   slot 75 IsAlive (the inline null-safe wrapper).
// Layout: retail NScript headers; the class has no engine header (the landed Main 0x00EEA020 declares it in its row), so it is
//   declared here as there (CLevelScriptBase<CQ_SunnyvaleMasterData>, T unrecoverable, enters no symbol).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"

inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }

namespace NScript {
class CQ_SunnyvaleMasterData;
class CExpression_FollowScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void Main();                                // 0x00EEA020
    void FollowThread();                                // 0x00EEA240
};

void CExpression_FollowScript::FollowThread()
{
    CScriptThing target = Game->GetHeroTargetedThing();
    if (target.IsAlive()) {
        if (IsActiveThreadTerminating())
            return;
        CScriptGameResourceObjectScriptedThingBase follower;
        Game->StartScriptingEntity(target, follower, (EScriptAIPriority)4);
        follower.FollowThing(Game->GetHero(), 1.0f, true);
        for (;;) {
            if (IsActiveThreadTerminating())
                return;
            Game->NewScriptFrame();
        }
    } else {
        if (IsActiveThreadTerminating())
            return;
        Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
    }
}
}   // namespace NScript
