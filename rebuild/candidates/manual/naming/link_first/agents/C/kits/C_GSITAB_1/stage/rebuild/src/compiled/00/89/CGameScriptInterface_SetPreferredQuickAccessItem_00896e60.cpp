// CGameScriptInterface::SetPreferredQuickAccessItem(const CCharString&, long, long) const -- give the hero's inventory a preferred item, or take it away with a slot below 0
// Leaf: ?SetPreferredQuickAccessItem@CGameScriptInterface@@UBEXABVCCharString@@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00896E60, slot 312 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventory.h"

void CGameScriptInterface::SetPreferredQuickAccessItem(const CCharString& item_name, long context, long priority) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        CTCInventory* inventory;
        if (hero->GetTC(&inventory) && inventory) {
            if (priority > -1)
                inventory->AddContextSensitivePreferredItem(item_name, context, priority);
            else
                inventory->RemoveContextSensitivePreferredItem(item_name);
        }
    }
}
