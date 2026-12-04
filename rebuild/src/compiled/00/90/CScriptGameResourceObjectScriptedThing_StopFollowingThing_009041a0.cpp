// Leaf: ?StopFollowingThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@@Z
#define FABLE_RETAIL_SCRIPTEDTHING_STOP_INLINE_SIZE
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISACTIONLISTEMPTY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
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

#include "engine/NTCScriptedControl_CActionTurnToFacePosition.h"
#include "engine/NTCScriptedControl_CActionPickUpGenericBox.h"
#include "engine/NTCScriptedControl_CActionStopScripting.h"
#include "engine/CTCCreatureModeManager.h"
#include "stlport/fable_containers.h"
#include "engine/EAIStateGroupType.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CASuspendableProcess.h"
#include "engine/NTCScriptedControl_CActionPerformExpression.h"
#include "engine/NTCScriptedControl_CActionWaitForThingToFinishPerformingTasks.h"
#include "engine/NTCScriptedControl_CActionFireProjectileWeapon.h"
#include "engine/NTCScriptedControl_CActionWait.h"
#include "engine/NTCScriptedControl_CActionPlayAnimation.h"
#include "engine/NTCScriptedControl_CActionPlayCombatAnimation.h"
#include "engine/NTCScriptedControl_CActionDropGenericBox.h"
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#pragma optimize("ty", on)
template<> inline CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CThingCreatureBase* pointer) { SetPointer(pointer); }
#pragma optimize("s", on)
template CIntelligentPointer<CThingCreatureBase>::~CIntelligentPointer();
#pragma optimize("", on)
#pragma optimize("s", on)
#pragma optimize("y", off)
template<> bool CDefinitionManager::GetDef<CExpressionDef>(const CCharString& name, CDefPointer<const CExpressionDef>* out) const
{
    CDefPointer<const CDefClassBase> def = GetPDefFromInstantiationName(name);
    if (def.Get()) {
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#pragma optimize("", on)
NEntityEvents::CEventExpressionPerformedTo::CEventExpressionPerformedTo(
    CThingCreatureBase* performedBy, long durationInFrames, const CDefPointer<const CExpressionDef>& expression,
    long extraData1, long extraData2)
    : PerformedBy(performedBy), PExpressionDef(expression), DurationInFrames(durationInFrames),
      ExtraData1(extraData1), ExtraData2(extraData2) { }
void CScriptGameResourceObjectScriptedThing::StopFollowingThing(const CScriptThing& target)
{
    if (IS_THING_ALIVE(PThing)) {
        if (target.IsAlive()) {
            CTCScriptedControl* control;
            PThing->GetTC(&control);
            if (control->GetScriptAIPriority() == SCRIPT_AI_PRIORITY_HIGHEST) {
                CCharString name("CActionFollowCreature", -1);
                control->TerminateActionByName(name);
            } else {
                CThingCreatureBase* targetThing = static_cast<CThingCreatureBase*>(target.GetPThing());
                CThing* me = PThing.Get();
                CDefPointer<const CExpressionDef> def(NULL_DEF);
                {
                    CCharString name("EXPRESSION_WAIT", -1);
                    CGameDefinitionManager::Get().GetDef(name, &def);
                }
                CTCEntityEvents* events;
                if (me->GetTC(&events))
                    events->AddEvent(new NEntityEvents::CEventExpressionPerformedTo(targetThing, 0, def, -1, -1));
            }
        }
    }
}
#pragma optimize("s", on)