// Leaf: ?Init@CBriarRose@CV_IntroductionToTrophiesScript@NScript@@EAEXXZ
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
#include "engine/CV_IntroductionToTrophiesScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CV_IntroductionToTrophiesScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CV_IntroductionToTrophiesScript* pclass,
    void (NScript::CV_IntroductionToTrophiesScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CV_IntroductionToTrophiesScript::CBriarRose::Init()
{
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CV_IntroductionToTrophiesScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAttack"),
            0, &ParentClass, &CV_IntroductionToTrophiesScript::WatchForAttack, Me), CCharString(""));
    Game.SetThingHasInformation(Me, false, true, false);
    Game.EntitySheatheWeapons(Me, false);
    Game.EntitySetAsOpinionSource(Me, "OPINION_SOURCE_BRIAR_ROSE_LOUD");
    Game.EntitySetAsKillable(Me, false, true);
    Game.SetIsPushableByHero(Me, false);
    Game.MiniMapAddMarker(Me, "HUD_ORB_QUEST_VIGNETTE");
}
