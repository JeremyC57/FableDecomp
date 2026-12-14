// NInventory::CItem::AddItem(long, long, long) -- add items of a type
// NF93 (q11232): the local CPerItemData / CCountedPointer_PerItemData / CItem stand-ins replaced by engine/NInventory_CTCInventoryBase.h
//   (CItem, CPerItemData with its inline ctor, CCountedPointer<CPerItemData>): the ctor call 0x005C14A6 now binds
//   ??0CPerItemData@NInventory@@QAE@XZ (FableWin.pdb) and Reset 0x005C1946 the CCountedPointer<NInventory::CPerItemData> member.
// Callees (NF14): CDefinitionManager::GetDef<CThingBaseDef> const 0x0042AF3C, CDefClassBase::GetSubDef<CObjectAugmentationsDef> const
//   0x0042AF9E (its StatGetTypeName literal 0x0122FF9C is "CObjectAugmentationsDef"; was spelt GetSubDef<CAugmentationDef>).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
//   NF64 (round 7, q10648): the free stand-in `GetMaxNumberOfItems` is the static __fastcall CTCInventoryItem::GetMaxNumberOfItems (Ego_r.pdb / FableWin.pdb; the
//   NF59 self row defines it), declared by engine/CTCInventoryItem.h.
//   NF64 (round 7, q10639): the local vector<T> stand-in replaced by stlport/fable_containers.h; both members are vector<long> in Ego_r.pdb
//   (CObjectAugmentationsDef::InitialAugmentations, CPerItemData::Augmentations). resize kept out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE),
//   binding ?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z at 0x004428F0.
//   Same-TU body of GetSubDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
//   CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
//   Same-TU body of GetDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
//   CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/005bec92 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
