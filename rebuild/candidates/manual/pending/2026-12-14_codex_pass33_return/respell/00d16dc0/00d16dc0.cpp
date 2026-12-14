// Leaf: ?Init@CBH_GangLeader@CQ_BountyHuntScript@NScript@@EAEXXZ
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
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_GANGDEPUTY2
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_HOSTAGE1
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_HOSTAGE2
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_GANGLEADER
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_WATCHFORDECAPITATION
#include "engine/CQ_BountyHuntScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_BountyHuntScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_BountyHuntScript* pclass,
    void (NScript::CQ_BountyHuntScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_BountyHuntScript::CBH_GangLeader::Init()
{
    hitCount = 0;
    HealthInitial = 0;
    HealthCurrent = 0;
    stage1Done = false;
    stage2Done = false;
    stage3Done = false;
    stage4Done = false;
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_BountyHuntScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForLeaderKilled"),
            0, &ParentClass, &CQ_BountyHuntScript::WatchForLeaderKilled, Me), CCharString(""));
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_BountyHuntScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForDecapitation"),
            0, &ParentClass, &CQ_BountyHuntScript::WatchForDecapitation, Me), CCharString(""));
}
