// NScript::CQ_AmbushTradersScript::CAT_BanditAlly::SwitchBanditAllegience() -- the bandit turns on the hero: no information, no alliance, enemies in both directions, no health bar, no following
// Leaf: ?SwitchBanditAllegience@CAT_BanditAlly@CQ_AmbushTradersScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F079D0, length 162 bytes (+ int3 padding). Name: Ego_r.pdb.
// Callees: the game interface's slots 361 ClearThingHasInformation, 70 GetHero (four times), 600 EntityUnsetThingAsAllyOfThing (twice), 597
//   EntitySetThingAsEnemyOfThing (twice), 338 RemoveQuestInfoElement, 230 EntityStopFollowing, 235 EntitySetAsAllowedToFollowHero.
// Shape: the address of Me is formed once (edi); the vtable of each outer call is read into ebx before the inner GetHero call.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITALLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_AmbushTradersScript::CAT_BanditAlly::SwitchBanditAllegience()
{
    Game->ClearThingHasInformation(Me);
    Game->EntityUnsetThingAsAllyOfThing(Me, Game->GetHero());
    Game->EntityUnsetThingAsAllyOfThing(Game->GetHero(), Me);
    Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
    Game->EntitySetThingAsEnemyOfThing(Game->GetHero(), Me);
    Game->RemoveQuestInfoElement(BanditHealthBarID);
    Game->EntityStopFollowing(Me);
    Game->EntitySetAsAllowedToFollowHero(Me, false);
}
