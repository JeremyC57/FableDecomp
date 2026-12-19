// NScript::CQ_BanditCampBossBattleScript::ProcessHostageCutscenes() -- the bandit-camp hostage thread: wait for BanditCampCentre, then each script frame watch the two hostages (CampHostage2 / CampHostage); a kill flags HostageKilled; once HostagesRescued play the rescue cutscene (CS_BANDITCAMP_HOSTAGEFREE, or _NOTOPEN while Gate3 is shut) with the morality gain, remove Gate3Guard and open Gate3; once a hostage is killed apply the single / double morality loss and, if Gate3 is still shut, play CS_BANDITCAMP_HOSTAGEKILL, set every DefensiveGuardBandit on the hero and spawn a level-2 bandit leader
// Inline-budget: `#pragma inline_depth(0)` around the cancellation returns and the scripted-handle / RemoveThing / CreateCreature statements keeps retail's out-of-line cleanup, second-handle and cast-setup calls; /Og- with `#pragma optimize("g",on)` and /d2vol9 keep the three movie scopes' counted release (0x006E7AB0 / 0x006E7B80) out of line, as in the landed 0x00E19560 SpawnBalverines
// Leaf: ?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D0FE80, 2921 bytes, thiscall. Identity: Ego_r.pdb 0x00D14720 / FableWin.pdb 0x0368C0E0 /
//   Ego_d.pdb (q_banditcampbossbattle.hpp lines 414-559) ?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ.
// Source: Codex pass 33 selected candidate (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/owner-checks/bandit-gates63/
//   00d0fe80), regraded RELOCATION_MATCH with its standalone test (26 cases, linked with the row object) on origin/FullDecomp; local
//   names from the FableWin / Ego_d donors (speech_movie's one-member SpeechMovie scope is inferred from the cleanup order).
// Callees (retail, all landed rows): CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0; CScriptBase::IsActiveThreadTerminating 0x00CB7940;
//   operator delete 0x00BFE9BC; CBaseClass 0x0099A2E0; CScriptGameResourceObjectScriptedThingBase 0x007E72A0 / 0x007E74D0; the
//   CCharString -> scripted-handle map (_Rb_tree 0x00CDBF70, operator[] 0x00CD3D2E, erase 0x00CDBFB0); CBaseObject 0x0099A3B0 / 0x0099A380 /
//   0x0099A430; CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::operator= 0x008AB1E0; RunCutsceneMacro 0x00CBFB7D;
//   CScriptThing 0x004AA840; the movie handle's counted release 0x006E7AB0; CScriptThing::IsAlive 0x004AB130; vector<CScriptThing> 0x008AC970.
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#ifdef _MSC_VER
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "fable_assert.h"
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
// FableWin 0368C0E0 and Ego_d q_banditcampbossbattle.hpp lines 414-559.
// The nested SpeechMovie ownership is inferred from the cleanup order.
// The original editor names speech_movie directly. The single-member scope
// preserves its lifetime and the complete virtual deleting destructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptThing;
template<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer()
{
    if (Info && !--Info->RefCount) {
        Info->DeleteFunc(Info->Data);
        delete Info;
    }
    Data = 0;
    Info = 0;
}

#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"

#include "engine/CWideScreenMagicPauseEntities.h"
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"

#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRetVoid.h"

#include "engine/CQ_BanditCampBossBattleScript.h"

void NScript::CQ_BanditCampBossBattleScript::ProcessHostageCutscenes()
{
    TRetVoid _Fail_Val;
    bool HostageDeathScenePlayed = false;
    while (!Game.IsRegionLoaded("BanditCampCentre")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing Hostage1 = Game.GetThingWithScriptName("CampHostage2");
    CScriptThing Hostage2 = Game.GetThingWithScriptName("CampHostage");
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Game.IsRegionLoaded("BanditCampCentre")) {
            if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            if (Hostage1.MsgIsKilledBy("") || Hostage2.MsgIsKilledBy("")) {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                HostageKilled = true;
            }
        }
        if (HostagesRescued) {
            if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            if (Gate3Open) {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                {
                    Game.GiveHeroMorality(pGlobalScriptDef->BAC_HostageMoralityGain);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    CScriptGameResourceObjectScriptedThingBase seh_hero;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage1;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage2;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage1, seh_hostage1, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage2, seh_hostage2, SCRIPT_AI_PRIORITY_HIGHEST);
                    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["HERO"] = seh_hero;
                    mymap["HOST1"] = seh_hostage1;
                    mymap["HOST2"] = seh_hostage2;
                    {
                        struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
                        Game.StartMovieSequence("", speech.movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        Game.FixMovieSequenceCamera(true);
                        RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN", mymap, 0, 0, false, true);
                        Game.FixMovieSequenceCamera(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        Game.RemoveThing(Game.GetThingWithScriptName("Gate3Guard"), false, true);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        Gate3Open = true;
                    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }
            } else {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                {
                    Game.GiveHeroMorality(pGlobalScriptDef->BAC_HostageMoralityGain);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    CScriptGameResourceObjectScriptedThingBase seh_hero;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage1;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage2;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage1, seh_hostage1, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage2, seh_hostage2, SCRIPT_AI_PRIORITY_HIGHEST);
                    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["HERO"] = seh_hero;
                    mymap["HOST1"] = seh_hostage1;
                    mymap["HOST2"] = seh_hostage2;
                    {
                        struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
                        Game.StartMovieSequence("", speech.movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        Game.FixMovieSequenceCamera(true);
                        RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE", mymap, 0, 0, false, true);
                        Game.FixMovieSequenceCamera(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        Game.RemoveThing(Game.GetThingWithScriptName("Gate3Guard"), false, true);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        Gate3Open = true;
                    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }
            }
        } else if (HostageKilled) {
            if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            if (Hostage1.IsAlive() || Hostage2.IsAlive()) {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.GiveHeroMorality(pGlobalScriptDef->BAC_SingleHostageMoralityLoss);
            } else {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.GiveHeroMorality(pGlobalScriptDef->BAC_DoubleHostageMoralityLoss);
            }
            if (!Gate3Open && !HostageDeathScenePlayed) {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                {
                    HostageDeathScenePlayed = true;
                    {
                        struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
                        Game.StartMovieSequence("", speech.movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        {
                            CScriptGameResourceObjectScriptedThingBase seh_hero;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                            Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                            Game.FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0));
                            Game.Pause(1.0f);
                            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                            RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEKILL", mymap, 0, 0, false, true);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            Game.RemoveThing(Game.GetThingWithScriptName("Gate3Guard"), false, true);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    std::vector<CScriptThing> AllBandits;
                    Game.GetAllThingsWithScriptName("DefensiveGuardBandit", AllBandits);
                    // FableWin 0368D147 emits the same constant guard as the outer script loop.
                    if (false) {} else for (long i = 0; i < AllBandits.size(); i++) {
                        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        Game.GiveThingBestEnemyTarget(AllBandits[i], Game.GetHero());
                    }
                    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    CScriptThing NewLeader = Game.CreateCreature("CREATURE_BANDIT_LEADER_LEVEL2", Game.GetThingWithScriptName("DefensiveGuardLeader").GetPos(), "", false);
                    Game.GiveThingBestEnemyTarget(NewLeader, Game.GetHero());
                }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
            Gate3Open = true;
            goto done;
        }
    }
    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
done:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
