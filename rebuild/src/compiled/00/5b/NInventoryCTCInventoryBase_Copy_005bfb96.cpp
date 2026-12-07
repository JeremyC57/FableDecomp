// NInventory::CTCInventoryBase::Copy(const CTCBase& other) -- copies another inventory's state: selection state, serialised item lists,
//   confiscated items, def pointer and indices, open flag, display lists, then re-adds every non-empty item stack and copies the CTCBase part
// Leaf: ?Copy@CTCInventoryBase@NInventory@@UAEXABVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BFB96, 250 bytes, `ret 4` (vtable slot 12; the derived Copy overrides 0x00583A6D / 0x005CDC1C /
//   0x005F3DC6 call it qualified). Frame-pointer size TU: optimize("s", on).
// Callees: CCountedPointer<vector<NInventory::CItem> >::operator= 0x005C07E4, CCountedPointer<vector<CCharString> >::operator= 0x005C0800,
//   vector<NInventory::CItem>::operator= 0x005C1F42, vector<long>::operator= 0x00454886 (x2), GetAllNonEmptyInventoryItems 0x005BFA44 (on the
//   other inventory), AddInventoryItem 0x005BF4A3, CTCBase::Copy 0x006868D0, ~vector<NInventory::CItem> 0x005C1E30, the def's slot 1 on release.
// Shape: assignments in retail order; PDef through the inline CDefPointer operator= (old def released and zeroed, the new one add-ref'd when
//   set); the count is taken once (size(), finish loaded first) and the item pointer walks the 20-byte items while the count goes down in the
//   dead `other` slot; only items whose ItemType (+0) is positive are re-added.
// Port (agent DEF40, 2026-12-07; DEF38 NAME_FIXES, DEF39 HELD): onto engine/NInventory_CTCInventoryBase.h's complete-method model
//   (FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22, the landed OnSerialise 0x005BFD5E form) with the serialised pointers
//   (SERIALISED_PASS27), PDef (PDEF), ConfiscatedItems (CONFISCATED) and the display lists (new add-only MENUDISPLAYLISTS: Ego_r.pdb
//   vector<long>) typed. The self was the made-up ?Copy@CTCInventoryBase@NInventory@@UAEXPBV12@@Z (pointer parameter); the name is
//   Ego_r.pdb + FableWin.pdb ?Copy@CTCInventoryBase@NInventory@@UAEXABVCTCBase@@@Z. The made-up CItemVector / CSerialisedItemsPointer /
//   CSerialisedSelectedItemsPointer / CLongVector binders go: the calls bind the targets' selves (STLport / CCountedPointer spellings).
//   One stand-in kept: ConfiscatedItems is assigned through the row-local CItemVector (??4CItemVector@@QAEAAU0@ABU0@@Z, the self of the
//   landed row-local 0x005C1F42 and the binder of 0x006255B0); the STLport vector<NInventory::CItem>::operator= spelling would give
//   0x005C1F42 a second spelling until that row is ported (NAME_FIXES).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
template<> vector<long>& vector<long>::operator=(const vector<long>&);
}
struct CItemVector {                                   // stand-in for std::vector<NInventory::CItem>::operator= (0x005C1F42, row-local there)
    CItemVector& operator=(const CItemVector& other);
};
namespace NInventory {
void CTCInventoryBase::Copy(const CTCBase& base)
{
    const CTCInventoryBase& other = static_cast<const CTCInventoryBase&>(base);
    InventorySelectionState = other.InventorySelectionState;
    SerialisedItems = other.SerialisedItems;
    SerialisedSelectedItems = other.SerialisedSelectedItems;
    reinterpret_cast<CItemVector&>(ConfiscatedItems) = reinterpret_cast<const CItemVector&>(other.ConfiscatedItems);
    PDef = other.PDef;
    GlobalDefIndex = other.GlobalDefIndex;
    SelectedCategoryIndex = other.SelectedCategoryIndex;
    InventoryOpen = other.InventoryOpen;
    MenuDisplayListItem = other.MenuDisplayListItem;
    MenuDisplayListCategory = other.MenuDisplayListCategory;
    std::vector<CItem> items;
    other.GetAllNonEmptyInventoryItems(items, true);
    unsigned long count = items.size();
    std::vector<CItem>::iterator item = items.begin();
    for (unsigned long i = 0; i < count; ++i, ++item)
        if (item->ItemType > 0)
            AddInventoryItem(*item);
    CTCBase::Copy(other);
}
}
