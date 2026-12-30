// NScript::CQ_SummoningTheShipScript::CSTS_BriarRose::FollowHero(bool follow) -- Briar Rose drops her target and follows the hero, or stops following
// Leaf: ?FollowHero@CSTS_BriarRose@CQ_SummoningTheShipScript@NScript@@AAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DF2090, length 96 bytes. Name: Ego_r.pdb.
// Callees: the game interface's slots 452 ClearThingBestEnemyTarget, 70 GetHero, 229 EntityFollowThing (distance 1.0) and 230 EntityStopFollowing.
// Shape: the vtable of the outer call is read into ebx before the inner GetHero call.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SummoningTheShipScript.h"

void NScript::CQ_SummoningTheShipScript::CSTS_BriarRose::FollowHero(bool follow)
{
    if (follow) {
        Game->ClearThingBestEnemyTarget(Me);
        Game->EntityFollowThing(Me, Game->GetHero(), 1.0f, true);
    } else {
        Game->EntityStopFollowing(Me);
    }
}
