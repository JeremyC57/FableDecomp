//
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0, called inside the expanded movie dtor
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"

#include "engine/CWideScreenMagicPauseEntities.h"
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"

#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRetVoid.h"

void NScript::CQ_BanditCampBossBattleScript::ProcessHostageCutscenes()
{
    TRetVoid _Fail_Val;
    @A@while (!Game->IsRegionLoaded("BanditCampCentre")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing hostage2 = Game->GetThingWithScriptName("CampHostage2");
    CScriptThing hostage = Game->GetThingWithScriptName("CampHostage");
    @B@for (;;) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Game->IsRegionLoaded("BanditCampCentre")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (hostage2.MsgIsKilledBy("") || hostage.MsgIsKilledBy("")) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                HostageKilled = true;
            }
        }
        if (HostagesRescued) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Gate3Open) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->GiveHeroMorality(pGlobalScriptDef->BAC_HostageMoralityGain);
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_host1;
            CScriptGameResourceObjectScriptedThingBase seh_host2;
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage2, seh_host1, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage, seh_host2, (EScriptAIPriority)4);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = seh_hero;
            cast["HOST1"] = seh_host1;
            cast["HOST2"] = seh_host2;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            Game->RemoveThing(Game->GetThingWithScriptName("Gate3Guard"), false, true);
            Gate3Open = true;
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->GiveHeroMorality(pGlobalScriptDef->BAC_HostageMoralityGain);
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_host1;
            CScriptGameResourceObjectScriptedThingBase seh_host2;
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage2, seh_host1, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage, seh_host2, (EScriptAIPriority)4);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = seh_hero;
            cast["HOST1"] = seh_host1;
            cast["HOST2"] = seh_host2;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            Game->RemoveThing(Game->GetThingWithScriptName("Gate3Guard"), false, true);
            Gate3Open = true;
            }
            return _Fail_Val.Return();
        }
        if (HostageKilled) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (hostage2.IsAlive() || hostage.IsAlive()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->GiveHeroMorality(pGlobalScriptDef->BAC_SingleHostageMoralityLoss);
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->GiveHeroMorality(pGlobalScriptDef->BAC_DoubleHostageMoralityLoss);
            }
            if (!Gate3Open) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                {
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game->StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    CScriptGameResourceObjectScriptedThingBase seh_hero;
                    Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
                    Game->FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0, 255));
                    Game->Pause(1.0f);
                    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                    RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEKILL", mymap, 0, 0, false, true);
                    Game->RemoveThing(Game->GetThingWithScriptName("Gate3Guard"), false, true);
                }
                std::vector<CScriptThing> AllBandits;
                Game->GetAllThingsWithScriptName("DefensiveGuardBandit", AllBandits);
                unsigned long i = 0;
                @C@while (i < AllBandits.size()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    Game->GiveThingBestEnemyTarget(AllBandits[i], Game->GetHero());
                    i++;
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptThing NewLeader = Game->CreateCreature("CREATURE_BANDIT_LEADER_LEVEL2", Game->GetThingWithScriptName("DefensiveGuardLeader").GetPos(), "", false);
                Game->GiveThingBestEnemyTarget(NewLeader, Game->GetHero());
            }
            Gate3Open = true;
            return _Fail_Val.Return();
        }
        Game->NewScriptFrame();
    }
}
