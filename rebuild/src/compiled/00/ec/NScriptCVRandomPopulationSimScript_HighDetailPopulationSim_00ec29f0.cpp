// NScript::CV_RandomPopulationSimScript::HighDetailPopulationSim() -- while the high-detail sim is active: on entering a region with
// "RandomPopulationExit" and "RandomPopulationSpawn" markers (and creature generation enabled there), spawn the region's villager /
// guard / bandit population at random spawn markers, then until the region unloads top the population up at random exits, one
// creature every 9 timer ticks (villagers first, then guards, then bandits)
// Leaf: ?HighDetailPopulationSim@CV_RandomPopulationSimScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EC29F0, 1849 bytes, plain `ret` (two epilogues).
// Identity: Ego_r.pdb 0x00F32510 + FableWin.pdb 0x03A82200 ?HighDetailPopulationSim@CV_RandomPopulationSimScript@NScript@@QAEXXZ.
// Model: the landed siblings ChooseRandomBanditFromDefs 0x00EC32F0 / GetCurrentPopulationLevel 0x00EC3270 (shared header), CTimer inline
//   members as the landed CHobbeSpawn::Main 0x00D91E00.
// Callees: CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, IsActiveThreadTerminating 0x00CB7940,
//   GetCurrentPopulationLevel 0x00EC3270, ChooseRandomVillagerFromDefs 0x00EC3130 / Guard 0x00EC3230 / Bandit 0x00EC32F0, rand 0x00BFEB16,
//   ~CScriptThing 0x004AA840, ~vector<CScriptThing> 0x008AC970, ~CTimer 0x00CD4470 (ctor, GetTime and operator= expanded through
//   pDSTGame 0x0143E8F8 slots 87 / 90 / 89). Game (+0x40) slots: NewScriptFrame 7, GetRegionName 15, MsgOnRegionUnloaded 23,
//   GetAllThingsWithScriptName 75, CreateCreatureNearby 92, IsCreatureGenerationEnabledForRegion 561; CScriptThing::GetPos slot 6.
// Frame: ~CTimer is a visible `__declspec(noinline) inline` body (GOTCHAS 2026-11-24, as landed 0x00E11670): VC7.1 then knows the
//   timer does not escape, keeps TimerIndex in ebp and homes it above the two vectors, and still calls the dtor (its COMDAT is EQ
//   0x00CD4470); declared-only it is homed at +0x14 and reloaded (1851 v 1849). ~vector<CScriptThing> is called at every exit
//   (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE, the 0x008AC970 COMDAT); expanded it is 2530 B.
//   The ctor, operator= and GetTime are plain `inline` (FABLE_FORCEINLINE on operator= / GetTime gives the same 1849 bytes; dropped).
// Strings: "RandomPopulationExit", "RandomPopulationSpawn", "RandomPopulationVillager", "RandomPopulationGuard", "RandomPopulationBandit".
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_BANDITDEFS
#define FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_HIGHDETAIL
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CV_RandomPopulationSimScript.h"
#include "engine/CTimer.h"
#include <stdlib.h>
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
__declspec(noinline) inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }

void NScript::CV_RandomPopulationSimScript::HighDetailPopulationSim()
{
    CCharString region_name;
    while (!IsActiveThreadTerminating()) {
        while (!HighDetailSimulationActive) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
        std::vector<CScriptThing> exits;
        std::vector<CScriptThing> spawns;
        Game->GetAllThingsWithScriptName("RandomPopulationExit", exits);
        Game->GetAllThingsWithScriptName("RandomPopulationSpawn", spawns);
        if (exits.size() != 0 && spawns.size() != 0 && Game->IsCreatureGenerationEnabledForRegion(Game->GetRegionName())) {
            if (IsActiveThreadTerminating())
                return;
            for (long i = 0; i < GetCurrentPopulationLevel(PT_VILLAGERS); ++i) {
                if (IsActiveThreadTerminating())
                    return;
                Game->CreateCreatureNearby(ChooseRandomVillagerFromDefs(), spawns[rand() % spawns.size()].GetPos(), 3.0f, "RandomPopulationVillager", false);
            }
            if (IsActiveThreadTerminating())
                return;
            for (long i = 0; i < GetCurrentPopulationLevel(PT_GUARDS); ++i) {
                if (IsActiveThreadTerminating())
                    return;
                Game->CreateCreatureNearby(ChooseRandomGuardFromDefs(), spawns[rand() % spawns.size()].GetPos(), 3.0f, "RandomPopulationGuard", false);
            }
            if (IsActiveThreadTerminating())
                return;
            for (long i = 0; i < GetCurrentPopulationLevel(PT_BANDITS); ++i) {
                if (IsActiveThreadTerminating())
                    return;
                Game->CreateCreatureNearby(ChooseRandomBanditFromDefs(), spawns[rand() % spawns.size()].GetPos(), 3.0f, "RandomPopulationBandit", false);
            }
            if (IsActiveThreadTerminating())
                return;
        }
        while (Game->MsgOnRegionUnloaded(region_name)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        CTimer spawn_timer;
        while (!Game->MsgOnRegionUnloaded(region_name)) {
            if (IsActiveThreadTerminating())
                return;
            if (spawn_timer.GetTime() == 0 && Game->IsCreatureGenerationEnabledForRegion(Game->GetRegionName())) {
                if (IsActiveThreadTerminating())
                    return;
                spawn_timer = 9;
                if (CreaturesAlive[PT_VILLAGERS] < GetCurrentPopulationLevel(PT_VILLAGERS)) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->CreateCreatureNearby(ChooseRandomVillagerFromDefs(), exits[rand() % exits.size()].GetPos(), 3.0f, "RandomPopulationVillager", false);
                } else if (CreaturesAlive[PT_GUARDS] < GetCurrentPopulationLevel(PT_GUARDS)) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->CreateCreatureNearby(ChooseRandomGuardFromDefs(), exits[rand() % exits.size()].GetPos(), 3.0f, "RandomPopulationGuard", false);
                } else if (CreaturesAlive[PT_BANDITS] < GetCurrentPopulationLevel(PT_BANDITS)) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->CreateCreatureNearby(ChooseRandomBanditFromDefs(), exits[rand() % exits.size()].GetPos(), 3.0f, "RandomPopulationBandit", false);
                }
            }
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        }
        Game->NewScriptFrame();
    }
}