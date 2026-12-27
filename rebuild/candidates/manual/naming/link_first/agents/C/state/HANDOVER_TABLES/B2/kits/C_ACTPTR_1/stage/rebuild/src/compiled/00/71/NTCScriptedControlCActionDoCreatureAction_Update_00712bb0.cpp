// NTCScriptedControl::CActionDoCreatureAction::Update() -- hands the creature action to the creature once, then ends when the creature is idle or runs another action
// Leaf: ?Update@CActionDoCreatureAction@NTCScriptedControl@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00712BB0, 112 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CThingCreatureBase::IsPerformingAnyAction 0x006622A0, CCreatureActionBase::GetActionID 0x00692620, CThingCreatureBase::SetCurrentAction 0x006644F0.
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CREATURE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_LOADING
#define FABLE_RETAIL_CCREATUREACTION_RELOADMISSILEWEAPON
#define FABLE_RETAIL_CCREATUREACTION_AIMMISSILEWEAPON
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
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
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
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
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CCreatureAction_ReloadMissileWeapon.h"
#include "engine/CCreatureAction_AimMissileWeapon.h"
#include "engine/CCreatureAction_FireMissileWeapon.h"

inline CThingCreatureBase& CTCScriptedControl::GetParentCreature() { return static_cast<CThingCreatureBase&>(GetParentThing()); }
inline CThingCreatureBase& CTCScriptedControl::CActionBase::GetParentCreature() { return PTCScript->GetParentCreature(); }

namespace NTCScriptedControl {
void CActionDoCreatureAction::Update()
{
    CThingCreatureBase& creature = GetParentCreature();
    if (!ActionSet) {
        if (creature.IsPerformingAnyAction()) {
            if (creature.PeekPCurrentAction()->GetActionID() == ActionID)
                return;
            Terminated = true;
        }
        creature.SetCurrentAction(*Action.Get());
        ActionID = creature.PeekPCurrentAction()->GetActionID();
        ActionSet = true;
    } else {
        if (!creature.IsPerformingAnyAction() || creature.PeekPCurrentAction()->GetActionID() != ActionID)
            Terminated = true;
    }
}
}
