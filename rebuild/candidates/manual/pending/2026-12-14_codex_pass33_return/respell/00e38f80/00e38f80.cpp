// Leaf: ?Init@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_DEATH_WATCH_PASS32
#include "engine/ECutsceneBehaviour.h"
#include "engine/CV_AssassinAttacksScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CV_AssassinAttacksScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CV_AssassinAttacksScript* pclass,
    void (NScript::CV_AssassinAttacksScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CV_AssassinAttacksScript::CAttackingAssassin::Init()
{
    Screamed = false;
    Game.EntityAttachToScript(Me, "V_AssassinAttacks");
    Game.EntitySetAsOpinionSource(Me, "OPINION_SOURCE_SCRIPTED_ASSASSIN");
    Game.SetThingPersistent(Me, true);
    Game.EntitySetCutsceneBehaviour(Me, CUTSCENE_BEHAVIOUR_PAUSED);
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CV_AssassinAttacksScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAssassinDead"),
            0, &ParentClass, &CV_AssassinAttacksScript::WatchForAssassinDead, Me), CCharString(""));
}
