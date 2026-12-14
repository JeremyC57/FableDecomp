// Leaf: ?Init@CCOE_AcolyteEvil@CV_ChapelOfEvilScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#define FABLE_RETAIL_CV_CHAPELOFEVILSCRIPT_ACOLYTEEVIL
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
#include "engine/CV_ChapelOfEvilScript.h"
#include "engine/fable_script_def_global.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CV_ChapelOfEvilScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CV_ChapelOfEvilScript* pclass,
    void (NScript::CV_ChapelOfEvilScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CV_ChapelOfEvilScript::CCOE_AcolyteEvil::Init()
{
    ParentClass->AddSpawnedFunction(
        new CSpawnedFunc1<CV_ChapelOfEvilScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAcolyteHit"),
            0, ParentClass, &CV_ChapelOfEvilScript::WatchForAcolyteHit, Me), CCharString(""));
    ParentClass->AddSpawnedFunction(
        new CSpawnedFunc1<CV_ChapelOfEvilScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAcolyteDeath"),
            0, ParentClass, &CV_ChapelOfEvilScript::WatchForAcolyteDeath, Me), CCharString(""));
    AcolytePrayerTimer = pGlobalScriptDef->ChapelAcolytePrayerTimer;
    Game.SetThingHasInformation(Me, false, false, false);
    Game.SetIsPushableByHero(Me, false);
}
