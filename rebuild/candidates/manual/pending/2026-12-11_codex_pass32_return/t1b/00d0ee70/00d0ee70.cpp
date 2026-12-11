// Leaf: ?CheckForFirstAreaMassacre@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/TRetVoid.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0, called inside the expanded speech_movie dtor
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
template<> std::vector<unsigned long>::vector(const std::allocator<unsigned long>&);
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"
template <> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();    // 0x00CDBF70: this TU calls the ctor COMDAT
template <> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::~map();   // 0x00CDBFB0: and the dtor COMDAT
#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"

void NScript::CQ_BanditCampBossBattleScript::CheckForFirstAreaMassacre()
{
    TRetVoid _Fail_Val;
    while (!Game.GetThingWithScriptName("Gate1").IsOpenDoor()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    long FirstAreaDeaths = 0;
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!Game.IsLevelLoaded("BanditCampMain")) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            while (!Game.IsLevelLoaded("BanditCampMain")) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        std::vector<unsigned long> KilledCreatures;
        if (Game.GetHero().MsgGetThingsKilled(KilledCreatures)) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            FirstAreaDeaths += KilledCreatures.size();
            KilledCreatures.clear();
        }
        std::vector<CScriptThing> followers;
        Game.GetFollowingEntityList(Game.GetHero(), followers);
        if (false) {} else for (long i = 0; i < followers.size(); i++) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (followers[i].MsgGetThingsKilled(KilledCreatures)) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                FirstAreaDeaths += KilledCreatures.size();
                KilledCreatures.clear();
            }
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        Game.GetHeroSummonedCreaturesList(followers);
        if (false) {} else for (long i = 0; i < followers.size(); i++) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (followers[i].MsgGetThingsKilled(KilledCreatures)) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                FirstAreaDeaths += KilledCreatures.size();
                KilledCreatures.clear();
            }
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        long EnemiesToKill = (long)pGlobalScriptDef->BAC_EnemiesToKillInFirstArea;
        if ((float)FirstAreaDeaths >= pGlobalScriptDef->BAC_EnemiesToKillInFirstArea) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            {
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
                Game.FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0, 255));
                Game.Pause(1.0f);
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                RunCutsceneMacro("CS_BANDITCAMP_ALARM_OUTER", mymap, 0, 0, false, true);
                Game.RemoveThing(Game.GetThingWithScriptName("Gate2Guard1"), false, true);
            }
            Gate2Open = true;
            std::vector<CScriptThing> AllBandits;
            Game.GetAllThingsWithScriptName("DefensiveGuardBandit", AllBandits);
            if (false) {} else for (long i = 0; i < AllBandits.size(); i++) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.GiveThingBestEnemyTarget(AllBandits[i], Game.GetHero());
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptThing NewLeader = Game.CreateCreature("CREATURE_BANDIT_LEADER_LEVEL2", Game.GetThingWithScriptName("DefensiveGuardLeader").GetPos(), "", false);
            Game.GiveThingBestEnemyTarget(NewLeader, Game.GetHero());
            return _Fail_Val.Return();
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
