// NThingMap::CThingMapManager::AddGameMap(long game_map) -- reference the thing-map cells under the game map's area box (PWorld's world map), then mark the map active
// Leaf: ?AddGameMap@CThingMapManager@NThingMap@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00638310, oracle length 37 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; mov eax,[ecx] ; call [eax+30h] ; mov ecx,[esp+8] ; mov eax,[eax+20h] ; lea edx,[ecx+ecx*8] ; lea edx,[eax+edx*8] ; push edx ; push ecx ; mov ecx,esi ; call <add map> ; pop esi ; ret 4
// engine/CThingMapManager.h (PDB): +0x04 CWorld* PWorld. Asks the world (virtual slot 12) for its
// map table owner, indexes that owner's 72-byte map records (pointer at +0x20) by `mapIndex`, and
// registers the record with the non-virtual worker at 0x006381A0 (mapIndex, record).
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
#include "engine/CThingMapManager.h"

#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX           // FableWin.pdb ?GetMapBox@CWorldMap@@QBEABVC2DBoxI@@J@Z, in line
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

void NThingMap::CThingMapManager::AddGameMap(long game_map)
{
    AddGameMapWithArea(game_map, PWorld->GetWorldMap().GetMapBox(game_map));
}
