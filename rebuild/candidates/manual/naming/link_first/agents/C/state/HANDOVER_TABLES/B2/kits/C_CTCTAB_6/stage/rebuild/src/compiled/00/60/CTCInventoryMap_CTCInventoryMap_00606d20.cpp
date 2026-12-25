// CTCInventoryMap::CTCInventoryMap(CThing& thing) -- construct the inventory map screen component: both bases, empty region/log-book/primitive containers and maps, an empty region-correspondence list, the screen flags and counters at their start values
// Leaf: ??0CTCInventoryMap@@QAE@AAVCThing@@@Z
// Port (agent DEF37, 2026-12-07, R36-1 / T3 nf303 entry 65): the secondary base at +0x130 is NHeroInformationScreens::CBase from
//   engine/NHeroInformationScreens_CBase.h (Ego_r.pdb + FableWin.pdb; RTTI / Ego_d PUB32 ??_7CTCInventoryMap@@6BCBase@NHeroInformationScreens@@@),
//   with the class's three / four CBase overrides in their PDB spellings, so the ctor calls ??0CBase@NHeroInformationScreens@@QAE@XZ and
//   emits the secondary vftable under its retail name; was a made-up row-local listener class. The primary base keeps its row-local
//   global-scope model (T3 nf308).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00606D20, 608 bytes (`ret 4`). Label correction: the catalog calls this
//   row "CPSCOrbit::CPSCOrbit"; it stores CTCInventoryMap's RTTI vtable 0x01257A9C (the second-base vtable 0x01257A84 at
//   +0x130) and is called from CTCInventoryMap::Alloc 0x004D2F13 after operator new(0x258).
// Callees: CTCInventoryBase::CTCInventoryBase(CThing&) 0x005BFF07, the second base's ctor 0x0066E734 (at +0x130),
//   malloc 0x00BFEA0E (the two map header nodes and the list header node).
// Layout: Ego_r.pdb CTCInventoryMap (0x2C0) with the retail CTCInventoryBase 0x130 (PDB 0x148), 12-byte STLport vectors
//   and maps (header, count, compare), a 4-byte list head: VisitedRegions +0x134, AccumFadeTime +0x140, CategoriesList
//   +0x144, the four log-book vectors +0x150, GenerateDataTimer +0x180, the four mini-map flags +0x184, pmap_real +0x188,
//   MiniMapMarkers +0x18C, UIRegionsInfo +0x198, QuestToBeDropped +0x1A4, FirstTimeCheckingCurrentRegion +0x1A8, the
//   seven primitive/position vectors +0x1AC, SerialisedTeleporterUIDs +0x200, TeleportRegions +0x208, MapList +0x214,
//   MapRegions +0x218, MapBox +0x224, WorldMapActive +0x234, ActiveRegionIndex +0x238, NumRegions +0x23C,
//   InventoryScreen +0x240, OpenedViaGuildSeal +0x241, PreviousScreenType +0x244, PanMode +0x248,
//   RegionsCorrespondances +0x24C, LastEventFrame +0x250, RegionEventLife +0x254 (size 0x258).
// Shape: the landed CTCCameraPointScriptedSpline ctor 0x0075DD10 container models (malloc'd STLport headers); every
//   member in the init list except QuestToBeDropped, a body assignment (retail stores it last).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYMAP_LOGBOOK
#define FABLE_RETAIL_CTCINVENTORYMAP_MAPMEMBERS
#define FABLE_RETAIL_VT_CTCINVENTORYMAP
class CThing;
#include "engine/CRegion.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryMap.h"

CTCInventoryMap::CTCInventoryMap(CThing& thing)
    : CTCInventoryBase(thing),
      AccumFadeTime(0.0f),
      GenerateDataTimer(-1),
      MiniMapIsPrisonCourtyard1(false),
      MiniMapIsPrisonCourtyard2(false),
      MiniMapIsHeadsmansHillNorth(false),
      MiniMapIsHeadsmansHillSouth(false),
      pmap_real(0),
      FirstTimeCheckingCurrentRegion(true),
      MapList(0),
      WorldMapActive(true),
      ActiveRegionIndex(1),
      NumRegions(0),
      InventoryScreen(true),
      OpenedViaGuildSeal(false),
      PreviousScreenType(NHeroInformationScreens::NULL_SCREEN_TYPE),
      PanMode(false),
      LastEventFrame(0),
      RegionEventLife(1)
{
    QuestToBeDropped = 0;
}
