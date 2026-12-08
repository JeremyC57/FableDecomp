// NScript::CQ_DragonBossFightScript::RunEnemySpawning() -- collect the minion and summoner spawn points, reset the summoner fly-by count
//   and both spawning flags, then every script frame until the dragon is dead spawn minions / summoners whenever their spawning is
//   enabled and their delay timer has run down to zero
// Leaf: ?RunEnemySpawning@CQ_DragonBossFightScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D26BA0, 286 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?RunEnemySpawning@CQ_DragonBossFightScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   engine/CQ_DragonBossFightScript.h already declares it.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("DBMinionSpawn" 0x012CB9E4, "DBSummonerSpawn"
//   0x012CB9D4); CQ_DragonBossFightScript::SpawnMinions 0x00D26CC0 / SpawnSummoners 0x00D26E60 (landed);
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; pDSTGame 0x0143E8F8 GetTimer (slot 90, the inline CTimer::GetTime);
//   CGameScriptInterface NewScriptFrame (slot 7), GetAllThingsWithScriptName (slot 75) through Game +0x40.
// Layout (engine/CQ_DragonBossFightScript.h): DragonState +0x48 (DS_DEAD = 4), MinionSpawnPoints +0x4c, SummonerSpawnPoints +0x58,
//   NumFlyBysBetweenSummonerSpawns +0x78, NumFlyBysSinceLastSummonerSpawn +0x7c, MinionSpawningEnabled +0x80,
//   SummonerSpawningEnabled +0x81, MinionSpawnDelay +0x90, SummonerSpawnDelay +0x94.
// Model: FABLE_RETAIL_DRAGON_ORIGINAL_TYPES for the Ego_r.pdb EDragonState enumerators.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DRAGON_ORIGINAL_TYPES
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_DragonBossFightScript.h"
#include "engine/CGameScriptInterface.h"

extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
// Retail expands the timer reads at this row's sites: defined inline after the include (engine/CTimer.h contract).
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline bool CTimer::operator==(long seconds) const { return GetTime() == seconds; }

void NScript::CQ_DragonBossFightScript::RunEnemySpawning()
{
    Game->GetAllThingsWithScriptName("DBMinionSpawn", MinionSpawnPoints);
    Game->GetAllThingsWithScriptName("DBSummonerSpawn", SummonerSpawnPoints);
    MinionSpawningEnabled = false;
    SummonerSpawningEnabled = false;
    NumFlyBysSinceLastSummonerSpawn = NumFlyBysBetweenSummonerSpawns - 1;
    while (DragonState != DS_DEAD) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (MinionSpawningEnabled && MinionSpawnDelay == 0) {
            if (IsActiveThreadTerminating())
                return;
            SpawnMinions();
            MinionSpawningEnabled = false;
        }
        if (SummonerSpawningEnabled && SummonerSpawnDelay == 0) {
            if (IsActiveThreadTerminating())
                return;
            SpawnSummoners();
            SummonerSpawningEnabled = false;
        }
    }
    if (IsActiveThreadTerminating())
        return;
}