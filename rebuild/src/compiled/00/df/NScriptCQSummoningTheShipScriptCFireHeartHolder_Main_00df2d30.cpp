// NScript::CQ_SummoningTheShipScript::CFireHeartHolder::Main() -- until the fire heart has been taken: each frame, when the hero uses the holder, play the (unnamed) movie sequence, pause the world, mark the heart taken, take the fire heart object from the hero, remove the holder's minimap marker and unpause; then idle until the script is done
// Leaf: ?Main@CFireHeartHolder@CQ_SummoningTheShipScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DF2D30, length 349 bytes (`ret`).
// Callees: IsActiveThreadTerminating @ 0x00F35B30, CCharString ctor/dtor @ 0x0099EBF0 / 0x0099EAE0, CScriptThing slot 20
//   MsgIsUsedBy(const CCharString&) (0x004AAB10), the movie handle's root ctor/dtor @ 0x0099A380 / 0x0099A430 and its PImp
//   counted-pointer dtor @ 0x006E7AB0 (vtables 0x01260EF4 / 0x0126008C); CGameScriptInterface slots 7 NewScriptFrame,
//   125 TakeObjectFromHero, 352 MiniMapRemoveMarker, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities.
// Layout (the CEntityScriptBase prefix of the landed entity scripts): vptr, Game +4, CScriptThing Me +8, the owning quest
//   script +0x14. Its flag at +0x50 is LighthouseStarted (Ego_r.pdb CQ_SummoningTheShipScript, retail = PDB - 0x14).
// Shape: the pause/unpause pair goes through one named copy of Game (edi); the movie handle is a block local whose
//   implicit destructor releases PImp out of line and then runs the inline base destructor (vptr store + root dtor).
// Naming wave 35: identity reg 00df1517 "FireHeartHolder" in 00df13a0; Alloc 00df2c20; vtable 012de2d4 slot 1; PDB ?Main@CFireHeartHolder@CQ_SummoningTheShipScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CFireHeartHolder::Main (wave3/labels_alloc.tsv); PDB ?Main@CFireHeartHolder@CQ_SummoningTheShipScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CFireHeartHolder@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_SummoningTheShipScript.h"

void NScript::CQ_SummoningTheShipScript::CFireHeartHolder::Main()
{
    while (!ParentClass.LighthouseStarted) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        bool used;
        {
            CCharString hero("SCRIPT_NAME_HERO");
            used = Me.MsgIsUsedBy(hero);
        }
        if (used) {
            if (IsActiveThreadTerminating())
                return;
            CScriptGameResourceObjectMovieBase movie;
            {
                CCharString name("");
                Game->StartMovieSequence(name, movie);
            }
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            ParentClass.LighthouseStarted = true;
            {
                CCharString fireHeart("OBJECT_LPDD_FIREHEART_01");
                Game->TakeObjectFromHero(fireHeart);
            }
            Game->MiniMapRemoveMarker(Me);
            game->PauseAllNonScriptedEntities(false);
        }
    }
    while (!IsActiveThreadTerminating())
        Game->NewScriptFrame();
}
