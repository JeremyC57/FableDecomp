//   (1) STLport's out-of-line `__find(first, last, val, __true_type)` gets its real four-way-unrolled body in the TU under
//       auto_inline(off) + noinline. VC7.1 then homes the empty tag in the live `map` slot (GOTCHAS 24l recipe).
//   (2) A named `CThingMapInfo* pinfo = &info;` declared before `--info.RefCount` splits the decrement (load / dec / &info
//       store / store) as retail does.
//   (3) ThingMaps operator[] is STLport's `*(begin() + i)`: one more inline level loads Dimensions.X before _M_start.
//   (4) `__find(ActiveThingMaps.begin(), ActiveThingMaps.end(), ...)` through inline begin()/end() loads _M_start into ecx
//       before the pushes.
//   (5) An inline `CWorldMap::GetGameMaps()` accessor materialises the record address (`lea ecx,[eax+ecx*8]`) before
//       the TLY load.
//   The vector erase tests `_M_finish != next`.
// CThingMapManager::RemoveGameMap(long map) -- release every 128x128 thing-map cell the game map's area touches; a cell whose reference count drops to zero leaves the active list and its CThingMap is deleted; then the game map leaves the active set
// Leaf: ?RemoveGameMap@CThingMapManager@NThingMap@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00638340, length 334 bytes, `ret 4`.
//   Name from Ego_r.pdb (`?RemoveGameMap@CThingMapManager@NThingMap@@QAEXJ@Z`).
// Callees: PWorld virtual slot 12 (+0x30, the world map), STLport __find(first, last, const T&, tag) @ 0x006387F0 (same-TU body)
//   (`__fastcall`), memmove @ 0x00BFEAE6, the cell map's virtual deleting destructor (slot 0, `push 1`), the active set's
//   erase(iterator, iterator) @ 0x00638EE0 (iterators by value).
// Layout (retail): as 0x006381A0 -- ThingMaps +0x08, ActiveThingMaps +0x14, ActiveGameMaps +0x20 (STLport set<long>:
//   header node pointer first; node left +8, right +0xc, value +0x10), Dimensions.X +0x30; the world map's game-map
//   records (0x48 bytes, area box first) at +0x20.
// nfb21 (DEF69, D-DEF64-6): the made-up CLongSet stand-in replaced by std::set<long> on stlport/fable_map.h (Ego_r.pdb CThingMapManager::ActiveGameMaps
//   is set<long>); erase(const key_type&) is the header's STLport text, its erase(first, last) bound at 0x00638EE0. Self and bytes unchanged.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE   // STLport _tree.c text: distance(first, last), its count dead here
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // pick-any: _Rb_global<bool>::_M_increment 0x004292C0
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY        // __find 0x006387F0 out of line, body visible
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CARRAY                        // CArray operator[] through begin(), as STLport's vector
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
#include "stlport/fable_algorithm.h"
#include "engine/CThingMapManager.h"

#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX           // FableWin.pdb ?GetMapBox@CWorldMap@@QBEABVC2DBoxI@@J@Z, in line
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

// Same-TU body of retail 0x00638300 (Ego_r / FableWin ?SetGameMapInactive@CThingMapManager@NThingMap@@IAEXJ@Z): retail expands it in line below.
void NThingMap::CThingMapManager::SetGameMapInactive(long game_map)
{
    ActiveGameMaps.erase(game_map);
}

void NThingMap::CThingMapManager::RemoveGameMap(long game_map)
{
    const C2DBoxI& area = PWorld->GetWorldMap().GetMapBox(game_map);
    for (long y = area.TLY / 128; y <= area.BRY / 128; ++y) {
        for (long x = area.TLX / 128; x <= area.BRX / 128; ++x) {
            CThingMapInfo& info = ThingMaps[y * Dimensions.X + x];
            CThingMapInfo* pinfo = &info;
            if (--info.RefCount == 0) {
                ActiveThingMaps.erase(std::find(ActiveThingMaps.begin(), ActiveThingMaps.end(), pinfo));
                delete info.PThingMap;
                info.PThingMap = 0;
            }
        }
    }
    SetGameMapInactive(game_map);
}
