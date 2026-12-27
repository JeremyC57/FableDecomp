// Leaf: ??0CActionSummonerLightningAttackTarget@NTCScriptedControl@@QAE@ABVCThing@@@Z
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"
inline CScriptThing::CScriptThing() : CBaseClass() { }
inline CScriptThing::~CScriptThing() { }


inline NTCScriptedControl::CActionTurnToFacePosition::CActionTurnToFacePosition(const C3DVector& position, float requiredFOV)
    : Position(position), RequiredFOV(requiredFOV) { }
NTCScriptedControl::CActionSummonerLightningAttackTarget::CActionSummonerLightningAttackTarget(const CThing& target)
    : PTarget(target.GetScriptThing()), StartedAttack(false), TurnedToFace(false), TurnToFaceAction(target.GetPos(), 0.013888889f)
{
}
