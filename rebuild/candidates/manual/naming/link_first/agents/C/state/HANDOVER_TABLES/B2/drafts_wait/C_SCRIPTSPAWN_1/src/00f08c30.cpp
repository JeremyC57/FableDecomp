// NScript::CQ_AmbushTradersScript::CAT_ConvoyMember::Init() -- a trader convoy member: a non-trader becomes an enemy of the hero and of every living bandit in the parent's AllBandits (stopping if the script is done); a trader (CREATURE_TRADER_01) gets a green mini-map marker; then register the parent's WatchForEnemyDeath callback
// Revisit: inline-depth -- `#pragma inline_depth(0)` stands only around the constructor of CSpawnedFunc1: Fable.exe calls the copy 0x004ABE90 and the destructor
//   0x004AA840 of CScriptThing inside the constructor it expands here, and expands the copy at the call. The natural form (no pragma) and the row flags /d2inlS1..40 and
//   /d2inlT14..200 do not give the function (2026-12-27); same form as the landed 0x00F083A0 (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?Init@CAT_ConvoyMember@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F08C30, length 592 bytes.
// Callees: CScriptThing::GetDefName slot 2 (+8, 0x004AA8D0), CCharString::operator!=(const char*) @ 0x0099E960,
//          IsDone @ 0x00F35B30, CGameScriptInterface (+4) slots 70 GetHero (+0x118), 350 MiniMapAddMarker (+0x578),
//          597 EntitySetThingAsEnemyOfThing (+0x954) (ghidra_out/cgsi_slots_aligned.tsv); CScriptThing::IsAlive slot 75
//          (+0x12c); operator new @ 0x00BFEA1A (0x48), CCharString @ 0x0099EBF0 / 0x0099EAE0, operator+ @ 0x0099F570,
//          CSpawnedFuncBase ctor @ 0x00CDD450, CScriptThing copy @ 0x004ABE90 / dtor @ 0x004AA840, Add @ 0x00CB7E50.
//          Strings "CREATURE_TRADER_01" 0x012E15A4, "HUD_ORB_GREEN_SMALL" 0x012C7F50, "WatchForEnemyDeath" 0x012F8114.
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

void NScript::CQ_AmbushTradersScript::CAT_ConvoyMember::Init()
{
    CCharString defName = Me.GetDefName();
    if (defName != "CREATURE_TRADER_01") {
        if (IsActiveThreadTerminating())
            return;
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
    } else {
        if (IsActiveThreadTerminating())
            return;
        Game.MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    }
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForEnemyDeath"),
            0, &ParentClass, &CQ_AmbushTradersScript::WatchForEnemyDeath, Me), CCharString(""));
}
