// NScript::CQ_GuildTrainingScript::CSkillApprentice::Main() -- the skill apprentice who runs the departure skill (archery) test: take scripted control, not pushable, information over the apprentice's head, unkillable, attached to the guild complex village, friends with everything, the ring-out warning armed; then each frame flag information while the departure quest is on and no guild grade has reached 4, walk back to the marker when more than 4 from it, otherwise now and then turn to the hero within 10 and comment on his skill grade; when talked to by the hero, refuse while busy or while another guild test runs, else greet and ask whether he wants the skill test: on yes (time-limit lines, the A+ one below an A+) wait for his first ranged shot, run the GUI_SkillTimer countdown with the score and best-score counters (abort on a guild warning or the hero leaving the ArcheryRing past 6, warning once), then grade the score against GUI_SkillGrades, play the departure skill test cut scenes (the new-best one when the best score was beaten) and raise the global skill grade
// Leaf: ?Main@CSkillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D4C720, 6004 bytes = code 0x00D4C720..0x00D4DE77 + the 7-entry jump table of the grade switch at
//   0x00D4DE78 (`jmp [ebp*4+0x00D4DE78]` at 0x00D4D9BE); thiscall, private virtual (entity vtable 0x012CE0B0 slot 1).
// Identity (proven, two sources): Ego_r.pdb (register_scripts.obj 0x00D5FB40) + FableWin.pdb (0x0372A4C0)
//   ?Main@CSkillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ; slot 1 of the entity vtable 0x012CE0B0 that the landed Alloc 0x00D41B10
//   stores (0 0x00D41BD0, 2 Init 0x00D41BC0, 3 GetParentScript 0x00D41BB0).
// Layout: Ego_r.pdb CSkillApprentice (32 bytes): ParentClass +0x14 (pointer), PMasterData +0x18, PlayerNotWarned +0x1c (overlay opt-in
//   FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SKILLAPPRENTICE); master data SkillScore +0xa4, HighestSkillScore +0xa8, GlobalMeleeGrade /
//   GlobalSkillGrade / GlobalWillGrade +0xb4..+0xbc, GuildWarningOccuring +0xc0, HeroTakingGuildTest +0xc6; pGlobalScriptDef 0x0143E90C
//   GUI_SkillGrades +0xEC0 / GUI_SkillTimer +0xF04.
// Shape: the FableWin donor opens both `for` loops with a folded constant test (`xor ecx,ecx; je` at 0x0372A758 before the main
//   `for (;; NewScriptFrame())`, `xor eax,eax; je` at 0x0372CBD9 before the grade `for (long i = 0; i < 7; ++i)`), i.e. the generated
//   `if (false) {} else for` head; both are spelled that way here. The main-loop one is load-bearing (a plain `for (;;)` builds 6004 B,
//   53 lines off); the grade-loop one is byte-neutral and kept to follow the donor.
// Retail quirk kept: inside the countdown a beaten best score updates the *score* counter with HighestSkillScore (FableWin 0x0372C686
//   pushes the HUD_ICON_ARROW counter, retail 0x00D4D514 the same slot), not the HUD_ICON_MULTI_ARROW best-score counter that is filled
//   once before the loop; the score counter is then overwritten with SkillScore the same frame.
// Local names: village, HasInformation, SkillApprenticeTargetMarker, ChatTimer, seh_me, speech_movie, PauseMyEntitiesPlease, answer,
//   conversation, TestTimer, highScoreCounter, scoreCounter, timerDisplay, testAborted, newHighScore, grade, i, seh_Hero, mymap are
//   descriptive, in the spelling of the landed siblings CCombatApprentice::Main 0x00D4A270 / CWillApprentice::Main 0x00D4EFE0 where they
//   have the same local (the Ego_r.pdb symbol stream carries no locals for this procedure). The donor reads master data through an
//   inline CSkillApprentice::GetMasterData(); this row uses the PMasterData member directly like its landed siblings (same bytes once inlined).
// Callees: CGameScriptInterfaceBase slots 7 NewScriptFrame, 8 StartScriptingEntity, 87-90 (pDSTGame, through CTimer), 51
//   MsgOnHeroFiredRangedWeapon, 39 MsgIsQuestionAnsweredYesOrNo, 70 GetHero, 72 GetThingWithScriptName, 81 GetNearestWithDefName, 114
//   GiveHeroYesNoQuestion, 264 GetHealth, 284 IsQuestActive, 326 AddQuestInfoTimer, 327 AddQuestInfoCounter, 321 DisplayQuestInfo, 335
//   UpdateQuestInfoCounter, 338 RemoveQuestInfoElement, 360 SetThingHasInformation, 361 ClearThingHasInformation, 364-366 conversations, 370
//   StartMovieSequence, 371 FixMovieSequenceCamera, 379 PauseAllNonScriptedEntities, 394 IsHeroControlledByPlayer, 475
//   EntitySetFacingAngleTowardsThing, 492 EntityAttachToVillage, 517 EntitySetAsKillable, 844 SetIsPushableByHero, 858
//   SetPlayerUsingRangedDummies; CScriptThing slots 27 MsgIsTalkedToBy / 67 SetFriendsWithEverythingFlag, ~CScriptThing 0x004AA840; STB
//   ctor 0x007E72A0 / dtor 0x007E74D0 / IsValid 0x00CD23B9 / Release 0x00CD2770 / operator= 0x008ABD10 / ClearCommands 0x007E7360 /
//   MoveToPosition 0x007E72F0 / Speak 0x007E7390 / GetScriptThing 0x007E7490 / IsPerformingScriptTask 0x007E7450; movie 0x006E7B60 /
//   0x006E7B80; CTimer 0x00CD4450 / 0x00CD4470; map<CCharString,STB> ctor 0x00CDBF70 / operator[] 0x00CD3D2E / dtor 0x00CDBFB0;
//   RunCutsceneMacro 0x00CBFB7D; IsDistanceBetweenThingsOver 0x00CBE3EA / Under 0x00CBE2FF; __ftol2 0x00BFEA70; IsActiveThreadTerminating
//   0x00F35B30.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SKILLAPPRENTICE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
// Fidelity: scaffolding, not retail (NF353 family port, T3 nf340 0x00CD3D2E): FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY keeps map::operator[]
//   declaration-only, so this TU no longer emits its map<CCharString,CScriptGameResourceObjectScriptedThingBase>::operator[] copy
//   (NEQ to retail 0x00CD3D2E: retail's is size-compiled, 118 bytes); the leaf is unchanged and calls the external symbol, which the
//   landed owner row 0x00CD3D2E defines under the same four-argument STLport spelling (NF350 respell).
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
// _M_erase 0x00CD344A stays declared only, as operator[]: its home and ~pair 0x00CD27B4 below it are size-optimized code of the owner rows (NF178b).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_GuildTrainingScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum ETextGroupSelectionMethod { GROUP_SELECT_NONE=0, GROUP_SELECT_RANDOM=1, GROUP_SELECT_RANDOM_NO_REPEAT=2, GROUP_SELECT_SEQUENTIAL=3, GROUP_SELECT_FIRST_ONLY=4 };
enum EScriptEntityMoveType { ENTITY_MOVE_WALK=0, ENTITY_MOVE_RUN=1, ENTITY_MOVE_SNEAK=2 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
extern CDefPointer<const CScriptDef> pGlobalScriptDef;   // 0x0143E90C
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
// NF326 one-definition respell: the body in the shape of the self row 0x004AA980 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
FABLE_FORCEINLINE const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
// S2_SUBDEF-4 one-definition respell: the body in the shape of the home row 0x004AB060 (18 bytes, comdat_cmp identical), whose selection fix
//   to pick-any is the next kit (HOME_FIX_NEXT.txt); this TU's copy comes from the ??_7CScriptThing the inline copy constructor emits.
inline void CScriptThing::SetFriendsWithEverythingFlag(bool on) { CScriptThing* imp = PImp.Data; if (imp) imp->SetFriendsWithEverythingFlag(on); }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define SA_T if (IsActiveThreadTerminating()) return
#define SA_START_SCRIPTING(thing, seh) \
    if (seh.IsValid()) seh.Release(); \
    while (!Game->StartScriptingEntity(thing, seh, SCRIPT_AI_PRIORITY_HIGHEST)) { \
        Game->NewScriptFrame(); \
        SA_T; \
    } \
    SA_T
#define SA_SPEAK(key) \
    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) { \
        seh_me.Speak(Game->GetHero(), key, GROUP_SELECT_NONE, false, true, false); \
        while (seh_me.IsPerformingScriptTask()) { \
            Game->NewScriptFrame(); \
            SA_T; \
        } \
        SA_T; \
    }
#define SA_MOAN(key) { \
        CScriptGameResourceObjectMovieBase speech_movie; \
        Game->StartMovieSequence("", speech_movie); \
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game); \
        SA_SPEAK(key) \
    }
#define SA_SAY(speaker, text) { \
        long conversation = Game->AddNewConversation(speaker, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, text, false, speaker, Game->GetHero()); \
    }

void NScript::CQ_GuildTrainingScript::CSkillApprentice::Main()
{
    CScriptGameResourceObjectScriptedThingBase seh_me;
    SA_START_SCRIPTING(Me, seh_me);
    Game->SetIsPushableByHero(Me, false);
    Game->SetThingHasInformation(Me, false, true, false);
    Game->EntitySetAsKillable(Me, false, true);
    CScriptThing village = Game->GetNearestWithDefName(Me, "VILLAGE_GUILD_COMPLEX_INSIDE");
    Game->EntityAttachToVillage(Me, village);
    Me.SetFriendsWithEverythingFlag(true);
    PlayerNotWarned = true;
    bool HasInformation = false;
    CTimer ChatTimer;
    ChatTimer = 10;
    CScriptThing SkillApprenticeTargetMarker = Game->GetThingWithScriptName("SkillApprenticeTargetMarker");
    if (false) {} else for (;; Game->NewScriptFrame()) {
        SA_T;
        if (Game->IsQuestActive("Q_GuildTrainingDeparture")) {
            SA_T;
            if (PMasterData->GlobalMeleeGrade < 4 && PMasterData->GlobalSkillGrade < 4 && PMasterData->GlobalWillGrade < 4) {
                SA_T;
                if (!HasInformation) {
                    SA_T;
                    Game->SetThingHasInformation(Me, false, true, false);
                    HasInformation = true;
                }
            } else {
                SA_T;
                if (HasInformation) {
                    SA_T;
                    Game->ClearThingHasInformation(Me);
                    HasInformation = false;
                }
            }
        }
        if (IsDistanceBetweenThingsOver(Me, SkillApprenticeTargetMarker, 4.0f) && !seh_me.IsPerformingScriptTask()) {
            SA_T;
            seh_me.MoveToPosition(SkillApprenticeTargetMarker.GetPos(), 3.0f, ENTITY_MOVE_WALK, false, true);
        } else if (!seh_me.IsPerformingScriptTask() && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 10.0f) && ChatTimer.GetTime() <= 0) {
            SA_T;
            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
            ChatTimer = 20;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            if (PMasterData->GlobalSkillGrade == 0) {
                SA_T;
                Game->AddLineToConversation(conversation, "TEXT_QST_028_APPRENTICE_SKILL_EARLY_COMMENT", false, Me, Game->GetHero());
            } else if (PMasterData->GlobalSkillGrade != 7) {
                SA_T;
                Game->AddLineToConversation(conversation, "TEXT_QST_028_APPRENTICE_SKILL_NOT_APLUS_COMMENT", false, Me, Game->GetHero());
            } else {
                SA_T;
                Game->AddLineToConversation(conversation, "TEXT_QST_028_APPRENTICE_SKILL_APLUS_COMMENT", false, Me, Game->GetHero());
            }
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            SA_T;
            if (seh_me.IsPerformingScriptTask()) {
                SA_T;
                seh_me.ClearCommands();
                SA_MOAN("TEXT_QST_028_APPRENTICE_SKILL_EARLY");
            } else {
                SA_T;
                if (PMasterData->HeroTakingGuildTest) {
                    SA_T;
                    SA_MOAN("TEXT_QST_028_APPRENTICE_SKILL_TEST_ALREADY");
                } else {
                    SA_T;
                    long answer;
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game->StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                        SA_SPEAK("TEXT_QST_028_APPRENTICE_SKILL_HELLO")
                        Game->GiveHeroYesNoQuestion("TEXT_QST_028_APPRENTICE_SKILL_QUESTION", "TEXT_OBJECT_HERO_ANSWER_YES", "TEXT_OBJECT_HERO_ANSWER_NO", "", true);
                        answer = Game->MsgIsQuestionAnsweredYesOrNo();
                        while (answer < 0) {
                            Game->NewScriptFrame();
                            SA_T;
                            answer = Game->MsgIsQuestionAnsweredYesOrNo();
                        }
                        SA_T;
                        if (answer == 1) {
                            SA_T;
                            if (PMasterData->GlobalSkillGrade != 7) {
                                SA_T;
                                SA_SPEAK("TEXT_QST_028_APPRENTICE_SKILL_TIME_LIMIT_APLUS")
                            }
                            SA_SPEAK("TEXT_QST_028_APPRENTICE_SKILL_TIME_LIMIT")
                        } else {
                            SA_T;
                            SA_SPEAK("TEXT_QST_028_APPRENTICE_SKILL_RETURN")
                        }
                    }
                    if (answer == 1) {
                        SA_T;
                        Game->SetPlayerUsingRangedDummies(true);
                        PMasterData->HeroTakingGuildTest = true;
                        while (!Game->MsgOnHeroFiredRangedWeapon()) {
                            Game->NewScriptFrame();
                            SA_T;
                        }
                        SA_T;
                        CTimer TestTimer;
                        TestTimer = (long)pGlobalScriptDef->GUI_SkillTimer;
                        PMasterData->SkillScore = 0;
                        bool testAborted = false;
                        long highScoreCounter = Game->AddQuestInfoCounter("HUD_ICON_MULTI_ARROW", 0, 1.0f);
                        long scoreCounter = Game->AddQuestInfoCounter("HUD_ICON_ARROW", 0, 1.0f);
                        long timerDisplay = Game->AddQuestInfoTimer(TestTimer, "HUD_CLOCK_ICON", 1.0f);
                        Game->DisplayQuestInfo(true);
                        Game->UpdateQuestInfoCounter(highScoreCounter, PMasterData->HighestSkillScore, -1);
                        bool newHighScore = false;
                        while (TestTimer.GetTime() > 0 && !testAborted) {
                            Game->NewScriptFrame();
                            SA_T;
                            if (PMasterData->GuildWarningOccuring) {
                                SA_T;
                                testAborted = true;
                            }
                            if (PMasterData->SkillScore > PMasterData->HighestSkillScore) {
                                SA_T;
                                newHighScore = true;
                                PMasterData->HighestSkillScore = PMasterData->SkillScore;
                                Game->UpdateQuestInfoCounter(scoreCounter, PMasterData->HighestSkillScore, -1);
                            }
                            Game->UpdateQuestInfoCounter(scoreCounter, PMasterData->SkillScore, -1);
                            if (IsDistanceBetweenThingsOver(Game->GetHero(), Game->GetThingWithScriptName("ArcheryRing"), 6.0f)) {
                                SA_T;
                                if (PlayerNotWarned) {
                                    SA_T;
                                    PlayerNotWarned = false;
                                    SA_SAY(Me, "TEXT_QST_028_APPRENTICE_SKILL_RING_OUT")
                                }
                                testAborted = true;
                            }
                        }
                        SA_T;
                        while (!Game->IsHeroControlledByPlayer()) {
                            Game->NewScriptFrame();
                            SA_T;
                        }
                        SA_T;
                        Game->DisplayQuestInfo(false);
                        Game->RemoveQuestInfoElement(highScoreCounter);
                        Game->RemoveQuestInfoElement(scoreCounter);
                        Game->RemoveQuestInfoElement(timerDisplay);
                        if (!testAborted) {
                            SA_T;
                            long grade = 0;
                            if (false) {} else for (long i = 0; i < 7; ++i) {
                                grade = i;
                                if (pGlobalScriptDef->GUI_SkillGrades[i] <= PMasterData->SkillScore) {
                                    SA_T;
                                    break;
                                }
                            }
                            CScriptGameResourceObjectScriptedThingBase seh_Hero;
                            SA_START_SCRIPTING(Game->GetHero(), seh_Hero);
                            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
                            mymap["ME"] = seh_me;
                            mymap["HERO"] = seh_Hero;
                            CScriptGameResourceObjectMovieBase speech_movie;
                            Game->StartMovieSequence("", speech_movie);
                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                            Game->FixMovieSequenceCamera(true);
                            RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_END", mymap, 0, 0, false, true);
                            if (newHighScore) {
                                SA_T;
                                mymap["ME"] = seh_me;
                                RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_HIGH", mymap, 0, 0, false, true);
                            }
                            mymap["ME"] = seh_me;
                            switch (grade) {
                            case 0:
                                if (PMasterData->GlobalSkillGrade != 7) {
                                    SA_T;
                                    RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_APLUS_PRIZE", mymap, 0, 0, false, true);
                                    Game->ClearThingHasInformation(Me);
                                } else {
                                    SA_T;
                                    RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_APLUS", mymap, 0, 0, false, true);
                                }
                                break;
                            case 1: RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_A", mymap, 0, 0, false, true); break;
                            case 2: RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_B", mymap, 0, 0, false, true); break;
                            case 3: RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_C", mymap, 0, 0, false, true); break;
                            case 4: RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_D", mymap, 0, 0, false, true); break;
                            case 5: RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_E", mymap, 0, 0, false, true); break;
                            case 6: RunCutsceneMacro("CS_GUILD_DEPARTURE_SKILL_TEST_F", mymap, 0, 0, false, true); break;
                            }
                            if (PMasterData->GlobalSkillGrade < 7 - grade) {
                                SA_T;
                                PMasterData->GlobalSkillGrade = 7 - grade;
                            }
                            Game->FixMovieSequenceCamera(false);
                        }
                        PMasterData->HeroTakingGuildTest = false;
                        Game->SetPlayerUsingRangedDummies(false);
                    }
                }
            }
        }
    }
}
