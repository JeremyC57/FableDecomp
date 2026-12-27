// NScript::CQ_AmbushTradersScript::CAT_Phase1Archer::Init() -- make the archer and the hero enemies of each other, then every living bandit in the
// Revisit: inline-depth -- `#pragma inline_depth(0)` stands only around the constructor of CSpawnedFunc1: Fable.exe calls the copy 0x004ABE90 and the destructor
//   0x004AA840 of CScriptThing inside the constructor it expands here, and expands the copy at the call. The natural form (no pragma) and the row flags /d2inlS1..40 and
//   /d2inlT14..200 do not give the function (2026-12-27); same form as the landed 0x00F083A0 (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?Init@CAT_Phase1Archer@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F08A30, length 507 bytes.
// Callees: CGameScriptInterface (+4) virtual slots 70 GetHero (+0x118), 597 EntitySetThingAsEnemyOfThing (+0x954),
//          637 EntitySetAsAwareOfThing (+0x9f4) (names from ghidra_out/cgsi_slots_aligned.tsv); CScriptThing::IsAlive
//          slot 75 (+0x12c, 0x004AB130); IsDone @ 0x00F35B30 (manifest "CCreatureAction_TrollWhackGroundBase::
//          Initialise" is wrong); operator new @ 0x00BFEA1A (0x48), CCharString @ 0x0099EBF0 / 0x0099EAE0,
//          operator+ @ 0x0099F570, CSpawnedFuncBase ctor @ 0x00CDD450, CScriptThing copy @ 0x004ABE90 / dtor
//          @ 0x004AA840, CQ_AmbushTradersScript::Add @ 0x00CB7E50. Strings "ParentClass." 0x012C9934,
//          "WatchForEnemyDeath" 0x012F8114, "" 0x0122D70E. Spawned-func vtable 0x012F7EBC, callback 0x00F08590.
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

void NScript::CQ_AmbushTradersScript::CAT_Phase1Archer::Init()
{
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
    Game.EntitySetAsAwareOfThing(Me, Game.GetHero());
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForEnemyDeath"),
            0, &ParentClass, &CQ_AmbushTradersScript::WatchForEnemyDeath, Me), CCharString(""));
}
