// CMap::CMap(const CGameDefinitionManager& defs, CWorld& world, unsigned long* worldSeed, const C2DCoordI& worldPos, const CMapInit& init) -- build a new (empty) map of the given world size: sizes derived from the world size, empty brush containers, fresh height map, game map and theme palette
// Leaf: ??0CMap@@QAE@ABVCGameDefinitionManager@@AAVCWorld@@PAKABVC2DCoordI@@ABVCMapInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820CC0, length 350 bytes (padded to 352), `ret 14h`.
// Ego_r.pdb: `??0CMap@@QAE@ABVCGameDefinitionManager@@AAVCWorld@@PAKABVC2DCoordI@@ABVCMapInit@@@Z`.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0 (the base at +4), malloc @ 0x00BFEA0E (the brush list's
//          0x5c-byte sentinel node), __ftol2 @ 0x00BFEA70, list<CScriptedMapBrush>::clear() @ 0x00824580,
//          vector<CScriptedMapBrushUpdateArea>::erase(first, last) @ 0x00825CF0, CMap::InitHeightMap @ 0x0081ED90,
//          CMap::InitGameMap @ 0x0081EE00, CMap::InitThemePalette @ 0x008F71A0 (protected, FableWin/Ego_r.pdb ?InitThemePalette@CMap@@IAEXXZ), CHeightMap::Clear @ 0x008F6050 (inline CMap::Clear,
//          landed 0x0081E7E0).
// Vtables: CIDrawMap 0x01272494 (stored by its inline ctor), CMap 0x0127252C, CMap's CBaseClassNonCopyable part 0x01272524.
// Layout: PDB CMap (0x1d50) less the debug container words: CachedVolumes +8, ScriptedMapBrushes (sentinel pointer) +0xc,
//   ScriptedMapBrushUpdateAreas (12-byte vector) +0x10, DefinitionManager +0x1c, World +0x20, WorldSeed +0x24, RippleBuffer +0x28,
//   ThemePaletteEntryList +0x1a6c, GameMap +0x1a78, HeightMap +0x1a7c, NoChangedHeightAreas +0x1d00, NoChangedGameAreas +0x1d04,
//   SeaLevel +0x1d08, WorldSizeX/Y +0x1d0c/+0x1d10, HeightMapSizeX/Y +0x1d14/+0x1d18, GameMapSizeX/Y +0x1d1c/+0x1d20,
//   WorldPos +0x1d24, MapUID +0x1d2c, ThingUIDCount +0x1d30, InitialisePassabilityFromThemes +0x1d38 (same as the landed CMap rows).
// Shape: the two vectors need the STLport _Vector_base + _STLP_alloc_proxy model (the end-of-storage zero store is then
//   scheduled after `lea edi,[esi+10h]`); game-map size = world size / 4 (`* 0.25f`, truncated), height-map size = game-map size * 4; the two containers are
//   cleared again in the body through their out-of-line clear()/erase().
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

void CMap::Clear()
{
    HeightMap->Clear();
    NoChangedHeightAreas = 0;
    NoChangedGameAreas = 0;
    SeaLevel = 0.0f;
}

CMap::CMap(const CGameDefinitionManager& definition_manager, CWorld& world, unsigned long* world_seed, const C2DCoordI& world_pos, const CMapInit& init)
    : DefinitionManager(definition_manager), World(world), WorldSeed(world_seed)
{
    WorldSizeX = init.WorldSizeX;
    WorldSizeY = init.WorldSizeY;
    InitialisePassabilityFromThemes = false;
    GameMapSizeX = (long)(WorldSizeX * 0.25f);
    GameMapSizeY = (long)(WorldSizeY * 0.25f);
    HeightMapSizeX = GameMapSizeX * 4;
    HeightMapSizeY = GameMapSizeY * 4;
    ScriptedMapBrushes.clear();
    ScriptedMapBrushUpdateAreas.clear();
    WorldPos = world_pos;
    InitHeightMap();
    InitGameMap();
    InitThemePalette();
    Clear();
    MapUID = 0;
    ThingUIDCount = 1;
}
