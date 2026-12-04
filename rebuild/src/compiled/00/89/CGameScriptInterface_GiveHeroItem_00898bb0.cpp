// Leaf: ?GiveHeroItem@CGameScriptInterface@@UBEXABVCScriptThing@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingObject.h"
#include "engine/ThingAlive.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CTCHeroReceiveItems.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

// Original scripting interface slot 123. Both original executables name this const virtual method.
void CGameScriptInterface::GiveHeroItem(const CScriptThing& item) const
{
    if (!item.IsAlive())
        return;
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (!IS_THING_ALIVE(hero))
        return;
    CTCHeroReceiveItems* receive;
    hero->GetTC(&receive);
    CThingObject* received_item = static_cast<CThingObject*>(item.GetPThing());
    receive->GiveItem(*received_item, false);
}
