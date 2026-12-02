#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CQ_MinionClifftopChaseScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#ifdef OMIT_SPAWNED_CALLBACK
CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) {}
#else
extern CGameScriptInterfaceBase* pDSTGame;
CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
CScriptThing::~CScriptThing() {}
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const {
    return PImp.IsNull() ? AI_STATE_NONE : PImp->GetCurrentStateGroupType();
}
NScript::CIsThingAlive::~CIsThingAlive() {}
#endif
