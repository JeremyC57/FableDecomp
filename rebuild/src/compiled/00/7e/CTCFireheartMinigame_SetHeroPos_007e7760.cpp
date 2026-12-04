// Leaf: ?SetHeroPos@CTCFireheartMinigame@@QAEXJJ_N@Z
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
// CScriptGameResourceObjectScriptedThing::FollowPreCalculatedRoute at 0x00903F30.
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISLOCKED
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CLEANUPALLACTIONS
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/ThingAlive.h"

#include "engine/CGameScriptInterface.h"
#include "engine/CWorld.h"
#include "engine/CASuspendableProcess.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCFireheartMinigame.h"
void CTCFireheartMinigame::SetHeroPos(long x, long y, bool instantly)
{
    if (XPos == x && YPos == y)
        return;
    XPos = x;
    YPos = y;
    if (instantly) {
        CTCPhysicsBase* physics = GetParentThing().GetPhysicsTC();
        physics->SetPosition(Markers[x][y]->GetPos());
        return;
    }
    CTCScriptedControl* control;
    GetParentThing().GetTC(&control);
    if (CASuspendableProcess::GetPActiveProcess()) {
        GetWorld().GetGameScriptInterface().StartScriptingEntity(GetParentThing().GetScriptThing(), ScriptData, SCRIPT_AI_PRIORITY_HIGHEST);
    }
    control->AddAction(new NTCScriptedControl::CActionMoveTo(Markers[x][y]->GetPos(), AI_MOVEMENT_WALKING, 0.0f, true, false));
    Moving = true;
}
