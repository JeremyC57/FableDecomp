// NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges() -- while the bandit-camp path entrance is loaded, play the gate-walk cut-scene
// the first time the hero comes within 5 m of the open gate; once the region unloads: reaching BanditCampPath1 hands over to the bandit-camp
// quests (rumour removed, quest card, V_BanditCampPath / Q_BanditCampHoldingScript activated, this quest deactivated, music released), anything
// else releases the music and waits for the entrance region to come back, then restores the null music override.
// Leaf: ?WatchForLevelChanges@CQ_OakValeBanditRaidScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DC0FF0, 1915 bytes, plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940,
//   IsDistanceBetweenThingsUnder 0x00CBE2FF, RunCutsceneMacro 0x00CBFB7D, CBaseObject() 0x0099A380 / operator= 0x0099A3B0 / ~CBaseObject
//   0x0099A430, CScriptGameResourceObjectScriptedThingBase::IsValid 0x00CD23B9 / Release 0x00CD2770, the cast map's operator[] 0x00CD3D2E and
//   _M_erase 0x00CD344A (header node malloc 0x00BFEA0E / free 0x00BFEA14), CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer
//   0x006E7AB0 (out of line), ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC; through the interface (+0x40) NewScriptFrame (7),
//   StartScriptingEntity (8), IsRegionLoaded (12), GetHero (70), GetThingWithScriptName (72), ActivateQuest (276), DeactivateQuestLater (281),
//   SetQuestCardObjective (296), StartMovieSequence (370), PauseAllNonScriptedEntities (379), EntityTeleportToThing (472), GetActiveQuestName
//   (655), OverrideMusic (696), StopOverrideMusic (697), RemoveRumourCategory (719).
// Layout: interface pointer +0x40, GateClosed +0x4A (engine/CQ_OakValeBanditRaidScript.h).
// Shape: the generated-script form of the landed siblings (0x00DC08C0 WatchForGateTimer: TRetVoid _Fail_Val, `return _Fail_Val.Return();`)
//   and the cut-scene block of the landed 0x00D6D670 (cast map, movie object, the cached interface pointer around RunCutsceneMacro).
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY   // retail calls the cast map's operator[] COMDAT 0x00CD3D2E (124 landed includers)
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "stlport/fable_map.h"
#include "engine/TRetVoid.h"
#include "engine/CQ_OakValeBanditRaidScript.h"
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2,
                         SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
inline CScriptThing::~CScriptThing() { }
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name, std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>& cast,
                                     std::map<CCharString, bool>* flags, std::map<CCharString, CCharString>* args, bool a5, bool a6);   // 0x00CBFB7D

void NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges()
{
    TRetVoid _Fail_Val;
    bool GateWalkPlayed = false;
    for (; !false; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        while (Game->IsRegionLoaded("BanditCampPathEntrance")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (IsDistanceBetweenThingsUnder(Game->GetHero(), Game->GetThingWithScriptName("OakValeBanditRaidGate"), 5.0f) && !GateClosed && !GateWalkPlayed) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                if (seh_hero.IsValid()) seh_hero.Release();
                while (!Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
                cast["HERO"] = seh_hero;
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CGameScriptInterfaceBase* game = Game;
                game->PauseAllNonScriptedEntities(true);
                RunCutsceneMacro("CS_BANDITRAID_GATEWALK", cast, 0, 0, false, true);
                GateWalkPlayed = true;
                Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("BanditCampPath2HSP"), false);
                game->PauseAllNonScriptedEntities(false);
            }
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Game->IsRegionLoaded("BanditCampPath1")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->RemoveRumourCategory("OAKVALE_BANDITRAID");
            Game->SetQuestCardObjective("Q_BanditCamp", "TEXT_QUEST_BANDIT_CAMP_OBJECTIVE_04", "", "OakBay");
            Game->ActivateQuest("V_BanditCampPath");
            Game->ActivateQuest("Q_BanditCampHoldingScript");
            Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
            Game->StopOverrideMusic(false);
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->StopOverrideMusic(false);
            while (!Game->IsRegionLoaded("BanditCampPathEntrance")) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->OverrideMusic((EMusicSetType)1, false, false);
        }
    }
}
