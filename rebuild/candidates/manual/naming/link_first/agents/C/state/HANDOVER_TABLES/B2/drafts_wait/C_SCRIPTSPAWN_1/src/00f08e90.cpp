// NScript::CQ_AmbushTradersScript::CAT_Sentry::Init() -- the ambush-traders sentry: wander about where it stands (minimum 0, maximum the def's AmbushTradersSentryWanderDistance) in scripting state group 4, make it and the hero enemies of each other, then each living bandit of the parent's AllBandits (stopping if the thread is done), spawn the parent's WatchForHeroAttackOnSentry and WatchForEnemyDeath threads on it, and clear SentrySeenSpy
// Revisit: inline-depth -- `#pragma inline_depth(0)` stands only around the constructor of CSpawnedFunc1: Fable.exe calls the copy 0x004ABE90 and the destructor
//   0x004AA840 of CScriptThing inside the constructor it expands here, and expands the copy at the call. The natural form (no pragma) and the row flags /d2inlS1..40 and
//   /d2inlT14..200 do not give the function (2026-12-27); same form as the landed 0x00F083A0 (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?Init@CAT_Sentry@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F08E90, 961 bytes, plain `ret`; entity-script vtable 0x012F7E30 slot 2 (Init), stored
//   by the landed CAT_Sentry::Alloc 0x00F04510 (Main 0x00F045E0 is slot 1); PDB
//   ?Init@CAT_Sentry@CQ_AmbushTradersScript@NScript@@EAEXXZ (Ego_r.pdb 0x00F89B40 + FableWin.pdb 0x0363A6D0, both between
//   Alloc/GetParentScript and OnPersist/Main as here). Catalog label is a propagated sub_.
// Callees: CScriptThing::GetPos slot 6 (+0x18) / IsAlive slot 75 (+0x12c), CScriptThing copy 0x004ABE90 / dtor 0x004AA840,
//   CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30, operator new 0x00BFEA1A, CCharString 0x0099EBF0 / 0x0099EAE0,
//   operator+ 0x0099F570, CSpawnedFuncBase ctor 0x00CDD450, CScriptBase::AddSpawnedFunction 0x00CB7E50;
//   CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing> vtable 0x012F7EBC; the spawned functions are
//   CQ_AmbushTradersScript::WatchForHeroAttackOnSentry 0x00F09260 and ::WatchForEnemyDeath 0x00F08590 (both landed);
//   CGameScriptInterface slots 70, 597, 763 SetWanderCentrePoint, 766 SetWanderMinDistance, 769 SetWanderMaxDistance,
//   784 SetScriptingStateGroup.
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_DEATH_WATCH_PASS32
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITCONTACT
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYMEMBER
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
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_SENTRY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#include "engine/C3DVector.h"
#include "engine/fable_script_def_global.h"
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_AmbushTradersScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_AmbushTradersScript* pclass,
    void (NScript::CQ_AmbushTradersScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

namespace NScript {
class CQ_AmbushTradersScript::CAT_Sentry : public CEntityScriptBase {
public:
    CQ_AmbushTradersScript& ParentClass;                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                 // +0x18
    bool SentrySeenSpy;                                  // +0x1c
private:
    virtual void Main();
    virtual void Init();
};
}
void NScript::CQ_AmbushTradersScript::CAT_Sentry::Init()
{
    Game.SetWanderCentrePoint(Me, Me.GetPos());
    Game.SetWanderMinDistance(Me, 0.0f);
    Game.SetWanderMaxDistance(Me, pGlobalScriptDef->AmbushTradersSentryWanderDistance);
    Game.SetScriptingStateGroup(Me, (EScriptingStateGroups)4);
    Game.EntitySetThingAsEnemyOfThing(Me, Game.GetHero());
    Game.EntitySetThingAsEnemyOfThing(Game.GetHero(), Me);
    for (unsigned int i = 0; i < ParentClass.AllBandits.size(); ++i) {
        if (ParentClass.AllBandits[i].IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            Game.EntitySetThingAsEnemyOfThing(Me, ParentClass.AllBandits[i]);
            Game.EntitySetThingAsEnemyOfThing(ParentClass.AllBandits[i], Me);
        }
    }
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForHeroAttackOnSentry"),
            0, &ParentClass, &CQ_AmbushTradersScript::WatchForHeroAttackOnSentry, Me), CCharString(""));
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForEnemyDeath"),
            0, &ParentClass, &CQ_AmbushTradersScript::WatchForEnemyDeath, Me), CCharString(""));
    SentrySeenSpy = false;
}
