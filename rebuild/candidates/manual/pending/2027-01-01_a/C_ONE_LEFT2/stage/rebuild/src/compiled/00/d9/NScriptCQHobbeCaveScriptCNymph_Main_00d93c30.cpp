// NScript::CQ_HobbeCaveScript::CNymph::Main() -- the water nymph of the Hobbe Cave quest: alive predicate, scripted, hero faction and information marker; each frame: hit by the hero (any attack or ability but the heal spell) or two bandit hits turn her hostile for good (line, monster faction, red health bar, NymphAngry); one bandit hit earns a warning; the entrance cut-scene (once, hero near the radius marker) and every later talk ask for a sacrifice among the hero's followers (never the bodyguard, the bandit first), which releases the boy
// Leaf: ?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Inline-budget: the CIsThingAlive temporary's dtor is FABLE_FORCEINLINE under `#pragma inline_depth(1)` (retail expands it at 0x00D93C6D: the vptr store, then the out-of-line ~CScriptThing 0x004AA840 call), the landed idiom of 0x00D92940 CGranny::Main / 0x00DA71E0. CBasicString<char>::operator==(const char*) is FABLE_FORCEINLINE at depth 1 (header block FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27 with FABLE_RETAIL_CBASICSTRING_COMPARE_BODY): retail expands the equality and calls the 40-byte Compare 0x00411570 (0x00D942B9), and the standalone 0x004115A0 copy stays the 88-byte body; the landed idiom of 0x00E01900.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D93C30, 7386 bytes (`ret` at 0x00D95909, next start 0x00D95910 CJames::Main), private virtual thiscall (entity vtable 0x012D5A00 slot 1), frame 0x208, no EH frame.
// Identity: Ego_r.pdb 0x00DBC240 (register_scripts.obj) + FableWin.pdb 0x037CBE50 ?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ; slot 1 of the vtable 0x012D5A00 the landed
//   Alloc 0x00D8FE30 stores (0 ??_G 0x00D8FF80, 2 Init 0x00D8FEE0, 3 GetParentScript 0x00D8FED0, 4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail 0x00D8FEF0).
// Layout: Ego_r.pdb CNymph (32 bytes): ParentClass +0x14, PMasterData +0x18, AttackWarning +0x1C (header opt-in FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN);
//   GetMasterData is FableWin.pdb 0x037CBE30 (inline in retail). Quest members as engine/CQ_HobbeCaveScript.h.
// Shape (FableWin 0x037CBE50, Debug): the frame loop is `if (false) {} else for (;; NewScriptFrame())` with the terminate check first (donor 0x037CC055
//   `xor ecx,ecx ; je`, bottom `jmp 0x037CC060`, dead terminate check after it at 0x037CFA91); the hostile arms are inside the loop and end in
//   `while (true) { frame; check }` (donor 0x037CC442 `mov eax,1 ; test eax,eax`); both follower loops have the same `if (false) {} else for` head
//   (donor 0x037CCEF9 and 0x037CE3F5 `xor ecx,ecx ; je`) and set `found` before they copy the follower (donor 0x037CD1D1 / 0x037CE59A).
//   The name tests are CCharString == text (donor ??8CCharString@@QBE_NPBD@Z), expanded in retail to the empty-string compare or
//   CBasicString<char>::Compare 0x00411570 == 0 (0x00D942B9; opt-ins FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO and the two on line 3).
// Local names: seh_me / seh_Hero / seh_James / mymap / speech_movie / PauseMyEntitiesPlease as the landed script rows; followers, sacrifice, found,
//   answer, conversation, effect and the NY_ macro names are descriptive (the script macros of the original source are not in any PDB).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
// Map of the scene things (map<CCharString,CScriptGameResourceObjectScriptedThingBase>): _M_erase 0x00CD344A and operator[] 0x00CD3D2E are declared only, so the row calls the one body that Fable.exe has (size code; _M_erase calls ~pair 0x00CD27B4).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_SCRIPT_GETDISTANCEBETWEENTHINGS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum ETextGroupSelectionMethod { GROUP_SELECT_NONE=0, GROUP_SELECT_RANDOM=1, GROUP_SELECT_RANDOM_NO_REPEAT=2, GROUP_SELECT_SEQUENTIAL=3, GROUP_SELECT_FIRST_ONLY=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
extern CDefPointer<const CScriptDef> pGlobalScriptDef;   // 0x0143E90C
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
#pragma inline_depth(1)
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
#define NY_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define NY_HERO "SCRIPT_NAME_HERO"
#define NY_HIT_BY_HERO (Me.MsgIsHitBy(NY_HERO) || (Me.MsgIsHitByAnySpecialAbilityFrom(NY_HERO) && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, NY_HERO)))
#define NY_LINE(text) { \
        long conversation = Game->AddNewConversation(Me, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, text, false, Me, Game->GetHero()); \
    }
#define NY_SAY(text) \
    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) { \
        seh_me.Speak(Game->GetHero(), text, GROUP_SELECT_NONE, false, true, false); \
        while (seh_me.IsPerformingScriptTask()) { \
            Game->NewScriptFrame(); \
            NY_T; \
        } \
        NY_T; \
    }
#define NY_ASK(answer) \
    Game->GiveHeroYesNoQuestion("TEXT_QST_036_NYMPH_QUESTION_10", "TEXT_OBJECT_HERO_ANSWER_YES", "TEXT_OBJECT_HERO_ANSWER_NO", "", true); \
    long answer = Game->MsgIsQuestionAnsweredYesOrNo(); \
    while (answer < 0) { \
        Game->NewScriptFrame(); \
        NY_T; \
        answer = Game->MsgIsQuestionAnsweredYesOrNo(); \
    } \
    NY_T
#define NY_SACRIFICE_START \
    Game->EntityStopFollowing(sacrifice); \
    Game->SetEntityAsRegionFollowing(Game->GetHero(), sacrifice, false); \
    NY_SAY("TEXT_QST_036_NYMPH_ANSWERED_YES") \
    ParentClass->ReleaseBrat = true; \
    Game->ClearThingHasInformation(Me); \
    GetMasterData()->HobbeCaveInnocentSacrificed = 2;
#define NY_TELEPORT_SACRIFICE \
    Game->EntitySetAsAllowedToFollowHero(sacrifice, false); \
    Game->CreateEffect("HERO_TELEPORT_DISSAPEAR", sacrifice.GetPos(), "", 0.0f, false, false); \
    Game->EntityTeleportToThing(sacrifice, Game->GetThingWithScriptName("FollowerSacrificePos"), false); \
    Game->NewScriptFrame(); \
    NY_T; \
    CScriptThing effect = Game->CreateEffect("HERO_TELEPORT_APPEAR", sacrifice.GetPos(), "", 0.0f, false, false); \
    Game->GiveHeroExperience(pGlobalScriptDef->HC_SacrificeToNymphExperienceGain); \
    Game->GiveHeroMorality(pGlobalScriptDef->HC_SacrificeToNymphMoralityLoss); \
    Game->Pause(0.4f); \
    Game->RemoveThing(effect, false, true);
#define NY_CAMERA \
    CScriptGameResourceObjectMovieBase speech_movie; \
    Game->StartMovieSequence("", speech_movie); \
    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game); \
    Game->FixMovieSequenceCamera(true); \
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false); \
    Game->Pause(1.0f); \
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), true); \
    Game->NewScriptFrame(); \
    Game->CameraUseCameraPoint("CAM_NYMPH", Me, -1.0f, 0, -1);
#define NY_ANGRY_LINE(text) \
    NY_T; \
    NY_LINE(text) \
    Game->ClearThingHasInformation(Me); \
    Game->EntitySetInFaction(Me, "FACTION_MONSTERS");
#define NY_ANGRY_BAR Game->AddQuestInfoBarHealth(Me, CRGBColour(255, 0, 0, 255), "HUD_QUEST_ICON_NYMPH_WATER", 1.0f);
#define NY_ANGRY_END \
    seh_me.Release(); \
    while (true) { \
        Game->NewScriptFrame(); \
        NY_T; \
    } \
    NY_T;

void NScript::CQ_HobbeCaveScript::CNymph::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    NY_T;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game->StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        NY_T;
    }
    NY_T;
    Game->EntitySetInFaction(Me, "FACTION_HERO");
    Game->SetThingHasInformation(Me, false, true, false);
    if (false) {} else for (;; Game->NewScriptFrame()) {   // FableWin 0x037CC055 xor ecx,ecx; je
        NY_T;
        if (NY_HIT_BY_HERO) {
            NY_ANGRY_LINE("TEXT_QST_036_NYMPH_ON_HIT_10")
            NY_ANGRY_BAR
            ParentClass->NymphAngry = true;
            NY_ANGRY_END
        }
        if (ParentClass->BanditHitCount == 1 && !AttackWarning) {
            NY_T;
            NY_LINE("TEXT_QST_036_NYMPH_ON_HIT_BANDIT_10")
            AttackWarning = true;
        }
        if (ParentClass->BanditHitCount > 1) {
            NY_ANGRY_LINE("TEXT_QST_036_NYMPH_ON_HIT_BANDIT_20")
            ParentClass->NymphAngry = true;
            NY_ANGRY_BAR
            NY_ANGRY_END
        }
        if (!ParentClass->DoneIntro && IsDistanceBetweenThingsUnder(Game->GetHero(), Game->GetThingWithScriptName("M_HC_HeroRadiusCheck"), 4.0f)) {
            NY_T;
            ParentClass->BratInCutscene = true;
            CScriptGameResourceObjectScriptedThingBase seh_Hero;
            CScriptGameResourceObjectScriptedThingBase seh_James;
            Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            Game->StartScriptingEntity(Game->GetThingWithScriptName("James"), seh_James, SCRIPT_AI_PRIORITY_HIGHEST);
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->NewScriptFrame();
            NY_T;
            Game->NewScriptFrame();
            NY_T;
            Game->NewScriptFrame();
            NY_T;
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["Hero"] = seh_Hero;
            mymap["James"] = seh_James;
            mymap["Nymph"] = seh_me;
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_HOBBECAVE_ENTRANCE", mymap, 0, 0, false, true);
            seh_James.Release();
            if (!ParentClass->ReleaseBrat) {
                NY_T;
                std::vector<CScriptThing> followers;
                Game->GetFollowingEntityList(Game->GetHero(), followers);
                CScriptThing sacrifice;
                bool found = false;
                if (false) {} else for (unsigned long i = 0; i < followers.size(); ++i) {   // FableWin 0x037CCEF9 / 0x037CE3F5 xor ecx,ecx; je
                    NY_T;
                    if (ScriptTextEquals(CCharString(followers[i].GetName()), "BodyGuard")) {
                        NY_T;
                        found = false;
                    } else if (ScriptTextEquals(CCharString(followers[i].GetName()), "BanditSacrifice")) {
                        NY_T;
                        found = true;
                        sacrifice = followers[i];
                        break;
                    } else if (!found) {
                        NY_T;
                        found = true;
                        sacrifice = followers[i];
                    }
                }
                NY_T;
                if (found) {
                    NY_T;
                    NY_ASK(answer);
                    if (answer == 1) {
                        NY_T;
                        NY_SACRIFICE_START
                        if (CCharString(sacrifice.GetName()) != "BanditSacrifice") {
                            NY_T;
                            NY_TELEPORT_SACRIFICE
                            if (Game->EntityGetSex(sacrifice) == 1) {
                                NY_T;
                                Game->PlaySoundOnThing(sacrifice, "SND_SACRIFICEWHIMPERMALE");
                            } else {
                                NY_T;
                                Game->PlaySoundOnThing(sacrifice, "SND_SACRIFICEWHIMPERFEMALE");
                            }
                        }
                        Game->ActivateQuest("Q_HobbeCaveBarrier");
                    } else {
                        NY_T;
                        NY_SAY("TEXT_QST_036_NYMPH_ANSWERED_NO")
                    }
                }
            }
            Game->FixMovieSequenceCamera(false);
            ParentClass->BratInCutscene = false;
            ParentClass->DoneIntro = true;
        }
        if (Me.MsgIsTalkedToBy(NY_HERO)) {
            NY_T;
            if (!ParentClass->ReleaseBrat) {
                NY_T;
                std::vector<CScriptThing> followers;
                Game->GetFollowingEntityList(Game->GetHero(), followers);
                CScriptThing sacrifice;
                bool found = false;
                if (false) {} else for (unsigned long i = 0; i < followers.size(); ++i) {   // FableWin 0x037CCEF9 / 0x037CE3F5 xor ecx,ecx; je
                    NY_T;
                    if (ScriptTextEquals(CCharString(followers[i].GetName()), "BodyGuard")) {
                        NY_T;
                        found = false;
                    } else {
                        NY_T;
                        found = true;
                        sacrifice = followers[i];
                        break;
                    }
                }
                NY_T;
                NY_CAMERA
                NY_SAY("TEXT_QST_036_NYMPH_WANTS_SACRIFICE")
                if (found) {
                    NY_T;
                    NY_ASK(answer);
                    if (answer == 1) {
                        NY_T;
                        NY_SACRIFICE_START
                        if (CCharString(sacrifice.GetName()) != "BanditSacrifice") {
                            NY_T;
                            NY_TELEPORT_SACRIFICE
                            long conversation = Game->AddNewConversation(sacrifice, false, false);
                            Game->AddPersonToConversation(conversation, Game->GetHero());
                            Game->AddLineToConversation(conversation, "TEXT_QST_036_SACRIFICE_WHIMPER_10", false, sacrifice, Game->GetHero());
                        }
                        Game->ActivateQuest("Q_HobbeCaveBarrier");
                    } else {
                        NY_T;
                        NY_SAY("TEXT_QST_036_NYMPH_ANSWERED_NO")
                    }
                }
                Game->FixMovieSequenceCamera(false);
            } else {
                NY_T;
                NY_CAMERA
                NY_SAY("TEXT_QST_036_NYMPH_ALREADY_REPLACED_10")
                Game->FixMovieSequenceCamera(false);
            }
        }
    }
    NY_T;
}
