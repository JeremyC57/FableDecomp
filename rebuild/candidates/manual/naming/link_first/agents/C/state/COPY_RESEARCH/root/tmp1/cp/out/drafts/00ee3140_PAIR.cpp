// NScript::CV_TravellingHeroesScript::CTH_Whisper::Main() -- Whisper on her travelling-heroes visit: live while alive; past gameflow position 2100 drop the "TravHero Whisper" rumour and remove her; else give her information, keep her persistent and unpushable, sheathe her weapons, set her morph seed, take scripted control through the parent's seh_Rival; then each frame: when the hero hits her (not with a heal-life spell) or talks to her, drop any open conversation and the rumour, mark WhisperCutscenePlayed and play CS_TRAVHERO_WHISPERLEAVE / CS_TRAVHERO_WHISPERPUB; when the hero is between 1 and 5 units away face him and, every (rand()%30+30)*15 frames, say the next of the TEXT_QST_B14_WHISPERPUB_<n> lines (n cycles 1..3)
// Revisit: inline-depth -- byte-exact through the FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY opt-in (forceinline ctor in a #pragma inline_depth(0) region in CIsThingAlive.h); redo if a pragma-free form turns up (docs/pipeline/INLINE_DEPTH_REVISIT.md)
// Grade: RELOCATION_MATCH (1366 bytes)
// Shape: (1) the CIsThingAlive predicate ctor is expanded with its CScriptThing copy CALLED (0x004ABE90) while the by-value copy for SetIsPushableByHero(Me, false) is expanded: FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY + overlay opt-in FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY (FABLE_FORCEINLINE ctor under #pragma inline_depth(0)) + FABLE_RETAIL_CPREDICATEBASE_NOVTABLE (no base ctor call / vtable store); (2) FableWin statement forms: GetMasterData()->PostSavePosition (FableWin 0x03AC644A; overlay WHISPER_GETMASTERDATA) and the locals declared face_timer, talk_timer, line, conversation (FableWin init order 0x03AC668D..0x03AC66A2)
// Leaf: ?Main@CTH_Whisper@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE3140, 1366 bytes, thiscall, plain `ret` (two epilogue copies), frame 0x44.
// Identity (proven): Ego_r.pdb + FableWin.pdb ?Main@CTH_Whisper@CV_TravellingHeroesScript@NScript@@EAEXXZ; the single .rdata reference is
//   slot 1 of the CTH_Whisper entity vtable 0x012F4294 (slot 0 scalar dtor 0x00EE0220, slot 2 Init 0x00EE0200, slot 3 GetParentScript
//   0x00EE01F0, the class's landed labels).
// Callees: CIsThingAlive (vtable 0x012C32F0; ctor inline, dtor 0x00E241B0 called) + CScriptThing copy 0x004ABE90, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, ScriptedThingBase IsValid 0x00CD23B9 / Release 0x00CD2770, CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   CV_TravellingHeroesScript::PlayCutscene 0x00EE2DB0, IsDistanceBetweenThingsUnder 0x00CBE2FF / IsDistanceBetweenThingsOver 0x00CBE3EA
//   (__fastcall), GFIntToCharString 0x0099F830, operator+(const char*, const CCharString&) 0x0099F690, rand 0x00BFEB16 (MSVCR71);
//   CScriptThing slots 21 MsgIsHitBy, 27 MsgIsTalkedToBy, 41 MsgIsHitBySpecialAbilityFrom, 42 MsgIsHitByAnySpecialAbilityFrom;
//   CGameScriptInterfaceBase slots 7, 8, 70, 108, 360, 364-367, 475, 477, 479, 506, 719, 844.
// Strings: "TravHero Whisper" 0x012F4320, "SCRIPT_NAME_HERO" 0x0125D1C8, "CS_TRAVHERO_WHISPERLEAVE" 0x012F45D0,
//   "CS_TRAVHERO_WHISPERPUB" 0x012F45B8, "TEXT_QST_B14_WHISPERPUB_" 0x012F459C.
// Layout: engine/CV_TravellingHeroesScript.h CTH_Whisper (Ego_r.pdb, 0x1c): ParentClass +0x14, PMasterData +0x18 (PostSavePosition +4);
//   the parent's seh_Rival +0x48, WhisperCutscenePlayed +0x7c.
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_WHISPER_GETMASTERDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CTH_WHISPER_OVERRIDES
#include "engine/CV_TravellingHeroesScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_text.h"
#include "engine/EHeroAbility.h"
#include <stdlib.h>
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const NScript::CIsThingAlive& other) { return new NScript::CIsThingAlive(other); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_TravellingHeroesScript::CTH_Whisper::Main()
{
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
    if (IsActiveThreadTerminating())
        return;
    if (GetMasterData()->PostSavePosition > 2100) {
        if (IsActiveThreadTerminating())
            return;
        Game->RemoveRumourCategory("TravHero Whisper");
        Game->RemoveThing(Me, false, true);
        return;
    }
    Game->SetThingHasInformation(Me, false, true, false);
    Game->SetThingPersistent(Me, true);
    Game->SetIsPushableByHero(Me, false);
    Game->EntitySheatheWeapons(Me, false);
    Game->EntitySetAppearanceMorphSeed(Me, 1);
    {
        CV_TravellingHeroesScript& parent = ParentClass;
        if (parent.seh_Rival.IsValid())
            parent.seh_Rival.Release();
    }
    while (!Game->StartScriptingEntity(Me, ParentClass.seh_Rival, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    long face_timer = 0;
    long talk_timer = 0;
    long line = 0;
    long conversation = -1;
    while (!IsActiveThreadTerminating()) {
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
            (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            if (conversation != -1) {
                if (IsActiveThreadTerminating())
                    return;
                Game->RemoveConversation(conversation, false);
            }
            Game->RemoveRumourCategory("TravHero Whisper");
            ParentClass.WhisperCutscenePlayed = true;
            ParentClass.PlayCutscene("CS_TRAVHERO_WHISPERLEAVE");
        }
        else if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            if (conversation != -1) {
                if (IsActiveThreadTerminating())
                    return;
                Game->RemoveConversation(conversation, false);
            }
            Game->RemoveRumourCategory("TravHero Whisper");
            ParentClass.WhisperCutscenePlayed = true;
            ParentClass.PlayCutscene("CS_TRAVHERO_WHISPERPUB");
        }
        else if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 5.0f) && IsDistanceBetweenThingsOver(Me, Game->GetHero(), 1.0f)) {
            if (IsActiveThreadTerminating())
                return;
            if (talk_timer <= 0) {
                if (IsActiveThreadTerminating())
                    return;
                if (line > 3) {
                    if (IsActiveThreadTerminating())
                        return;
                    line = 1;
                }
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                conversation = Game->AddNewConversation(Me, false, false);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddLineToConversation(conversation, "TEXT_QST_B14_WHISPERPUB_" + GFIntToCharString(line), false, Me, Game->GetHero());
                ++line;
                talk_timer = (rand() % 30 + 30) * 15;
                face_timer = 15;
            }
            else if (face_timer <= 0) {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                face_timer = 15;
            }
        }
        --face_timer;
        --talk_timer;
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_TravellingHeroesScript::CTH_Whisper& other) { return new NScript::CV_TravellingHeroesScript::CTH_Whisper(other); }
}
