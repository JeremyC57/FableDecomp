// NScript::CQ_OpeningGraveyardSecretPassageScript::CGraveyardDemon::Main() -- the graveyard secret-passage demon door: take scripted control of Me, then until the door changes, each time the hero talks to it play a paused movie in which the demon speaks its first, second, then (every later time) third line
// Leaf: ?Main@CGraveyardDemon@CQ_OpeningGraveyardSecretPassageScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(0) round the one call in DestroyMembers -- ~CCountedPointer<CScriptGameResourceObjectMovieBase> 0x006E7AB0, which
//   Fable.exe calls at these sites. Without the region VC7.1 expands it and Main differs; with that destructor only declared Main is
//   equal, but the copy of ~CScriptGameResourceObjectMovieBase is not that of 0x006E7B80. A plain local movie object gives a wrong Main or a wrong copy too.
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DC3FC0, 1111 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CBaseObject ctor 0x0099A380 / dtor 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release 0x00CD2770 /
//   GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 / out-of-line dtor 0x007E74D0, movie PImp dtor
//   0x006E7AB0 / movie out-of-line dtor 0x006E7B80, CScriptThing copy 0x004ABE90 / dtor 0x004AA840, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, operator delete 0x00BFE9BC, CCharString 0x0099EBF0 / 0x0099EAE0; CGameScriptInterface slots 7, 8,
//   70 GetHero, 264 GetHealth, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities; CScriptThing slot 27 MsgIsTalkedToBy.
// Layout: Ego_r.pdb CGraveyardDemon (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CQ_OpeningGraveyardSecretPassageScript: DoorChange PDB +0x5d = retail +0x49, the usual 0x14 quest-script shift),
//   PMasterData +0x18, TimesSpoken +0x1c. Handle model as the landed CDF_ShineLight::Main 0x00E6EA30; movie as a
//   destructor-less view destroyed by hand (landed CTargetForKey::Main 0x00CE15E0): retail expands its destructor inline
//   on the normal path and at the in-loop exit, and calls the out-of-line copy at the after-loop exit.
// Naming wave 35: identity reg 00dc2ce8 "GraveyardDemon" in 00dc27c0; Alloc 00dc3ee0; vtable 012da540 slot 1; PDB ?Main@CGraveyardDemon@CQ_OpeningGraveyardSecretPassageScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGraveyardDemon::Main (wave3/labels_alloc.tsv); PDB ?Main@CGraveyardDemon@CQ_OpeningGraveyardSecretPassageScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGraveyardDemon@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_OpeningGraveyardSecretPassageScript moved into NScript); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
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
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
inline NScript::CIsThingAlive::~CIsThingAlive() {}
struct CMovieStorage { void* Words[4]; };              // raw frame storage of one movie handle (0x10 bytes)
inline void* operator new(unsigned int, void* where) { return where; }   // placement form: the handle is destroyed by hand
FABLE_FORCEINLINE void DestroyMembers(CScriptGameResourceObjectMovieBase& movie)
{
#pragma inline_depth(0)   // retail calls ~CCountedPointer 0x006E7AB0 here instead of expanding it
    movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#pragma inline_depth()
    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
}

void NScript::CQ_OpeningGraveyardSecretPassageScript::CGraveyardDemon::Main()
{
    CScriptGameResourceObjectScriptedThingBase demon;
    {
        NScript::CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (demon.IsValid())
        demon.Release();
    while (!Game->StartScriptingEntity(Me, demon, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass.DoorChange) {
        Game->NewScriptFrame();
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
            switch (TimesSpoken++) {
            case 0:
                if (Game->GetHealth(demon.GetScriptThing()) > 0.0f) {
                    demon.Speak(Game->GetHero(), "TEXT_QST_049_DEMON_DOOR_KEEPER_FIRST", GROUP_SELECT_NONE, false, true, false);
                    while (demon.IsPerformingScriptTask()) {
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
                break;
            case 1:
                if (Game->GetHealth(demon.GetScriptThing()) > 0.0f) {
                    demon.Speak(Game->GetHero(), "TEXT_QST_049_DEMON_DOOR_KEEPER_SECOND", GROUP_SELECT_NONE, false, true, false);
                    while (demon.IsPerformingScriptTask()) {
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
                break;
            default:
                if (Game->GetHealth(demon.GetScriptThing()) > 0.0f) {
                    demon.Speak(Game->GetHero(), "TEXT_QST_049_DEMON_DOOR_KEEPER_THIRD", GROUP_SELECT_NONE, false, true, false);
                    while (demon.IsPerformingScriptTask()) {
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
                break;
            }
            game->PauseAllNonScriptedEntities(false);
            DestroyMembers(movie);
        }
    }
    if (IsActiveThreadTerminating())
        return;
}
