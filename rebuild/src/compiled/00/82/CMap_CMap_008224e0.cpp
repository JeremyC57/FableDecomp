// CMap::CMap(const CGameDefinitionManager& defs, CWorld& world, unsigned long* worldSeed, long, const C2DBoxI& area, CAFile& file, CASuspendableProcess* process) -- build a map covering a world area and load its contents from a level file
// Leaf: ??0CMap@@QAE@ABVCGameDefinitionManager@@AAVCWorld@@PAKJABVC2DBoxI@@AAVCAFile@@PAVCASuspendableProcess@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008224E0, length 348 bytes (padded to 350), `ret 1Ch`.
// Ego_r.pdb: `??0CMap@@QAE@ABVCGameDefinitionManager@@AAVCWorld@@PAKJABVC2DBoxI@@AAVCAFile@@PAVCASuspendableProcess@@@Z`; the long
//   argument is unused (MapUID is cleared, not taken from it).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0, malloc @ 0x00BFEA0E (brush-list sentinel), __ftol2 @ 0x00BFEA70,
//          list<CScriptedMapBrush>::clear() @ 0x00824580, vector<CScriptedMapBrushUpdateArea>::erase @ 0x00825CF0,
//          CMap::InitHeightMap @ 0x0081ED90, CMap::InitGameMap @ 0x0081EE00, CMap::InitThemePalette @ 0x008F71A0 (protected, FableWin/Ego_r.pdb ?InitThemePalette@CMap@@IAEXXZ),
//          CMap::LoadFromFile(CAFile&, CASuspendableProcess*) @ 0x00821A80.
// Vtables / layout: as the sibling constructor 0x00820CC0 (same TU): CIDrawMap 0x01272494, CMap 0x0127252C / 0x01272524.
// Shape: the UID counters and the passability flag are set first; world size = area extents, game-map size = world size / 4,
//   height-map size = game-map size * 4, world position = area minimum; then the containers are cleared, the maps built and
//   the file loaded. The vectors use the STLport _Vector_base + _STLP_alloc_proxy model. WorldPos is assigned from a
//   C2DCoordI(x, y) temporary (both words loaded before the stores; a plain struct copy interleaves them).
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMAP_CLASS
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CIDRAWMAP_INLINE_DTOR
#define FABLE_RETAIL_CGAMEMAP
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
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"

CMap::CMap(const CGameDefinitionManager& definition_manager, CWorld& world, unsigned long* world_seed, long world_map_number, const C2DBoxI& area, CAFile& file, CASuspendableProcess* psuspendable_process)
    : DefinitionManager(definition_manager), World(world), WorldSeed(world_seed)
{
    InitialisePassabilityFromThemes = false;
    MapUID = 0;
    ThingUIDCount = 1;
    WorldSizeX = area.BRX - area.TLX;
    WorldSizeY = area.BRY - area.TLY;
    GameMapSizeX = (long)(WorldSizeX * 0.25f);
    GameMapSizeY = (long)(WorldSizeY * 0.25f);
    HeightMapSizeX = GameMapSizeX * 4;
    HeightMapSizeY = GameMapSizeY * 4;
    ScriptedMapBrushes.clear();
    ScriptedMapBrushUpdateAreas.clear();
    WorldPos = C2DCoordI(area.TLX, area.TLY);
    InitHeightMap();
    InitGameMap();
    InitThemePalette();
    LoadFromFile(file, psuspendable_process);
}
