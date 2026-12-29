// NScript::CQ_WizardBattleScript::CHKC_VillagerScreamer::Main() -- a Heroes' Killer Chapel (wizard battle) villager: take scripted control and offer information; until the villagers turn on the hero, each time the hero talks to it play a paused movie with its hint line; then, unless the maze is defeated, spawn a CREATURE_SCREAMER_01 at its position, set it on the hero and remove Me
// Leaf: ?Main@CHKC_VillagerScreamer@CQ_WizardBattleScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(0) round the one call in DestroyMembers -- ~CCountedPointer<CScriptGameResourceObjectMovieBase> 0x006E7AB0, which
//   Fable.exe calls at these sites. Without the region VC7.1 expands it and Main differs; with that destructor only declared Main is
//   equal, but the copy of ~CScriptGameResourceObjectMovieBase is not that of 0x006E7B80. A plain local movie object gives a wrong Main or a wrong copy too.
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1B1F0, 1131 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: as the matched CGraveyardDemon::Main 0x00DC3FC0 (handle, movie, filter, CCharString), plus CGameScriptInterface slots 91
//   CreateCreature, 108 RemoveThing, 360 SetThingHasInformation, 451 GiveThingBestEnemyTarget; CScriptThing slot 6 GetPos.
// Layout: Ego_r.pdb CHKC_VillagerScreamer (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CQ_WizardBattleScript: VillagersTurnOnHero PDB +0x5c = retail +0x48, MazeDefeated PDB +0x63 = retail +0x4f),
//   PMasterData +0x18, CurrentAlpha +0x1c. Movie as a destructor-less view destroyed by hand (inline at the in-loop exit and
//   the normal path, out of line after the loop), handle destructor always out of line.
// Naming wave 35: identity reg 00e1a9e1 "HKC_VillagerScreamer" in 00e1a990; Alloc 00e1b100; vtable 012e1018 slot 1; PDB ?Main@CHKC_VillagerScreamer@CQ_WizardBattleScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CHKC_VillagerScreamer::Main (wave3/labels_alloc.tsv); PDB ?Main@CHKC_VillagerScreamer@CQ_WizardBattleScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHKC_VillagerScreamer@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_WizardBattleScript moved into NScript); same bytes.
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

namespace NScript {
class CQ_WizardBattleScript {
public:
    unsigned char _pad[0x48];
    bool VillagersTurnOnHero;                           // +0x48 (PDB +0x5c)
    unsigned char _pad2[0x4f - 0x49];
    bool MazeDefeated;                                  // +0x4f (PDB +0x63)
public:
    class CHKC_VillagerScreamer;     // the entity class below (naming wave 35)
};
}
using NScript::CQ_WizardBattleScript;
namespace NScript {
class CQ_WizardBattleScript::CHKC_VillagerScreamer : public CEntityScriptBase {
public:
    CQ_WizardBattleScript* ParentClass;                 // +0x14
    void*                  PMasterData;                 // +0x18
    long                   CurrentAlpha;                // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CHKC_VillagerScreamer@CQ_WizardBattleScript@NScript@@EAEXXZ
};
}

void NScript::CQ_WizardBattleScript::CHKC_VillagerScreamer::Main()
{
    {
        NScript::CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase villager;
    if (villager.IsValid())
        villager.Release();
    while (!Game->StartScriptingEntity(Me, villager, SCRIPT_AI_PRIORITY_MEDIUM)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetThingHasInformation(Me, false, true, false);
    while (!ParentClass->VillagersTurnOnHero) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            if (villager.IsValid())
                villager.Release();
            while (!Game->StartScriptingEntity(Me, villager, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            CMovieStorage movieStorage;
            CScriptGameResourceObjectMovieBase& movie = *new (&movieStorage) CScriptGameResourceObjectMovieBase;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            if (Game->GetHealth(villager.GetScriptThing()) > 0.0f) {
                villager.Speak(Game->GetHero(), "TEXT_QST_075_VILLAGER_HINT", GROUP_SELECT_NONE, false, true, false);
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
            if (villager.IsValid())
                villager.Release();
            while (!Game->StartScriptingEntity(Me, villager, SCRIPT_AI_PRIORITY_LOW)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
    }
    if (IsActiveThreadTerminating())
        return;
    if (ParentClass->MazeDefeated)
        return;
    if (IsActiveThreadTerminating())
        return;
    {
        CScriptThing screamer = Game->CreateCreature("CREATURE_SCREAMER_01", Me.GetPos(), "SpawnedScreamer", true);
        Game->GiveThingBestEnemyTarget(screamer, Game->GetHero());
        Game->RemoveThing(Me, false, true);
    }
}
