// CCreatureAction_UseWallMount::PerformAction -- Move a trophy between its mount and the creature's inventory.
// Leaf: ?PerformAction@CCreatureAction_UseWallMount@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_WALLMOUNT_PERFORM_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCONTEXTSENSITIVEITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_CLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWALLMOUNT_ATTACHOBJECT
#define FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM_ADDTOINVENTORY
#define FABLE_RETAIL_CTCINVENTORYITEM_GETBOUGHTPRICE
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK

#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_UseWallMount.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWallMount.h"
#include "engine/CTCTrophy.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CContextSensitiveItemDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerGui.h"

void CCreatureAction_UseWallMount::PerformAction()
{
    if (IS_THING_ALIVE(PObjectToUse)) {
        const CTCTargetingBase* ptc_targeting;
        if (PCreature->PeekTC(&ptc_targeting)) {
            CThing* ptargeted_thing = ptc_targeting->GetPTargetedThing();
            CTCWallMount* ptc_wall_mount;
            if (ptargeted_thing && ptargeted_thing->GetTC(&ptc_wall_mount)) {
                CTCCarrying* ptc_carrying = 0;
                PCreature->GetTC(&ptc_carrying);
                if (ptc_carrying) {
                    if (IS_THING_ALIVE(PObjectToUse)) {
                        const CTCTrophy* ptc_trophy = 0;
                        if (PObjectToUse->PeekTC(&ptc_trophy) && !ptc_trophy->IsMountable())
                            return;
                    }
                    bool used_wall_mount = false;
                    bool object_already_there = ptc_wall_mount->HasObjectAttached();
                    if (object_already_there) {
                        used_wall_mount = true;
                        CThing* thing_on_mount = ptc_wall_mount->GetObjectAttached();
                        CTCInventoryItem* ptc_inventory_item = 0;
                        if (thing_on_mount->GetTC(&ptc_inventory_item)) {
                            NInventory::CTCInventoryBase* ptc_inventory;
                            PCreature->GetTC(ptc_inventory_item->GetInventoryType(), &ptc_inventory);
                            if (!ptc_inventory->IsSpaceInInventoryForItem(thing_on_mount->GetDefGlobalIndex())) {
                                CPlayerGui::Get().GetSubtitleRenderer().SetText(PCreature->PeekComponent().PeekCutSceneMainFont(),
                                    "You don't have room in your inventory for this item!", 0, 3.0f, false, true);
                            } else {
                                long bought_for_price = 0;
                                CThing* sanity_check = ptc_wall_mount->UnattachObject(&bought_for_price);
                                (void)sanity_check;
                                ptc_inventory_item->AddToInventory(*ptc_inventory, false, true, bought_for_price, false, false);
                            }
                        } else {
                            ptc_wall_mount->UnattachObject(0);
                        }
                    }
                    object_already_there = ptc_wall_mount->HasObjectAttached();
                    if (!object_already_there && ptargeted_thing != PObjectToUse) {
                        used_wall_mount = true;
                        CDefPointer<const CContextSensitiveItemDef> context_sensitive_def;
                        if (PObjectToUse->GetPBaseDef().Get() &&
                            PObjectToUse->GetPBaseDef()->GetSubDef(&context_sensitive_def) &&
                            context_sensitive_def->Type == CONTEXT_SENSITIVE_TROPHY) {
                            CTCInventoryItem* ptc_inventory_item;
                            long bought_for_amount = 0;
                            if (PObjectToUse->GetTC(&ptc_inventory_item) && ptc_inventory_item->GetPInventory()) {
                                bought_for_amount = ptc_inventory_item->GetBoughtPrice();
                                ptc_inventory_item->RemoveFromInventory();
                            }
                            ptc_wall_mount->AttachObject(*PObjectToUse, bought_for_amount);
                            PObjectToUse->SetInLimbo(false);
                        }
                    }
                    if (!used_wall_mount) {
                        CPlayerGui::Get().GetSubtitleRenderer().SetText(PCreature->PeekComponent().PeekCutSceneMainFont(),
                            "TEXT_GUI_TROPHY_MOUNTING_HELP", 10, 0.0f, false, true);
                    }
                }
            }
        }
    }
}
