// NScript::CQ_GuildTrainingDepartureScript::CTheRealGuildmaster::Main() -- the Guildmaster at the woods departure: fade in, make him an unkillable, unpushable non-informant at M_DepartureTeacherStand, take scripted control; if the woods-departure quest is not yet running take the hero too, play CS_GUILD_DEPARTURE_GM_DONE in a paused movie sequence, set the guild-training objective and activate the departure quest; then while it stays active moan at the hero whenever he talks to him; finally clear his information flag
// Leaf: ?Main@CTheRealGuildmaster@CQ_GuildTrainingDepartureScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D50C60, 1882 bytes (+ int3 padding); entity-script vtable 0x012CF6C4 slot 1 (Main);
//   PDB ?Main@CTheRealGuildmaster@CQ_GuildTrainingDepartureScript@NScript@@EAEXXZ (factory 0x00D509D0, 0x20 bytes).
// Callees: CScriptThing dtor 0x004AA840 (inline copies elsewhere), ~CBaseClass 0x0099A2E0, IsActiveThreadTerminating
//   0x00F35B30, CBaseObject 0x0099A380 / 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release
//   0x00CD2770 / GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 / operator= 0x008ABD10 /
//   dtor 0x007E74D0, movie handle ctor 0x006E7B60 / dtor 0x006E7B80 (member dtor 0x006E7AB0), the cutscene cast map ctor
//   0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E, RunCutsceneMacro 0x00CBFB7D (__fastcall), CCharString 0x0099EBF0 /
//   0x0099EAE0, operator delete 0x00BFE9BC; CScriptThing slot 27 MsgIsTalkedToBy; CGameScriptInterface slots 7, 8, 70, 72, 264, 276,
//   284, 290, 296, 360, 361, 370, 371, 373, 379, 472, 517, 544, 844.
// Strings: "M_DepartureTeacherStand" 0x012CF770, "Q_GuildTrainingWoodsDeparture" 0x012CDFD8, "GM" 0x012CCB28, "HERO" 0x01255174,
//   "" 0x0122D70E, "CS_GUILD_DEPARTURE_GM_DONE" 0x012CF754, "Q_GuildTraining" 0x012C5CE4,
//   "TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_09" 0x012CF72C, "GuildWoods" 0x012CD7DC, "SCRIPT_NAME_HERO" 0x0125D1C8,
//   "TEXT_QST_028_GUILDMASTER_WOODS_DEPARTURE_MOAN" 0x012CF6FC.
// Layout: Ego_r.pdb CTheRealGuildmaster (0x20): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18
//   (CQ_SunnyvaleMasterData HeroTakingGuildTest +0xc6), ChatJumped +0x1c, WoodsEndPlayed +0x1d.
// Shape: the CPreMeleeMaze row 0x00D43DB0 model (counted CScriptThing with inline destructor, local handle with the
//   implicit inline destructor), the copy of Me for SetIsPushableByHero expanded in place, the landed cutscene cast-map calls
//   (CScytheNearOracle 0x00E2A320) and a CRGBColour built in its argument slot.
// Identity: slot 1 of the class table 0x012CF6C4, which the class's own Alloc 0x00D509D0 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CRGBColour.h"
#include "engine/CQ_SunnyvaleMasterData.h"
inline CScriptThing::~CScriptThing() {}

namespace NScript {
class CQ_GuildTrainingDepartureScript { public:
    class CTheRealGuildmaster;
};
class CQ_GuildTrainingDepartureScript::CTheRealGuildmaster : public CEntityScriptBase {
public:
    CQ_GuildTrainingDepartureScript* ParentClass;      // +0x14
    CQ_SunnyvaleMasterData*          PMasterData;      // +0x18
    bool                             ChatJumped;       // +0x1c
    bool                             WoodsEndPlayed;   // +0x1d
private:
    virtual void Main();
};
}

void NScript::CQ_GuildTrainingDepartureScript::CTheRealGuildmaster::Main()
{
    Game->FadeScreenOut(0.5f, 0.0f, CRGBColour(0, 0, 0, 255));
    Game->SetThingHasInformation(Me, false, false, false);
    Game->EntitySetAsKillable(Me, false, true);
    Game->SetIsPushableByHero(Me, false);
    Game->SetHeroGuideToShowQuestCardsWhenSpokenTo(false);
    Game->EntityTeleportToThing(Me, Game->GetThingWithScriptName("M_DepartureTeacherStand"), false);
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    bool departureInactive = !Game->IsQuestActive("Q_GuildTrainingWoodsDeparture");
    if (departureInactive) {
        if (IsActiveThreadTerminating()) return;
        {
        CScriptGameResourceObjectScriptedThingBase hero;
        if (hero.IsValid())
            hero.Release();
        while (!Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["GM"] = scripted;
        cast["HERO"] = hero;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CGameScriptInterfaceBase* game = Game;
        game->PauseAllNonScriptedEntities(true);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_GUILD_DEPARTURE_GM_DONE", cast, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
        game->PauseAllNonScriptedEntities(false);
        }
        Game->SetQuestCardObjective("Q_GuildTraining", "TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_09", "GuildWoods", "");
        Game->ActivateQuest("Q_GuildTrainingWoodsDeparture");
        Game->SetQuestAsPersistent("Q_GuildTrainingWoodsDeparture", false);
        PMasterData->HeroTakingGuildTest = true;
    }
    while (Game->IsQuestActive("Q_GuildTrainingWoodsDeparture")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            if (Game->GetHealth(scripted.GetScriptThing()) > 0.0f) {
                scripted.Speak(Game->GetHero(), "TEXT_QST_028_GUILDMASTER_WOODS_DEPARTURE_MOAN", GROUP_SELECT_NONE, false, true, false);
                while (scripted.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
            }
            game->PauseAllNonScriptedEntities(false);
        }
    }
    if (IsActiveThreadTerminating()) return;
    Game->ClearThingHasInformation(Me);
}
