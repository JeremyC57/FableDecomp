// CQ_GuildTrainingMeleeScript::Main() -- the guild melee lesson's main: bind the TheRealGuildmaster / MeleeOpponent / MeleeThunder entity scripts, teleport the guildmaster to his teaching stand, create the teen Whisper at her marker (hero faction), take Whisper and the hero under scripted control, play CS_GUILD_MELEE_INTRO in a paused movie sequence, set the quest-card objective, add story log entry 40 and show the melee tutorial until it is clicked past
// Leaf: ?Main@CQ_GuildTrainingMeleeScript@NScript@@UAEXXZ
// (Leaf line added by NF178, 2026-11-20: the symbol the HEAD object defines; the row had none.)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D55E90, length 1820 bytes.
// Callees: operator new 0x00BFEA1A, operator delete 0x00BFE9BC, CCharString(const char*, long) 0x0099EBF0 /
//   CCharString(const CCharString&) 0x0099EC30 / ~CCharString 0x0099EAE0, ~CBaseClass 0x0099A2E0, ~CScriptThing 0x004AA840,
//   CBaseObject ctor/dtor 0x0099A380 / 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release 0x00CD2770 /
//   operator= 0x008ABD10 / dtor 0x007E74D0, movie PImp dtor 0x006E7AB0, cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 /
//   operator[] 0x00CD3D2E, RunCutsceneMacro 0x00CBFB7D (__fastcall), AddLogbookStoryEntry 0x00CBE87F (__fastcall),
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940 / AddEntityScriptBinding 0x00CB8230 / PostAddScriptedEntities
//   0x00CB8930; binding allocators 0x00D565C0 / 0x00D566A0 / 0x00D57FA0 (binding vtable 0x012D0304); the game script
//   interface (+0x40) slots 7, 8, 41, 64, 70, 72, 91, 118, 296, 370, 371, 379, 472, 521, 601; CScriptThing::GetPos (slot 6).
// Layout (retail = Ego_r.pdb - 0x14): GenericTutorialCounter +0x48, TutorialState +0x4c, TalkedToWhisper +0x50.
// Shape: bindings as the landed CQ_GuildTrainingWoodsMeleeScript::Main 0x00D66620; cast/movie as the landed
//   CQ_HeroSoulsBriarScript::PlayCutscene 0x00D823A0; handle / thing destructors as the landed CMeleeThunder::Main 0x00D58080
//   (inline only at the first wait loop's return; every later exit calls the out-of-line copies).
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
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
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
#include "engine/CScriptBase.h"
#include "engine/ETutorialCategory.h"
#include "engine/CEntityScriptBinding.h"
inline CScriptThing::~CScriptThing() {}
inline void CScriptThing::SetFriendsWithEverythingFlag(bool on) { CScriptThing* imp = PImp.Data; if (imp) imp->SetFriendsWithEverythingFlag(on); }
void __fastcall AddLogbookStoryEntry(long index);       // 0x00CBE87F

namespace NScript {
class CQ_GuildTrainingMeleeScript : public CScriptBase {
public:
    struct CTheRealGuildmaster { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_GuildTrainingMeleeScript& parent, CScriptDataBase* data, const CScriptThing& thing); };   // 0x00D565C0
    struct CMeleeOpponent { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_GuildTrainingMeleeScript& parent, CScriptDataBase* data, const CScriptThing& thing); };        // 0x00D566A0
    struct CMeleeThunder { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_GuildTrainingMeleeScript& parent, CScriptDataBase* data, const CScriptThing& thing); };         // 0x00D57FA0
    CGameScriptInterface* Game;                         // +0x40
    void*                 Data;                         // +0x44
    long                  GenericTutorialCounter;       // +0x48
    long                  TutorialState;                // +0x4c
    bool                  TalkedToWhisper;              // +0x50
    void Main();
};
}
void NScript::CQ_GuildTrainingMeleeScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_GuildTrainingMeleeScript>("TheRealGuildmaster", this, &CTheRealGuildmaster::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_GuildTrainingMeleeScript>("MeleeOpponent", this, &CMeleeOpponent::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_GuildTrainingMeleeScript>("MeleeThunder", this, &CMeleeThunder::Alloc, 1));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
    Game->EntityTeleportToThing(Game->GetThingWithScriptName("TheRealGuildmaster"), Game->GetThingWithScriptName("M_MeleeTeacherStand"), false);
    CScriptThing whisper = Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE", Game->GetThingWithScriptName("MK_GTWU_WHISPER").GetPos(), "MeleeOpponent", false);
    Game->EntitySetInFaction(whisper, "FACTION_HERO");
    whisper.SetFriendsWithEverythingFlag(true);
    CScriptGameResourceObjectScriptedThingBase whisperHandle;
    if (whisperHandle.IsValid())
        whisperHandle.Release();
    while (!Game->StartScriptingEntity(whisper, whisperHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetAllowBossPhaseChanges(whisper, false);
    CScriptGameResourceObjectScriptedThingBase heroHandle;
    if (heroHandle.IsValid())
        heroHandle.Release();
    while (!Game->StartScriptingEntity(Game->GetHero(), heroHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    {
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = heroHandle;
        cast["WHISPER"] = whisperHandle;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CGameScriptInterface* game = Game;
        game->PauseAllNonScriptedEntities(true);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_GUILD_MELEE_INTRO", cast, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
        TalkedToWhisper = true;
        game->PauseAllNonScriptedEntities(false);
    }
    Game->SetQuestCardObjective("Q_GuildTraining", "TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_03", "", "");
    AddLogbookStoryEntry(40);
    if (Game->DisplayTutorial(TUTORIAL_CATEGORY_MOVEMENT)) {
        if (IsActiveThreadTerminating())
            return;
        while (!Game->MsgIsTutorialClickedPast()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
}
