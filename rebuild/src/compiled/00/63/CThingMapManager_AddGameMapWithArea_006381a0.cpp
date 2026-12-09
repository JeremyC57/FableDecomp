// CThingMapManager::AddGameMapWithArea(long map, const C2DBoxI& area) -- reference every 128x128 thing-map cell the area touches, creating (and activating) the cells not yet in use, then record the game map as active
// Leaf: ?AddGameMapWithArea@CThingMapManager@NThingMap@@IAEXJABVC2DBoxI@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006381A0, length 348 bytes, `ret 8`.
//   Name and arguments from the catalog / engine_api (`CThingMapManager::AddGameMapWithArea(long, C2DBoxI*)`).
// Callees: operator new @ 0x00BFEA1A, CThingMap::CThingMap(CThingMapManager*, const C2DBoxI&) @ 0x0085D370, the active
//   list's STLport _M_insert_overflow(pos, x, const __true_type&, size_type, bool) @ 0x00639090, the active game-map
//   set's insert_unique(const long&) @ 0x00512DA0 (returns pair<iterator, bool> by hidden pointer).
// Layout (retail; rebuild/include/engine/CThingMapManager.h carries the Ego_r.pdb offsets, whose STL containers have a
//   trailing allocator, so it does not fit): vptr +0, PWorld +4, ThingMaps +0x08 (STLport vector, 12 bytes; 8-byte
//   CThingMapInfo {PThingMap, RefCount}), ActiveThingMaps +0x14, ActiveGameMaps +0x20 (set<long>, 12 bytes), NoThings
//   +0x2c, Dimensions {X +0x30, Y +0x34} -- retail indexes the cells as y * Dimensions.X + x.
// nfb21 (DEF69, D-DEF64-6): the made-up CLongSet stand-in (insert_unique) replaced by std::set<long> on stlport/fable_map.h (Ego_r.pdb
//   CThingMapManager::ActiveGameMaps is set<long>); the insert binds the STLport insert_unique spelling of 0x00512DA0. Self and bytes unchanged.
#define FABLE_RETAIL_CARRAY                        // CArray operator[] through begin(), as STLport's vector
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE // vector<CThingMapInfo*>::_M_insert_overflow 0x00639090: body visible, called out of line
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR    // Ego_r.pdb ??0C2DBoxI@@QAE@JJJJ@Z, in line (direct member stores)
#include "engine/C2DExtentsI.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_PASS22_SHARED_NODE
#define FABLE_RETAIL_CTCMAPWHO_SETINMAP
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTHINGMAP_LAYERINFO
#define FABLE_RETAIL_C2DCOORDI_TOFLOAT
#define FABLE_RETAIL_C2DCOORDI_NOTEQUAL
#define FABLE_RETAIL_C2DCOORDI_ORIGINAL_COMPARE_PASS27
#include "fable_assert.h"
#include "engine/CThing.h"
#include "engine/CTCMapwho.h"
#include "engine/CTCPhysicsBase.h"
#define FABLE_RETAIL_CTHINGMAPMANAGER_SETGAMEMAPACTIVE
#define FABLE_RETAIL_CTHINGMAPMANAGER_GAMEMAPS
#define FABLE_RETAIL_STLP_SET                      // STLport set insert(const value_type&)
#include "stlport/fable_map.h"
#include "engine/CThingMapManager.h"


// Same-TU body of 0x00638180 (the landed row CTCLook_IsTurningBody_00638180.cpp): retail expands it in line below.
void NThingMap::CThingMapManager::SetGameMapActive(long game_map)
{
    ActiveGameMaps.insert(game_map);
}

void NThingMap::CThingMapManager::AddGameMapWithArea(long game_map, const C2DBoxI& area)
{
    for (long y = area.TLY / 128; y <= area.BRY / 128; ++y) {
        for (long x = area.TLX / 128; x <= area.BRX / 128; ++x) {
            CThingMapInfo* info = &ThingMaps[y * Dimensions.X + x];
            if (info->RefCount == 0) {
                info->PThingMap = new CThingMap(*this, C2DBoxI(x * 128, y * 128, x * 128 + 128, y * 128 + 128));
                ActiveThingMaps.push_back(info);
            }
            ++info->RefCount;
        }
    }
    SetGameMapActive(game_map);
}
