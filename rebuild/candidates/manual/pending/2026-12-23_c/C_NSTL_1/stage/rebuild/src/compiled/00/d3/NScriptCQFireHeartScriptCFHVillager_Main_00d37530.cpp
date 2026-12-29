// NScript::CQ_FireHeartScript::CFH_Villager::Main() -- a Fire Heart prisoner villager: leave at once if the hero already hit his group; otherwise take scripted control and, until the mission succeeds or his group is hit, mark his group when the hero hits him (plain hit, or a special ability other than 14), make his "_COMMENT_NEW" remark when the quest asks for it, and answer a talk with a paused "_ON_TALK" movie; when his group was hit run to the escape marker and fade out there (or vanish when he did not get within 16 units)
// Leaf: ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(0) round the one call in DestroyMembers -- ~CCountedPointer<CScriptGameResourceObjectMovieBase> 0x006E7AB0, which
//   Fable.exe calls at these sites. Without the region VC7.1 expands it and Main differs; with that destructor only declared Main is
//   equal, but the copy of ~CScriptGameResourceObjectMovieBase is not that of 0x006E7B80. A plain local movie object gives a wrong Main or a wrong copy too.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D37530, 1783 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CBaseObject ctor 0x0099A380 / dtor 0x0099A430, CBaseClass dtor 0x0099A2E0, scripted-thing handle IsValid
//   0x00CD23B9 / Release 0x00CD2770 / GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 /
//   MoveToPosition 0x007E72F0 / dtor 0x007E74D0, movie PImp dtor 0x006E7AB0 / out-of-line dtor 0x006E7B80, IsActiveThreadTerminating
//   0x00F35B30, GFIntToCharString 0x0099F830, operator+ 0x0099F690 / 0x0099F600, CCharString 0x0099EBF0 / 0x0099EAE0 / 0x0099E4C0,
//   GetSquaredDistanceBetweenThings 0x00CBE583, FadeOutAndKillEntity 0x00CBE716, operator delete 0x00BFE9BC; CGameScriptInterface slots 7, 8, 70,
//   108 RemoveThing, 264, 364-366, 370, 379; CScriptThing slots 6, 21, 27, 41, 42.
// Layout: Ego_r.pdb CFH_Villager (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_FireHeartScript),
//   PMasterData +0x18, MyID +0x1c. The parent's retail offsets do not follow the PDB (its maps/vectors are smaller in retail):
//   MissionSucceeded +0x49 (PDB +0x5d), the two "hero hit villagers" group flags +0x97/+0x98, the per-villager speak flags
//   (first word of a container) +0xec and the escape-marker CScriptThing +0x18c are taken from the code; names from the PDB.
// Naming wave 35: identity reg 00d35403 "FH_Villager" in 00d35090; Alloc 00d373d0; vtable 012cd01c slot 1; PDB ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@; refs=1; was under-qualified CFH_Villager::Main (wave3/labels_alloc.tsv); PDB ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CFH_Villager@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_FireHeartScript moved into NScript); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_FIREHEART_VILLAGER_PASS33
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/fable_script_fade.h"
#include "engine/CQ_FireHeartScript.h"
inline CScriptThing::~CScriptThing() {}
CCharString __fastcall GFIntToCharString(long value);                   // 0x0099F830
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
float __fastcall GetSquaredDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);   // 0x00CBE583
struct CMovieStorage { void* Words[4]; };              // raw frame storage of one movie handle (0x10 bytes)
FABLE_FORCEINLINE void DestroyMembers(CScriptGameResourceObjectMovieBase& movie)
{
#pragma inline_depth(0)   // retail calls ~CCountedPointer 0x006E7AB0 here instead of expanding it
    movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#pragma inline_depth()
    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
}

void NScript::CQ_FireHeartScript::CFH_Villager::Main()
{
    if ((MyID < 3 && ParentClass.HasHeroHitVillagersGroupOne) || (MyID >= 3 && ParentClass.HasHeroHitVillagersGroupTwo)) {
        if (IsActiveThreadTerminating())
            return;
        Game->RemoveThing(Me, false, true);
        return;
    }
    CScriptGameResourceObjectScriptedThingBase villager;
    if (villager.IsValid())
        villager.Release();
    while (!Game->StartScriptingEntity(Me, villager, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass.MissionSucceeded) {
        if (MyID < 3) {
            if (ParentClass.HasHeroHitVillagersGroupOne)
                break;
        } else if (ParentClass.HasHeroHitVillagersGroupTwo)
            break;
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            if (MyID < 3) {
                if (IsActiveThreadTerminating())
                    return;
                ParentClass.HasHeroHitVillagersGroupOne = true;
            } else {
                if (IsActiveThreadTerminating())
                    return;
                ParentClass.HasHeroHitVillagersGroupTwo = true;
            }
        } else if (ParentClass.ShouldVillagerSpeak[MyID]) {
            if (IsActiveThreadTerminating())
                return;
            CCharString line = "TEXT_QST_B01_VILLAGER" + GFIntToCharString(MyID) + "_COMMENT_NEW";
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, line, false, Me, Game->GetHero());
            ParentClass.ShouldVillagerSpeak[MyID] = false;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            CMovieStorage movieStorage;
            CScriptGameResourceObjectMovieBase& movie = *new (&movieStorage) CScriptGameResourceObjectMovieBase;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            bool alive = Game->GetHealth(villager.GetScriptThing()) > 0.0f;
            if (alive) {
                villager.Speak(Game->GetHero(), "TEXT_QST_B01_VILLAGER" + GFIntToCharString(MyID) + "_ON_TALK", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                while (villager.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        DestroyMembers(movie);
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();
                    return;
                }
            }
            game->PauseAllNonScriptedEntities(false);
            DestroyMembers(movie);
        }
    }
    if (IsActiveThreadTerminating())
        return;
    if ((MyID < 3 && ParentClass.HasHeroHitVillagersGroupOne) || (MyID >= 3 && ParentClass.HasHeroHitVillagersGroupTwo)) {
        if (IsActiveThreadTerminating())
            return;
        villager.MoveToPosition(ParentClass.VillagerEscapeMarker.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
        while (!villager.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        while (villager.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        if (GetSquaredDistanceBetweenThings(Me, ParentClass.VillagerEscapeMarker) <= 16.0f) {
            if (IsActiveThreadTerminating())
                return;
            FadeOutAndKillEntity(Me, 2.5f, true, true);
            return;
        }
    }
    Game->RemoveThing(Me, false, true);
}
