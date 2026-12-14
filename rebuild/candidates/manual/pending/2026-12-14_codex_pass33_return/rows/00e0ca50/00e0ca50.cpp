#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
// Leaf: ?Main@CUndeadRisingFirefly@CQ_UndeadRisingScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Inline-budget: depth zero inside the first spawn assignment keeps its call.
// Both later assignments expand. A threshold alone expands the wrong destructors.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_UNDEAD_RISING_FIREFLY_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#include "engine/C3DVector.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_UndeadRisingScript.h"
#include "engine/CTimer.h"
// Both original public tables list ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A; retail 0143E8F8.
extern CGameScriptInterfaceBase* pDSTGame;

inline CScriptThing::~CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
// Inline-budget: both timer assignments expand into the original interface SetTimer slot.
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }

namespace {
FABLE_FORCEINLINE void AssignSpawn(CScriptThing& creature, const CScriptThing& spawned)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    creature = spawned;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
}

void NScript::CQ_UndeadRisingScript::CUndeadRisingFirefly::Main()
{
    TRetVoid _Fail_Val;
    while (ParentClass.quest_status != CQ_UndeadRisingScript::GRUNT_BATTLE) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CScriptThing grave = Game.GetRandomThingWithScriptName("UndeadRisingGrave");
    CScriptThing creature;
    CTimer SpawnTimer;
    SpawnTimer = 0;
    if (ParentClass.quest_status == CQ_UndeadRisingScript::GRUNT_BATTLE) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        AssignSpawn(creature, Game.CreateCreature("CREATURE_OK_UNDEAD_SOLDIER_SWORD",
            grave.GetPos(), "UndeadRisingZombieAttacker", false));
        Game.EntitySetCutsceneBehaviour(creature, CUTSCENE_BEHAVIOUR_NOT_PAUSED);
        while (creature.IsAlive()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        SpawnTimer = 7;
    }
    while (ParentClass.quest_status == CQ_UndeadRisingScript::GRUNT_BATTLE) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        grave = Game.GetRandomThingWithScriptName("UndeadRisingGrave");
        while (SpawnTimer.GetTime() > 0) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (ParentClass.quest_status == CQ_UndeadRisingScript::GRUNT_BATTLE) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            creature = Game.CreateCreature("CREATURE_OK_UNDEAD_SOLDIER_SWORD", grave.GetPos(), "UndeadRisingZombieAttacker", false);
            Game.EntitySetCutsceneBehaviour(creature, CUTSCENE_BEHAVIOUR_NOT_PAUSED);
            while (creature.IsAlive()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            SpawnTimer = 7;
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
}
