// Leaf: ??0CScriptGameResourceObjectScriptedThing@@QAE@AAVCGameScriptInterface@@@Z
// Retail script-resource actor functions.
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
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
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
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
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
#include "engine/fable_ai_action_enums.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"
#include "engine/NTCScriptedControl_CActionDoCreatureAction.h"
#include "engine/NTCScriptedControl_CActionTalkToThing.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"

CScriptGameResourceObjectScriptedThing::CScriptGameResourceObjectScriptedThing(CGameScriptInterface& scriptInterface)
    : ScriptInterface(&scriptInterface), PThing(static_cast<CThing*>(0)), ScriptID(0), NullResource(true), ActionPriority(0)
{
}

CScriptGameResourceObjectScriptedThing::CScriptGameResourceObjectScriptedThing(CGameScriptInterface& scriptInterface, CThing& thing, long scriptID, EScriptAIPriority priority)
    : ScriptInterface(&scriptInterface), PThing(&thing), ScriptID(scriptID), NullResource(false), ActionPriority(0)
{
    CTCScriptedControl* ptc_script_control; PThing->GetTC(TCI_SCRIPTED_CONTROL, &ptc_script_control); ptc_script_control->SetLocked(*this, priority);
    CTCCreatureModeManager* modes;
    if (PThing->GetTC(TCI_ENTITY_MODE_MANAGER, &modes)) {
        if (modes->GetCurrentMode().GetType() == 7)
            modes->RemoveMode(7);
    }
}

CScriptGameResourceObjectScriptedThing::~CScriptGameResourceObjectScriptedThing()
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        if (control->IsLocked()) {
            control->AddAction(new NTCScriptedControl::CActionStopScripting());
            control->ClearLocked();
            control->CleanupAllActions();
        }
    }
}

void CScriptGameResourceObjectScriptedThing::SummonerLightningOrbAttackTarget(const CScriptThing& target)
{
    if (IS_THING_ALIVE(PThing)) {
        if (target.IsAlive()) {
            CThing* targetThing = target.GetPThing();
            CTCScriptedControl* control;
            PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
            control->AddAction(new NTCScriptedControl::CActionSummonerLightningAttackTarget(*targetThing));
        }
    }
}

void CScriptGameResourceObjectScriptedThing::FireProjectileWeaponAtTarget(const CScriptThing& target)
{
    if (IS_THING_ALIVE(PThing)) {
        if (target.IsAlive()) {
            CThing* targetThing = target.GetPThing();
            if (targetThing->GetTypeFlags() & 4) {
                CTCScriptedControl* control;
                PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
                control->AddAction(new NTCScriptedControl::CActionFireProjectileWeapon(*targetThing));
            }
        }
    }
}

bool CScriptGameResourceObjectScriptedThing::IsFollowActionRunning(const CScriptThing& target) const
{
    if (IS_THING_ALIVE(PThing)) {
        if (target.IsAlive()) {
            CTCScriptedControl* control;
            PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
            bool running;
            {
                CCharString name("CActionFollowCreature", -1);
                running = control->IsActionRunning(name);
            }
            if (running)
                return true;
        }
    }
    return false;
}

void CScriptGameResourceObjectScriptedThing::ClearCommands()
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        control->CleanupAllActions();
    }
}

void CScriptGameResourceObjectScriptedThing::WaitWhilePerformingTasks()
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        while (IS_THING_ALIVE(PThing) && !control->IsActionListEmpty()) {
            if (CASuspendableProcess::GetPActiveProcess()) {
                if (CASuspendableProcess::GetPActiveProcess()->IsSuspendableProcessStopping())
                    break;
                CASuspendableProcess::GetPActiveProcess()->SuspendSuspendableProcess();
            }
        }
    }
}

void CScriptGameResourceObjectScriptedThing::PerformExpression(const CScriptThing& target, const CCharString& expression)
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        CThing* targetThing = target.GetPThing();
        control->AddAction(new NTCScriptedControl::CActionPerformExpression(targetThing, expression, -1, -1));
    }
}

void CScriptGameResourceObjectScriptedThing::PlayAnimation(const CCharString& animation, bool stayOnLastFrame, bool clearActions, bool addAsQueuedAction,
                                                                  bool waitForAnimationToFinish, bool usePhysics, bool animMayNeedCameraPositionUpdated, bool allowLooking)
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        if (clearActions) {
            control->CleanupAllActions();
            if (PThing.Get()->GetTypeFlags() & 8)
                ((CThingCreatureBase*)PThing.Get())->FinishCurrentAction();
        }
        control->AddAction(new NTCScriptedControl::CActionPlayAnimation(animation, stayOnLastFrame, false, -1, false, ActionPriority++,
                                                                        addAsQueuedAction, waitForAnimationToFinish, usePhysics,
                                                                        animMayNeedCameraPositionUpdated, allowLooking));
    }
}

void CScriptGameResourceObjectScriptedThing::PlayCombatAnimation(const CCharString& animation, bool b1, bool clearActions, bool b3, bool b4, bool b5, bool b6)
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        if (clearActions) {
            control->CleanupAllActions();
            if (PThing.Get()->GetTypeFlags() & 8)
                ((CThingCreatureBase*)PThing.Get())->FinishCurrentAction();
        }
        control->AddAction(new NTCScriptedControl::CActionPlayCombatAnimation(animation, b1, b3, b4, b5, b6));
    }
}

void CScriptGameResourceObjectScriptedThing::PlayLoopingAnimation(const CCharString& animation, long numLoops, bool useMovement, bool clearActions, bool addAsQueuedAction,
                                                                         bool waitForAnimationToFinish, bool usePhysics, bool animMayNeedCameraPositionUpdated, bool allowLooking)
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        if (clearActions) {
            control->CleanupAllActions();
            if (PThing.Get()->GetTypeFlags() & 8)
                ((CThingCreatureBase*)PThing.Get())->FinishCurrentAction();
        }
        control->AddAction(new NTCScriptedControl::CActionPlayAnimation(animation, false, true, numLoops, useMovement, ActionPriority++,
                                                                        addAsQueuedAction, waitForAnimationToFinish, usePhysics,
                                                                        animMayNeedCameraPositionUpdated, allowLooking));
    }
}

inline NTCScriptedControl::CActionDropGenericBox::CActionDropGenericBox() : ActionID(-1), ActionPluggedIn(false) { }
void CScriptGameResourceObjectScriptedThing::DropGenericBox()
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        control->AddAction(new NTCScriptedControl::CActionDropGenericBox());
    }
}

bool CScriptGameResourceObjectScriptedThing::IsPerformingScriptTask() const
{
    if (IS_THING_ALIVE(PThing)) {
        const CTCScriptedControl* control;
        PThing->PeekTC(&control);
        return !control->IsActionListEmpty();
    }
    return false;
}

void CScriptGameResourceObjectScriptedThing::Wait(float seconds)
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        if (seconds == 0.0f)
            control->AddAction(new NTCScriptedControl::CActionWait(0));
        else
            control->AddAction(new NTCScriptedControl::CActionWait(CMainGameComponent::ConvertSecondsToWF(seconds)));
    }
}

bool CScriptGameResourceObjectScriptedThing::IsNull() const
{
    return NullResource;
}


bool CScriptGameResourceObjectScriptedThing::IsFollowingThing() const
{
    if ((PThing->GetTypeFlags() & 1) && static_cast<const CThingAICreature*>(PThing.Get())->GetCurrentStateGroupType() == AI_STATE_FOLLOWING)
        return true;
    return false;
}


inline CScriptThing::~CScriptThing() { }
void CScriptGameResourceObjectScriptedThing::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase& entity)
{
    if (PThing.Get() && !PThing->IsDead() && entity.GetScriptThing().IsAlive()) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        control->AddAction(new NTCScriptedControl::CActionWaitForThingToFinishPerformingTasks(*entity.GetScriptThing().GetPThing()));
    }
}

void CScriptGameResourceObjectScriptedThing::UnsheatheWeapons()
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* control;
        PThing->GetTC(TCI_SCRIPTED_CONTROL, &control);
        CThingCreatureBase* creature = (CThingCreatureBase*)PThing.Get();
        control->AddAction(new NTCScriptedControl::CActionDoCreatureAction(CCreatureAction_UnsheatheWeapons(*creature)));
    }
}

void CScriptGameResourceObjectScriptedThing::Speak(const CScriptThing& listener, const char* textGroup, ETextGroupSelectionMethod method, bool b1, bool b2, bool b3)
{
    if (IS_THING_ALIVE(PThing)) {
        if (listener.IsAlive()) {
            CThing* me = PThing.Get();
            CThing* listenerThing = listener.GetPThing();
            CTCScriptedControl* control;
            me->GetTC(TCI_SCRIPTED_CONTROL, &control);
            control->AddAction(new NTCScriptedControl::CActionTalkToThing(*listenerThing, textGroup, 0, method, b1, b2, b3));
        }
    }
}

void CScriptGameResourceObjectScriptedThing::Speak(const CScriptThing& listener, unsigned long textID, ETextGroupSelectionMethod method, bool b1, bool b2, bool b3)
{
    if (IS_THING_ALIVE(PThing)) {
        if (listener.IsAlive()) {
            CThing* me = PThing.Get();
            CThing* listenerThing = listener.GetPThing();
            CTCScriptedControl* control;
            me->GetTC(TCI_SCRIPTED_CONTROL, &control);
            control->AddAction(new NTCScriptedControl::CActionTalkToThing(*listenerThing, textID, 0, method, b1, b2, b3));
        }
    }
}

void CScriptGameResourceObjectScriptedThing::AskHeroQuestion(const CScriptThing& hero, const char* textGroup, const CCharString& answer1, const CCharString& answer2, const CCharString& answer3, bool b1, bool b2)
{
    if (IS_THING_ALIVE(PThing)) {
        if (hero.IsAlive()) {
            CThing* me = PThing.Get();
            CThing* listenerThing = hero.GetPThing();
            CTCScriptedControl* control;
            me->GetTC(TCI_SCRIPTED_CONTROL, &control);
            control->AddAction(new NTCScriptedControl::CActionTalkToThing(*listenerThing, textGroup, 0, answer1, answer2, answer3, b1, b2));
        }
    }
}
