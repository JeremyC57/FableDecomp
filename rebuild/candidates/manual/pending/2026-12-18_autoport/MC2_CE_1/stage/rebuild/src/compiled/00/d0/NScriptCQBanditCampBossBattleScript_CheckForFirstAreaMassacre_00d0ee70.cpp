// NScript::CQ_BanditCampBossBattleScript::CheckForFirstAreaMassacre() -- the bandit camp first-area watcher: wait for Gate1 to open, then each script frame (BanditCampMain loaded) add up the creatures killed by the hero, the hero's followers and summoned creatures; once BAC_EnemiesToKillInFirstArea is reached play CS_BANDITCAMP_ALARM_OUTER, remove Gate2Guard1, open Gate2, set every DefensiveGuardBandit on the hero and spawn a level-2 bandit leader at DefensiveGuardLeader
// Inline-budget: the watcher uses the public vector destructor at two early exits. The other paths release unsigned storage in the watcher. Separate cancellation in the AllBandits loop preserves the final release. The CScriptThing list is disposed before KilledCreatures on each exit. /Og- with `#pragma optimize("g",on)` and /d2vol9 keep the movie scope's counted release (0x006E7AB0) out of line, as in the landed 0x00E19560
// Leaf: ?CheckForFirstAreaMassacre@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D0EE70, 1989 bytes, thiscall. Identity: Ego_r.pdb 0x00D134F0 / FableWin.pdb 0x03689A60 / Ego_d.pdb (locals
//   KilledCreatures, followers, AllBandits, NewLeader, seh_hero, speech_movie, PauseMyEntitiesPlease, mymap).
// Source: Codex pass 33 selected candidate (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/owner-checks/bandit-gates63/
//   00d0ee70), regraded RELOCATION_MATCH with its standalone test on origin/FullDecomp; the one-member SpeechMovie scope is inferred.
// Callees (retail, all landed rows): CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0; operator delete 0x00BFE9BC / free 0x00BFEA14;
//   CBaseClass 0x0099A2E0; CScriptBase::IsActiveThreadTerminating 0x00CB7940; 0x00450C72; vector<unsigned long>::erase 0x0046496F;
//   vector<CScriptThing> 0x008AC970; 0x0045019A; CBaseObject 0x0099A380 / 0x0099A430; the CCharString -> scripted-handle map (_Rb_tree
//   0x00CDBF70, erase 0x00CDBFB0); RunCutsceneMacro 0x00CBFB7D; CScriptThing 0x004AA840; CScriptGameResourceObjectScriptedThingBase
//   0x007E74D0; the movie handle's counted release 0x006E7AB0.
// Ego_r 00d134f0 and FableWin 03689a60 agree on the member.
#ifdef _MSC_VER
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#include "fable_assert.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
// Reuse just the allocator-proxy inline constructor for followers.
#define FABLE_RETAIL_PRISON_EVENT_PASS33
#include "stlport/fable_containers.h"
#undef FABLE_RETAIL_PRISON_EVENT_PASS33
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
FABLE_FORCEINLINE CScriptThing::~CScriptThing() { }
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#ifdef _MSC_VER
template <> __declspec(noinline) inline std::vector<unsigned long>::vector(const std::allocator<unsigned long>& a)
    : std::_Vector_base<unsigned long, std::allocator<unsigned long> >(a) {}
#endif
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"
template <> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();    // 0x00CDBF70: this TU calls the ctor COMDAT
template <> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::~map();   // 0x00CDBFB0: and the dtor COMDAT
#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"

#include "engine/TRetVoid.h"

void NScript::CQ_BanditCampBossBattleScript::CheckForFirstAreaMassacre()
{
    TRetVoid _Fail_Val;
    while (!Game.GetThingWithScriptName("Gate1").IsOpenDoor()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    long FirstAreaDeaths = 0;
    for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return;
        if (!Game.IsLevelLoaded("BanditCampMain")) {
            if (IsActiveThreadTerminating()) return;
            while (!Game.IsLevelLoaded("BanditCampMain")) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
        }
        std::vector<unsigned long> KilledCreatures;
        if (Game.GetHero().MsgGetThingsKilled(KilledCreatures)) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) {
                return;
                // The summoned-list exit has already ended the followers' lifetime.
                // Only the unsigned-ID list remains live at this return.
            finish_killed_creatures:
                return;
            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

            // The original clear wrapper expands to this range erase in the watcher.
            FirstAreaDeaths += KilledCreatures.size();
            KilledCreatures.erase(KilledCreatures.begin(), KilledCreatures.end());
        }
        {
            std::vector<CScriptThing> followers;
            Game.GetFollowingEntityList(Game.GetHero(), followers);
            for (unsigned long i = 0; i < followers.size(); i++) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif

                if (followers[i].MsgGetThingsKilled(KilledCreatures)) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif

                    FirstAreaDeaths += KilledCreatures.size();
                    KilledCreatures.erase(KilledCreatures.begin(), KilledCreatures.end());
                }
            }

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif

            Game.GetHeroSummonedCreaturesList(followers);
            for (unsigned long i = 0; i < followers.size(); i++) {
                if (!IsActiveThreadTerminating()) {
                    if (followers[i].MsgGetThingsKilled(KilledCreatures)) {
                        if (IsActiveThreadTerminating()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        }
                        FirstAreaDeaths += KilledCreatures.size();
                        KilledCreatures.erase(KilledCreatures.begin(), KilledCreatures.end());
                    }
                } else {
                    _Fail_Val.Return();
                    goto finish_killed_creatures;
                }
            }
            if (IsActiveThreadTerminating())
                return;
            long EnemiesToKill = (long)pGlobalScriptDef->BAC_EnemiesToKillInFirstArea;
            if (FirstAreaDeaths >= pGlobalScriptDef->BAC_EnemiesToKillInFirstArea) {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    goto gate_finished;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                {
                    // Inferred scope for speech_movie. It preserves the counted release
                    // at +5f6 while keeping the full deleting destructor.
                    struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
                    Game.StartMovieSequence("", speech.movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    {
                        CScriptGameResourceObjectScriptedThingBase seh_hero;
                        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
                        Game.FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0));
                        Game.Pause(1.0f);
                        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                        RunCutsceneMacro("CS_BANDITCAMP_ALARM_OUTER", mymap, 0, 0, false, true);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        Game.RemoveThing(Game.GetThingWithScriptName("Gate2Guard1"), false, true);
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
                Gate2Open = true;
                std::vector<CScriptThing> AllBandits;
                Game.GetAllThingsWithScriptName("DefensiveGuardBandit", AllBandits);
                unsigned long i = 0;
                while (i < AllBandits.size()) {
                    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    goto cancelled;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    Game.GiveThingBestEnemyTarget(AllBandits[i], Game.GetHero());
                    ++i;
                }
                if (IsActiveThreadTerminating()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    goto gate_finished;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                finish_bandits:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    goto gate_finished;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                CScriptThing NewLeader = Game.CreateCreature("CREATURE_BANDIT_LEADER_LEVEL2", Game.GetThingWithScriptName("DefensiveGuardLeader").GetPos(), "", false);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.GiveThingBestEnemyTarget(NewLeader, Game.GetHero());
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                goto finish_bandits;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        continue;
    cancelled:
        break;
    gate_finished:
        return;
    }
    return;
}
