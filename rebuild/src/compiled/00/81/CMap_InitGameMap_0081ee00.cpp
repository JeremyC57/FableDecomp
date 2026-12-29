// CMap::InitGameMap() -- builds the map's game map from its game-map size and puts it into the scoped pointer; the old game map, if any, is destroyed after that
// Leaf: ?InitGameMap@CMap@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081EE00, 88 bytes.
// Callees: operator new 0x00BFEA1A (0x24 bytes), CGameMap::CGameMap(CWorld&, CMap&, const CGameMapInit&) 0x006B7760, slot 0 of the old game map (deleting destructor, flag 1).
// Shape: the init record is filled before `new`; scoped_ptr::reset stores the new pointer and then deletes the old one.
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMAP_CLASS
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CIDRAWMAP_INLINE_DTOR
#define FABLE_RETAIL_CGAMEMAP
#define FABLE_RETAIL_CGAMEMAP_CTOR
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_CHEIGHTMAP_GETCELL
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"

void CMap::InitGameMap()
{
    CGameMapInit init;
    init.SizeX = GameMapSizeX;
    init.SizeY = GameMapSizeY;
    GameMap.reset(new CGameMap(World, *this, init));
}
