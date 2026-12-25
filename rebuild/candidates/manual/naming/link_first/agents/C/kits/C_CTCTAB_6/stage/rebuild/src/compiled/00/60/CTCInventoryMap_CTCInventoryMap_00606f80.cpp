// CTCInventoryMap::~CTCInventoryMap() -- drop the map component and list pointers, delete the owned UI components unless this is the inventory screen, then destroy the members in reverse and both bases
// Leaf: ??1CTCInventoryMap@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00606F80, 937 bytes, thiscall, tail jump into ~CTCInventoryBase 0x005C00A0 (speed TU:
//   `lea esp,[esp]` loop heads, `add esp,4` after free).
// Identity: FableWin.pdb / Ego_r.pdb ??1CTCInventoryMap@@UAE@XZ: slot 0 of vtable 0x01257A9C (RTTI CTCInventoryMap) is the
//   deleting destructor 0x00619F50, whose body calls this; the vtables stored here (0x01257A9C at +0, 0x01257A84 at +0x130)
//   are the two the landed constructor 0x00606D20 stores, and every member touched is the PDB CTCInventoryMap layout shifted
//   for the 0x130-byte retail NInventory::CTCInventoryBase. The catalog's "CTCActionUseBuyOrSteal_dtor" is propagated.
// Callees: NUISystem::CComponent deleting destructor (slot 0, `push 1`), memmove 0x00BFEAE6 (the inline vector::clear),
//   free 0x00BFEA14, _Rb_tree<long,pair<const long,CRegion>>::_M_erase 0x006196D0, operator delete 0x00BFE9BC (the
//   serialised UID counted pointer's block), CEnginePrimitiveHandle virtual destructor (slot 0, `push 0`), ~CCharString
//   0x0099EAE0 (CUIMiniMapMarker::UIDefName), ~CWideString 0x0099B510, _Rb_tree<ECategory,pair<const ECategory,
//   CComponent*>>::_M_erase 0x00613AE0, NInventory::CTCInventoryBase::~CTCInventoryBase 0x005C00A0 (tail jump; the
//   NHeroInformationScreens::CBase subobject's inline empty destructor re-stores its vtable 0x0123A3E0 first).
// Layout: engine/CTCInventoryMap.h (Ego_r.pdb CTCInventoryMap 0x2C0 ->
//   retail 0x258: CTCInventoryBase 0x130, 12-byte STLport containers, 4-byte list): VisitedRegions +0x134, CategoriesList
//   +0x144, LogBookNameTag +0x150, LogBookAbbreviatedNameTag +0x15C, LogBookTextTag +0x168, LogBookCategory +0x174,
//   pmap_real +0x188, MiniMapMarkers +0x18C, UIRegionsInfo +0x198, MapScreenPrimitiveHandles +0x1AC,
//   MapScreenQuestPrimitiveHandles +0x1B8, MapScreenTeleportPrimitiveHandles +0x1C4, MapScreenHousePrimitiveHandles +0x1D0,
//   ActiveRegionQuestPositions +0x1DC, ActiveRegionTeleportPositions +0x1E8, ActiveRegionHousePositions +0x1F4,
//   SerialisedTeleporterUIDs +0x200, TeleportRegions +0x208, MapList +0x214, MapRegions +0x218, InventoryScreen +0x240,
//   RegionsCorrespondances +0x24C.
// Shape: the two pointer members are nulled before the InventoryScreen test; `delete Components[i]` for i below the
//   recomputed size, then the inline `Components.clear()` (erase(begin, end) = __copy_trivial / memmove); the members'
//   destructors in reverse declaration order (POD vectors just free their block; the handle vectors run the virtual
//   destructor per 8-byte element; the maps erase through the out-of-line _M_erase then reset their header; the list
//   frees its nodes re-reading the sentinel after every free).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYMAP_LOGBOOK
#define FABLE_RETAIL_CTCINVENTORYMAP_MAPMEMBERS
#define FABLE_RETAIL_VT_CTCINVENTORYMAP
class CThing;
#include "engine/CRegion.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CTCInventoryMap.h"

CTCInventoryMap::~CTCInventoryMap()
{
    pmap_real = 0;
    MapList = 0;
    if (!InventoryScreen) {
        for (unsigned long i = 0; i < Components.size(); ++i) {
            if (Components[i])
                delete Components[i];
        }
        Components.clear();
    }
}