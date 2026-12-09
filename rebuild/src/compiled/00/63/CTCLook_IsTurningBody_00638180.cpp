// NThingMap::CThingMapManager::SetGameMapActive(long game_map) -- marks a game map active: inserts its index into ActiveGameMaps
// Leaf: ?SetGameMapActive@CThingMapManager@NThingMap@@IAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00638180, 27 bytes, `ret 4`.
// Callee: set<long> tree insert_unique 0x00512DA0 on this+0x20 (the pair<iterator,bool> result through a hidden pointer, discarded).
// Identity (DEF69, PRIORITY nfb21 / D-DEF64-6): was the propagated label CTCLook_IsTurningBody (self ?CTCLook_IsTurningBody@@YI_NPAXHH@Z, a free
//   fastcall stub calling a made-up ?Sub_Compute@@YI_NPAUSub@@PAH11@Z). Evidence: (1) +0x20 is CThingMapManager::ActiveGameMaps, a set<long>
//   (Ego_r.pdb layout; engine/CThingMapManager.h asserts the retail layout), and the function sits between the manager's Clear view 0x006380C0 and
//   AddGameMapWithArea 0x006381A0; (2) Ego_r.pdb 0x00678AF0 and FableWin.pdb 0x02220B50 both carry ?SetGameMapActive@CThingMapManager@NThingMap@@IAEXJ@Z,
//   the manager's only void(long) member left without a retail address (AddGameMap is 0x00638310, RemoveGameMap 0x00638340, SetGameMapInactive
//   is the erase twin); (3) AddGameMapWithArea 0x006381A0 byte-matches with this body expanded in line (by-value index copied to a temporary).
// The define set of the landed sibling PlaceThing 0x00637FC0 (the header's PLACE_PASS27 layout branch), plus the two opt-ins this row needs.
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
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
#define FABLE_RETAIL_STLP_SET                      // STLport set insert(const value_type&)
#include "stlport/fable_map.h"
#include "engine/CThingMapManager.h"

void NThingMap::CThingMapManager::SetGameMapActive(long game_map)
{
    ActiveGameMaps.insert(game_map);
}
