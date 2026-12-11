// Leaf: ?Main@CMinionSpawnAdv@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// FableWin Main +0x15c and +0x4fd retain the generated false branch before each for loop.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MINION_SPAWN_ADV_PASS32
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_MinionClifftopChaseScript.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_def_global.h"
#include "engine/C3DVector.h"

#include "engine/TRetVoid.h"
void NScript::CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main()
{
    TRetVoid _Fail_Val;
    while (!(IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 4.0f) && ParentClass.MinionCount < pGlobalScriptDef->MCC_MinionCounter)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    std::vector<CScriptThing> SpawnPoints;
    Game.GetAllThingsWithScriptName("MinionHere", SpawnPoints);
    if (false) {} else for (long i = 0; i < SpawnPoints.size(); ++i) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (SpawnPoints[i].GetDataString() == Me.GetDataString() && ParentClass.MinionCount < pGlobalScriptDef->MCC_MinionCounter) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.CreateEffect("SUMMON_CREATURE_SUMMON_EVIL", SpawnPoints[i].GetPos(), "", 0.0f, false, false);
            Game.Pause(0.1f);
            Game.CreateCreature("CREATURE_MINION_WARDOG", SpawnPoints[i].GetPos(), "MinionEscort", true);
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    SpawnPoints.clear();
    Game.GetAllThingsWithScriptName("MinionSummonerHere", SpawnPoints);
    if (false) {} else for (long i = 0; i < SpawnPoints.size(); ++i) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (SpawnPoints[i].GetDataString() == Me.GetDataString() && ParentClass.MinionCount < pGlobalScriptDef->MCC_MinionCounter) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.CreateEffect("SUMMON_CREATURE_SUMMON_EVIL", SpawnPoints[i].GetPos(), "", 0.0f, false, false);
            Game.Pause(0.1f);
            Game.CreateCreature("CREATURE_MINION_DREADWINGS", SpawnPoints[i].GetPos(), "MinionEscort", true);
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    Game.RemoveThing(Me, false, true);
}
