// NScript::CQ_BanditCampScript::CGate1GuardInner::Main() -- the inner guard at the bandit camp's first gate: take scripted control of Me, then every frame while Gate1 is open: when the hero talks to him play a paused movie with the "bandit aside" line; once the outer gate guards were attacked, or the hero hits him (plain hit, or any special ability other than ability 14), play the "attacked" movie, flag the attack and fight the hero for good
// Leaf: ?Main@CGate1GuardInner@CQ_BanditCampScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(0) round the one call in DestroyMembers -- ~CCountedPointer<CScriptGameResourceObjectMovieBase> 0x006E7AB0, which
//   Fable.exe calls at these sites. Without the region VC7.1 expands it and Main differs; with that destructor only declared Main is
//   equal, but the copy of ~CScriptGameResourceObjectMovieBase is not that of 0x006E7B80. A plain local movie object gives a wrong Main or a wrong copy too.
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D02B80, 1489 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CBaseObject ctor 0x0099A380 / dtor 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release 0x00CD2770 /
//   GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 / out-of-line dtor 0x007E74D0, movie PImp dtor
//   0x006E7AB0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840, SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30,
//   CCharString 0x0099EBF0 / 0x0099EAE0; CGameScriptInterface slots 7, 8, 70 GetHero, 72 GetThingWithScriptName, 264 GetHealth,
//   370 StartMovieSequence, 379 PauseAllNonScriptedEntities, 451 GiveThingBestEnemyTarget; CScriptThing slots 21/27/41/42.
// Layout: Ego_r.pdb CGate1GuardInner (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CQ_BanditCampScript: AttackedOuterGateGuards PDB +0x5c = retail +0x48, Gate1Open PDB +0x5d = retail +0x49, the usual
//   0x14 quest-script shift), PMasterData +0x18. Movie model as CGraveyardDemon::Main 0x00DC3FC0 (destroyed inline everywhere).
// Naming wave 35: identity reg 00d00ba0 "Gate1GuardInner" in 00d00af0; Alloc 00d02a70; vtable 012c8850 slot 1; PDB ?Main@CGate1GuardInner@CQ_BanditCampScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGate1GuardInner::Main (wave3/labels_alloc.tsv); PDB ?Main@CGate1GuardInner@CQ_BanditCampScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGate1GuardInner@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_BanditCampScript moved into NScript); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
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
#include "engine/CIsThingAlive.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
inline NScript::CIsThingAlive::~CIsThingAlive() {}
#include "engine/CQ_BanditCampScript.h"
struct CMovieStorage { void* Words[4]; };              // raw frame storage of one movie handle (0x10 bytes)
inline void* operator new(unsigned int, void* where) { return where; }   // placement form: the handle is destroyed by hand
FABLE_FORCEINLINE void DestroyMembers(CScriptGameResourceObjectMovieBase& movie)
{
#pragma inline_depth(0)   // retail calls ~CCountedPointer 0x006E7AB0 here instead of expanding it
    movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#pragma inline_depth()
    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
}

class NScript::CQ_BanditCampScript::CGate1GuardInner : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_BanditCampScript& ParentClass;                   // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // PDB ?Main@CGate1GuardInner@CQ_BanditCampScript@NScript@@EAEXXZ
};

void NScript::CQ_BanditCampScript::CGate1GuardInner::Main()
{
    {
        NScript::CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase guard;
    if (guard.IsValid())
        guard.Release();
    while (!Game->StartScriptingEntity(Me, guard, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing outerGuard = Game->GetThingWithScriptName("Gate1GuardOuter");
    if (IsActiveThreadTerminating())
        return;
    for (;;) {
        if (!ParentClass.Gate1Open) {
            if (IsActiveThreadTerminating())
                return;
        } else {
            if (IsActiveThreadTerminating())
                return;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating())
                    return;
                CMovieStorage movieStorage;
                CScriptGameResourceObjectMovieBase& movie = *new (&movieStorage) CScriptGameResourceObjectMovieBase;
                Game->StartMovieSequence("", movie);
                CGameScriptInterfaceBase* game = Game;
                game->PauseAllNonScriptedEntities(true);
                if (Game->GetHealth(guard.GetScriptThing()) > 0.0f) {
                    guard.Speak(Game->GetHero(), "TEXT_QST_009_BANDIT1B_ASIDE", GROUP_SELECT_NONE, false, true, false);
                    while (guard.IsPerformingScriptTask()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) {
                            game->PauseAllNonScriptedEntities(false);
                            DestroyMembers(movie);
                            return;
                        }
                    }
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        DestroyMembers(movie);
                        return;
                    }
                }
                game->PauseAllNonScriptedEntities(false);
                DestroyMembers(movie);
            }
            if (ParentClass.AttackedOuterGateGuards) {
                if (IsActiveThreadTerminating())
                    return;
                Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
                if (guard.IsValid())
                    guard.Release();
                for (;;) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
            }
            if (!ParentClass.AttackedOuterGateGuards
                && (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                    || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                        && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))) {
                if (IsActiveThreadTerminating())
                    return;
                CMovieStorage movieStorage;
                CScriptGameResourceObjectMovieBase& movie = *new (&movieStorage) CScriptGameResourceObjectMovieBase;
                Game->StartMovieSequence("", movie);
                CGameScriptInterfaceBase* game = Game;
                game->PauseAllNonScriptedEntities(true);
                if (Game->GetHealth(guard.GetScriptThing()) > 0.0f) {
                    guard.Speak(Game->GetHero(), "TEXT_QST_009_BANDIT1B_ATTACKED_NEW", GROUP_SELECT_NONE, false, true, false);
                    while (guard.IsPerformingScriptTask()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) {
                            game->PauseAllNonScriptedEntities(false);
                            DestroyMembers(movie);
                            return;
                        }
                    }
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        DestroyMembers(movie);
                        return;
                    }
                }
                game->PauseAllNonScriptedEntities(false);
                DestroyMembers(movie);
                ParentClass.AttackedOuterGateGuards = true;
                Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
                if (guard.IsValid())
                    guard.Release();
                for (;;) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
            }
        }
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
}
namespace {
// Emission helper: with a direct call to the destructor in the unit VC7.1 writes the implicit one, and the deleting one with it expanded, as their homes 0x006E7B80 and 0x006E7BD0 have them.
// 0x006E7B80 has the global function of this name and type.
void DestroyOne(CScriptGameResourceObjectMovieBase* movie)
{
    movie->CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();
}
}
