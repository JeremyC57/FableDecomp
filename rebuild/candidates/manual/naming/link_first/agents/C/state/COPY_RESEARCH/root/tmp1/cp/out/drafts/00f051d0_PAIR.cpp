// NScript::CQ_AmbushTradersScript::CAT_Phase3Guard::Main() -- Arena phase-3 guard: alive filter on Me, wander round its own position (min 0, max from the script def), state group 4; find "AT_ConvoySpy" and ally it with every live guard of the parent, make it and the hero enemies of Me, mark Me on the minimap, wait for the phase to end, then take scripted control, walk to the nearest REGION_EXIT_POINT and fade out
// Leaf: ?Main@CAT_Phase3Guard@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Inline-budget: FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY (engine/CIsThingAlive.h: the constructor is __forceinline, written under inline_depth(0)) -- Fable.exe calls the
//   CScriptThing copy 0x004ABE90 at 0x00F051E9 inside the expanded CIsThingAlive constructor and expands the same copy at the by-value arguments. VC7.1 expands both: its
//   inliner gives the nested copy 28 against a limit of 74. The flag was tried first: /d2inlT and /d2inlS, 202 values, with and without __forceinline, none equal.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F051D0, 1224 bytes; class table 0x012F7E68, slot 1.
// Callees: CScriptThing copy 0x004ABE90 and destructor 0x004AA840, ~CIsThingAlive 0x00E241B0, SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, the scripted-thing
//   handle's CBaseObject constructor 0x0099A380, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToPosition 0x007E72F0 and destructor 0x007E74D0, CCharString 0x0099EBF0 / 0x0099EAE0,
//   IsDistanceBetweenThingsUnder 0x00CBE2FF, FadeOutAndKillEntity 0x00CBE716.
// Data: "AT_ConvoySpy" 0x012F7CE8, "HUD_ORB_RED_SMALL" 0x012D4BF0, "REGION_EXIT_POINT" 0x012CA510, CScriptThing::NullCoord 0x0143E8E0.
// Layout: engine/CQ_AmbushTradersScript.h; QuestFailed +0x48, QuestFinished +0x49, AllBandits +0xa8 (HEAD had it as a guard vector of its own).
// Shape: the text of the debug build (FableWin.exe 0x0363CF00): the loop over the bandits has the constant test of the old Visual C++ macro for the scope of loop variables,
//   the other loops have none. `return _Fail_Val.Return();` writes no code.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#include "engine/TRetVoid.h"
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
inline CScriptThing::~CScriptThing() { }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
class NScript::CQ_AmbushTradersScript::CAT_Phase3Guard : public CEntityScriptBase {
protected:
    CQ_AmbushTradersScript& ParentClass;                // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const NScript::CIsThingAlive& other) { return new NScript::CIsThingAlive(other); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CQ_AmbushTradersScript::CAT_Phase3Guard::Main()
{
    TRetVoid _Fail_Val;
    {
        CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase sehMe;
    Game->SetWanderCentrePoint(Me, Me.GetPos());
    Game->SetWanderMinDistance(Me, 0.0f);
    Game->SetWanderMaxDistance(Me, pGlobalScriptDef->AmbushTradersPhase2GuardWanderDistance);
    Game->SetScriptingStateGroup(Me, (EScriptingStateGroups)4);
    CScriptThing spy = Game->GetThingWithScriptName("AT_ConvoySpy");
    if (false) { } else for (long idx = 0; idx < ParentClass.AllBandits.size(); ++idx) {
        if (ParentClass.AllBandits[idx].IsAlive() && spy.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->EntitySetThingAsAllyOfThing(spy, ParentClass.AllBandits[idx]);
            Game->EntitySetThingAsAllyOfThing(ParentClass.AllBandits[idx], spy);
        }
    }
    if (spy.IsAlive()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->EntitySetThingAsEnemyOfThing(Me, spy);
        Game->EntitySetThingAsEnemyOfThing(spy, Me);
    }
    Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
    Game->EntitySetThingAsEnemyOfThing(Game->GetHero(), Me);
    Game->MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");
    while (!(ParentClass.QuestFailed || ParentClass.QuestFinished)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (sehMe.IsValid()) sehMe.Release();
    while (!Game->StartScriptingEntity(Me, sehMe, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing Exit = Game->GetNearestWithDefName(Me, "REGION_EXIT_POINT");
    if (Exit.IsAlive()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (sehMe.IsValid()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            sehMe.MoveToPosition(Exit.GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
        }
        while (!IsDistanceBetweenThingsUnder(Me, Exit, 2.0f)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        FadeOutAndKillEntity(Me, 1.0f, true, true);
    }
    while (true) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CQ_AmbushTradersScript::CAT_Phase3Guard& other) { return new NScript::CQ_AmbushTradersScript::CAT_Phase3Guard(other); }
}
