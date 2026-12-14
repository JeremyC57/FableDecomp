#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA_CTOR
#define FABLE_RETAIL_NINVENTORY_CITEM_ADDITEM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_INVENTORY_ITEM_CACHE_STORAGE_PASS33
// Flags: /Os
// Leaf: ?AddItem@CItem@NInventory@@QAEXJJJ@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF349: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CINVENTORYITEMDEF
#define FABLE_RETAIL_CINVENTORYITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYITEM_GETMAXNUMBEROFITEMS
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryItem.h"

#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CObjectAugmentationsDef.h"

template<> inline bool CDefClassBase::GetSubDef<CObjectAugmentationsDef>(CDefPointer<const CObjectAugmentationsDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CObjectAugmentationsDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}

void NInventory::CItem::AddItem(long itemType, long number, long price)
{
    if (!NumberOfItems) {
        AverageBoughtPrice = 0;
        if (CTCInventoryItem::IsWeapon(itemType)) {
            PPerItemData.Reset(new CPerItemData);
            CDefPointer<const CThingBaseDef> thing;
            CGameDefinitionManager::Get().GetDef(itemType, &thing);
            CDefPointer<const CObjectAugmentationsDef> augmentation;
            if (thing->GetSubDef(&augmentation)) {
                long slots = augmentation->NumberOfSlots;
                PPerItemData->Augmentations.resize(slots, 0);
                for (unsigned long i = 0; i < augmentation->InitialAugmentations.size() && i < PPerItemData->Augmentations.size(); ++i)
                    PPerItemData->Augmentations[i] = augmentation->InitialAugmentations[i];
            }
        }
    }
    ItemType = itemType;
    long room = CTCInventoryItem::GetMaxNumberOfItems(itemType) - NumberOfItems;
    long added = std::min(number, room);
    if (price != -1) {
        AverageBoughtPrice = AverageBoughtPrice * NumberOfItems + added * price;
        NumberOfItems += added;
        AverageBoughtPrice /= NumberOfItems;
    } else {
        NumberOfItems += added;
    }
}
