// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::Main() -- the fishing competition organiser: unkillable and scripted, Initialize, then while the competition runs: competitors just attacked -> the run-away line, SuspendCompetition spawned, run to MK_FC_EXIT and fade out; talked to by the hero -> intro cut-scene + quest card + objective the first time, AskForFish after; hit by the hero -> the numbered hit cut-scene, attack bookkeeping and SuspendCompetition from the third hit; otherwise a comment line when the hero is near and the chat delay is spent; when the competition stops the organiser is removed
// Inline-budget: `#pragma auto_inline(off)` keeps CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer out of line (retail calls 0x006E7AB0 at 0x00E8068C / 0x00E80988 inside the otherwise expanded movie dtor; the landed idiom of 0x00D524A0 CPreMeleeWhisper::Main / 0x00D76030 SpawnParty); `inline CScriptThing::~CScriptThing() { }` lets VC7.1 expand the exit point's dtor on the normal and in-loop exits while it calls 0x004AA840 at 0x00E80B73, as retail. The CIsThingAlive ctor is the header's plain inline (FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31): its CScriptThing copy stays the out-of-line 0x004ABE90 call (no IMPLICIT_COPY opt-in) and the inlined CPredicateBase vtable store is dead.
// Leaf: ?Main@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E801A0, 2653 bytes (last `ret` at 0x00E80BFC, int3 filler to SuspendCompetition 0x00E80C00), private virtual thiscall, frame 0x9C, no EH frame.
// Identity: Ego_r.pdb 0x00EE1D10 + FableWin.pdb 0x039EA3A0 ?Main@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ; the manifest listed 0x00E801A0 only as
//   the split tail of GetHeroTitleTextTag 0x00E80060 (never_attempted/ANALYSIS.tsv: "extent SPLIT ... an unlisted function at 00e801a0").
// Callees: SetPredicate 0x00F35B10, ~CIsThingAlive 0x00E241B0, CScriptThing copy 0x004ABE90 / ~ 0x004AA840; IsActiveThreadTerminating 0x00F35B30;
//   the class's own Initialize 0x00E81D10, AbortActiveConversation 0x00E80CD0, SpeakConversationLine 0x00E80CF0, PlayCutscene 0x00E80D60, AskForFish 0x00E80F10;
//   CV_FishingCompetitionScript::SuspendCompetition 0x00E80C00 (the spawned member, CSpawnedFunc<CV_FishingCompetitionScript> vtable 0x012EA48C);
//   operator new 0x00BFEA1A, CSpawnedFuncBase 0x00CDD450, AddSpawnedFunction 0x00CB7E50; CCharString 0x0099EBF0 / 0x0099E4B0 / copy 0x0099EC30 / ~ 0x0099EAE0 /
//   operator=(const char*) 0x0099EFE0, operator+ 0x0099F570 / 0x0099F690, GFIntToCharString 0x0099F830; IsDistanceBetweenThingsUnder 0x00CBE2FF,
//   FadeOutAndKillEntity 0x00CBE716, rand 0x00BFEB16; interface slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName,
//   108 RemoveThing, 295 GiveHeroQuestCardDirectly, 296 SetQuestCardObjective, 361 ClearThingHasInformation, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities,
//   475 EntitySetFacingAngleTowardsThing, 517 EntitySetAsKillable, 652 GetDayCount, 655 GetActiveQuestName (ghidra_out/cgsi_slots_aligned.tsv); CScriptThing slots
//   21 MsgIsHitBy, 27 MsgIsTalkedToBy, 41 MsgIsHitBySpecialAbilityFrom, 42 MsgIsHitByAnySpecialAbilityFrom; seh_Organiser slot 5 MoveToThing.
// Layout: engine/NScript_CV_FishingCompetitionScript.h (Ego_r.pdb with retail 12-byte containers): seh_Hero +0x1c, seh_Organiser +0x2c, CommentHitByHero +0x48;
//   parent CompetitionRunning +0x4b, CompetitionWon +0x4c, CommentIRanAway +0x4e, CompetitorsAttacked +0x4f, CompetitorsJustGotAttacked +0x50, AttackCounter +0x54,
//   AttackDayCount +0x58, HitCount +0x5c, DoneIntro +0x60. Header opt-in FABLE_RETAIL_FISH_ORGANISER_MAIN (the four private helpers + SuspendCompetition).
// Shape: the hit test is `MsgIsHitBy(hero) || (MsgIsHitByAnySpecialAbilityFrom(hero) && !MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, hero))` (`push 0Eh` at 0x00E8070A: a heal spell is no attack; three conditional
//   CCharString temporaries, flags 8/0x10/0x20 in ebx); the chat delay (`[esp+28h]`, edi in the loop) counts down after the per-frame termination check.
//   Local names (chatDelay, exitPoint, line, cutscene, movie, PauseMyEntitiesPlease) are descriptive (the last is the landed script rows' spelling).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#define FABLE_RETAIL_FISH_ORGANISER_CUTSCENE_PASS33
#define FABLE_RETAIL_FISH_ORGANISER_MAIN
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY   // ??1CSpawnedFuncBase calls 0x00CDD4F0 as its home 0x00CDD4C0
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/NScript_CV_FishingCompetitionScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
class CScriptGameResourceObjectMovieBase;
#pragma auto_inline(off)
template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer()
{
    if(Info){--Info->RefCount;if(Info->RefCount==0){Info->DeleteFunc(Info->Data);delete Info;}}
    Data=0;Info=0;
}
#pragma auto_inline(on)
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CIsThingAlive.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum EScriptEntityMoveType { ENTITY_MOVE_WALK=0, ENTITY_MOVE_RUN=1, ENTITY_MOVE_SNEAK=2 };
extern "C" int __cdecl rand();
CCharString __fastcall GFIntToCharString(long value);       // 0x0099F830
inline CScriptThing::~CScriptThing() { }
#define FO_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the movie handle before this function; here this helper does.
namespace {
void UseMovie() { CScriptGameResourceObjectMovieBase movie; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::Main()
{
    TRetVoid _Fail_Val;
    {
        CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    FO_T;
    Game->EntitySetAsKillable(Me, false, false);
    Game->StartScriptingEntity(Me, seh_Organiser, SCRIPT_AI_PRIORITY_HIGHEST);
    Initialize();
    long chatDelay = 0;
    while (ParentClass->CompetitionRunning) {
        Game->NewScriptFrame();
        FO_T;
        --chatDelay;
        if (ParentClass->CompetitorsJustGotAttacked) {
            FO_T;
            ParentClass->CompetitorsJustGotAttacked = false;
            AbortActiveConversation();
            SpeakConversationLine("TEXT_QST_B15_ORGANISER_RUNAWAY");
            ParentClass->AddSpawnedFunction(new CSpawnedFunc<CV_FishingCompetitionScript>(CCharString("ParentClass.")+CCharString("SuspendCompetition"),0,ParentClass,&CV_FishingCompetitionScript::SuspendCompetition),CCharString(""));
            Game->ClearThingHasInformation(Me);
            CScriptThing exitPoint = Game->GetThingWithScriptName("MK_FC_EXIT");
            seh_Organiser.MoveToThing(exitPoint, 0.5f, ENTITY_MOVE_RUN, false, true, true, true);
            while (!IsDistanceBetweenThingsUnder(Me, exitPoint, 1.0f)) {
                Game->NewScriptFrame();
                FO_T;
            }
            FO_T;
            FadeOutAndKillEntity(Me, 0.5f, true, true);
        } else if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            FO_T;
            AbortActiveConversation();
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            if (!ParentClass->DoneIntro) {
                FO_T;
                PlayCutscene("CS_FISHCOMP_INTRO");
                ParentClass->DoneIntro = true;
                Game->GiveHeroQuestCardDirectly("OBJECT_QUEST_CARD_FISHING_COMPETITION", Game->GetActiveQuestName(), false);
                Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_FISHING_COMPETITION_OBJECTIVE_01", "", "");
            } else {
                FO_T;
                AskForFish();
            }
            chatDelay = (rand() % 10 + 5) * 15;
            seh_Hero.Release();
        } else if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            FO_T;
            AbortActiveConversation();
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            CCharString cutscene = "CS_FISHCOMP_HIT" + GFIntToCharString(ParentClass->HitCount);
            PlayCutscene(cutscene);
            ParentClass->AttackDayCount = Game->GetDayCount();
            ParentClass->AttackCounter += 2;
            ParentClass->HitCount++;
            CommentHitByHero = true;
            if (ParentClass->HitCount > 2) {
                FO_T;
                ParentClass->CompetitorsAttacked = true;
                ParentClass->AddSpawnedFunction(new CSpawnedFunc<CV_FishingCompetitionScript>(CCharString("ParentClass.")+CCharString("SuspendCompetition"),0,ParentClass,&CV_FishingCompetitionScript::SuspendCompetition),CCharString(""));
            }
            chatDelay = (rand() % 10 + 5) * 15;
            seh_Hero.Release();
        } else if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 15.0f) && chatDelay <= 0) {
            FO_T;
            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
            CCharString line;
            if (ParentClass->CommentIRanAway) {
                FO_T;
                line = "TEXT_QST_B15_COMMENT_IRANAWAY";
                ParentClass->CommentIRanAway = false;
            } else if (CommentHitByHero) {
                FO_T;
                line = "TEXT_QST_B15_COMMENT_HEROHITME";
                CommentHitByHero = false;
            } else if (!ParentClass->DoneIntro) {
                FO_T;
                line = "TEXT_QST_B15_COMMENT_TALKTOME";
            } else if (ParentClass->AttackCounter > 0) {
                FO_T;
                line = "TEXT_QST_B15_COMMENT_RANDOMCHAT_NASTY";
            } else if (ParentClass->CompetitionWon) {
                FO_T;
                line = "TEXT_QST_B15_COMMENT_RANDOMCHAT_WON";
            } else {
                FO_T;
                line = "TEXT_QST_B15_COMMENT_RANDOMCHAT";
            }
            SpeakConversationLine(line);
            chatDelay = (rand() % 30 + 60) * 15;
        }
    }
    FO_T;
    Game->RemoveThing(Me, false, true);
}

void* __cdecl operator new(unsigned int size);
// The constructor and Alloc 0x00E7EEF0 are inline as FableWin.pdb has them; Alloc stores the class table, and with it Main is written.
inline NScript::CV_FishingCompetitionScript::CFishCompOrganiser::CFishCompOrganiser(CV_FishingCompetitionScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}

// Fidelity: scaffolding, not retail. In retail the script's RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CV_FishingCompetitionScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CV_FishingCompetitionScript::CFishCompOrganiser::Alloc; }
}

