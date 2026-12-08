// NScript::CQ_BanditCampBossBattleScript::ProcessHostageCutscenes() -- the spawned hostage thread: wait for BanditCampCentre, then each frame
// flag HostageKilled when either camp hostage is killed; once the hostages are rescued give the morality gain and play the hostage-free cut
// scene (CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN when Gate3Open is already set, else CS_BANDITCAMP_HOSTAGEFREE), remove the gate-3 guard, open gate 3
// and end; once a hostage is killed take the single / double morality loss and, if gate 3 is still shut, play CS_BANDITCAMP_HOSTAGEKILL,
// remove the gate-3 guard, set every defensive bandit and a new level-2 bandit leader on the hero, open gate 3 and end.
// Inline-budget: header device only -- the inherited opt-in FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN (retail
//   expands the seven cast-map handle assignments: CBaseObject::operator= 0x0099A3B0 + CCountedPointer::operator= 0x008AB1E0; without it
//   DIFFER 2825 v 2921). No pragma, no flag.
// Shape: each cut scene's movie scope is `do { CScriptGameResourceObjectMovieBase movie; ... } while (0);` (FITTED, DEBT): VC7.1 weighs a
//   do-while(0) body x10, which moves the movie-base dtor site at the scope end under the plain-inline threshold (retail expands all three:
//   0x006E7AB0 + vptr + ~CBaseObject) while the handle ctors (0x007E72A0, called at all seven sites) and the cast-map ctor before it stay
//   called; without the wrappers all three movie dtors are called (the T1B10 draft, 2870 v 2921). The scope runs from the movie declaration to `Gate3Open =
//   true` in the hostage-free blocks and round the whole hostage-kill cut scene. EVIDENCED: main loop `for (; !false; Game->NewScriptFrame())`
//   (siblings CheckForSecondAreaMassacre 0x00D0F640 / CBanditKing::Main 0x00D0A830), TRetVoid exits, the bandit loop as the sibling's
//   `unsigned long i = 0; while (i < AllBandits.size()) { ...; i++; }`. Local names are descriptive (no PDB local records in this checkout).
// Pick-any: the decl-only STL opt-ins (STLP_MAP_INDEX_DECL_ONLY, STLP_TREE_MERASE_DECL_ONLY, STLP_TREE_DTOR_DECL_ONLY, STLP_MAP_DTOR_DECL_ONLY,
//   as the landed cast-map rows) leave the leaf's map operator[] 0x00CD3D2E and tree erase external. Two COMDATs no code here calls stay NEQ
//   (only the vtable / .debug$F refer): ~CScriptGameResourceObjectMovieBase 0x006E7B80 (25 bytes) and the FORCEINLINE_ASSIGN operator=
//   0x008ABD10 (33 bytes), each identical (symeq) to the copies already landed in 0x00D321C0 / 0x00D62480 (not leaf-bound, bound at HEAD).
// Leaf: ?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D0FE80, 2921 bytes, thiscall, no EH frame; the thread CQ_BanditCampBossBattleScript::Main
//   (0x00D038E0) spawns under the literal "ProcessHostageCutscenes".
// Identity (proven): Ego_r.pdb 0x00D14720 / FableWin.pdb 0x0368C0E0 ?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CScriptThing::IsAlive 0x004AB130,
//   ~CScriptThing 0x004AA840, ScriptedThingBase ctor 0x007E72A0 / ~ 0x007E74D0, CBaseObject 0x0099A380 / operator= 0x0099A3B0 / ~ 0x0099A430,
//   ~CBaseClass 0x0099A2E0, CCountedPointer::operator= 0x008AB1E0, movie PImp ~CCountedPointer 0x006E7AB0, cast map operator[] 0x00CD3D2E /
//   ctor 0x00CDBF70 / dtor 0x00CDBFB0, RunCutsceneMacro 0x00CBFB7D, ~vector<CScriptThing> 0x008AC970, operator delete 0x00BFE9BC;
//   CGameScriptInterface virtuals (region / thing / scripting / movie / morality / creature slots) and CScriptThing::MsgIsKilledBy (slot 18).
// Data: "BanditCampCentre" 0x012C8398, "CampHostage2" 0x012C8A00, "CampHostage" 0x012C8A10, "Gate3Guard" 0x012C8A1C, "HERO" 0x01255174,
//   "HOST1" 0x012C9B84, "HOST2" 0x012C9B7C, "CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN" 0x012C9B58, "CS_BANDITCAMP_HOSTAGEFREE" 0x012C9B3C,
//   "CS_BANDITCAMP_HOSTAGEKILL" 0x012C9B20, "DefensiveGuardBandit" 0x012C9AD0, "DefensiveGuardLeader" 0x012C9AB8,
//   "CREATURE_BANDIT_LEADER_LEVEL2" 0x012C9A98, "" 0x0122D70E.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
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
    while (!Game->IsRegionLoaded("BanditCampCentre")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing hostage2 = Game->GetThingWithScriptName("CampHostage2");
    CScriptThing hostage = Game->GetThingWithScriptName("CampHostage");
    for (; !false; Game->NewScriptFrame()) {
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
            { CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_host1;
            CScriptGameResourceObjectScriptedThingBase seh_host2;
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage2, seh_host1, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage, seh_host2, (EScriptAIPriority)4);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = seh_hero;
            cast["HOST1"] = seh_host1;
            cast["HOST2"] = seh_host2;
            do {   // the movie scope: see the Shape note
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            Game->RemoveThing(Game->GetThingWithScriptName("Gate3Guard"), false, true);
            Gate3Open = true;
            } while (0);
            }
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->GiveHeroMorality(pGlobalScriptDef->BAC_HostageMoralityGain);
            { CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_host1;
            CScriptGameResourceObjectScriptedThingBase seh_host2;
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage2, seh_host1, (EScriptAIPriority)4);
            Game->StartScriptingEntity(hostage, seh_host2, (EScriptAIPriority)4);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = seh_hero;
            cast["HOST1"] = seh_host1;
            cast["HOST2"] = seh_host2;
            do {   // the movie scope: see the Shape note
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            Game->RemoveThing(Game->GetThingWithScriptName("Gate3Guard"), false, true);
            Gate3Open = true;
            } while (0);
            }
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
                do {   // the speech-movie scope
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
                } while (0);
                std::vector<CScriptThing> AllBandits;
                Game->GetAllThingsWithScriptName("DefensiveGuardBandit", AllBandits);
                unsigned long i = 0;
                while (i < AllBandits.size()) {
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
    }
}
