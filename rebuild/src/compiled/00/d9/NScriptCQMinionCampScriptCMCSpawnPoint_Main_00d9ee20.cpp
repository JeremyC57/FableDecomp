// NScript::CQ_MinionCampScript::CMC_SpawnPoint::Main() -- the spawn point: in the third stage it makes a minion whenever the script picks it
// Leaf: ?Main@CMC_SpawnPoint@CQ_MinionCampScript@NScript@@EAEXXZ
// Name: slot 1 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_MinionCampScript.h (C_SCRIPTNAMES_1).
//   stage is 3, every frame while the stage stays 3, when the parent picks this point to spawn, create a dread-wing (2 in 3)
//   or a war-dog minion at the point (script name "MC_Minion"), attach it to the active quest and clear ShouldSpawn
// Retail: Fable.exe @ 0x00D9EE20, 592 bytes (+ int3 padding), plain `ret`.
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840), SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, the parent's spawn-point test 0x00D9F070 (descriptive; ShouldSpawn and
//   SpawnPointToSpawn), rand 0x00BFEB16, CCharString 0x0099EBF0 / 0x0099EAE0; GameCalls slots 7 NewScriptFrame, 91
//   CreateCreature, 465 EntityAttachToScript, 655 GetActiveQuestName; CScriptThing slot 6 GetPos (+0x18). Strings
//   "MC_Minion" 0x012D6CD8, "CREATURE_MINION_CAMP_MINION_DREADWINGS" 0x012D6D84, "..._WARDOG" 0x012D6D60.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60 (GameCalls interface copied from it).
//   CQ_MinionCampScript (Ego_r.pdb 208 bytes): retail = PDB - 0x14 with 4-byte STLport lists, so MinionsSummoned +0x4b,
//   CurrentStage +0x74, ShouldSpawn +0x98 (PDB +0xbc).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_MINIONSPAWN
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include <stdlib.h>
#include "engine/CQ_MinionCampScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& t) : Thing(t) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

void NScript::CQ_MinionCampScript::CMC_SpawnPoint::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    while (!(ParentClass.MinionsSummoned && ParentClass.CurrentStage == 3)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    while (ParentClass.CurrentStage == 3) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        if (ParentClass.ShouldSpawnPointSpawn(Me)) {
            if (IsActiveThreadTerminating()) return;
            if (rand() % 3 != 0) {
                if (IsActiveThreadTerminating()) return;
                CScriptThing minion = Game->CreateCreature("CREATURE_MINION_CAMP_MINION_DREADWINGS", Me.GetPos(), "MC_Minion", true);
                Game->EntityAttachToScript(minion, Game->GetActiveQuestName());
            } else {
                if (IsActiveThreadTerminating()) return;
                CScriptThing minion = Game->CreateCreature("CREATURE_MINION_CAMP_MINION_WARDOG", Me.GetPos(), "MC_Minion", true);
                Game->EntityAttachToScript(minion, Game->GetActiveQuestName());
            }
            ParentClass.ShouldSpawn = false;
        }
    }
    if (IsActiveThreadTerminating()) return;
}
