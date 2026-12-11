// Leaf: ?FollowThread@CExpression_FollowScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
// Inferred: FableWin +0xcd..+0x164 and the generated loop in WatchForTraderHit retain the post-loop script termination check.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CExpression_FollowScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"

void NScript::CExpression_FollowScript::FollowThread()
{
    TRetVoid _Fail_Val;
    CScriptThing TargetedThing = Game->GetHeroTargetedThing();
    if (TargetedThing.IsAlive()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        CScriptGameResourceObjectScriptedThingBase seh_target;
        Game->StartScriptingEntity(TargetedThing, seh_target, SCRIPT_AI_PRIORITY_HIGHEST);
        seh_target.FollowThing(Game->GetHero(), 1.0f, true);
        if (false) {} else for (;; Game->NewScriptFrame()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    } else {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
    }
}
