// NThingMap::CThingMapManager::Init(CWorld* world, long) -- sets up the layer table, keeps the world, clears the maps and makes the grid of 128-unit cells that covers the world map
// Leaf: ?Init@CThingMapManager@NThingMap@@QAEXPAVCWorld@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00638540, length 114 bytes (`ret 8`; the second argument is never read). Name: Ego_r.pdb and FableWin.pdb.
// Callees: NThingMap::InitLayerInfo 0x006379D0, Clear 0x006380C0, CWorld::GetWorldMap (slot 12), CWorldMap::GetDimensions (slot 13), vector<CThingMapInfo>::resize(n)
//   0x00639810.
// Layout: the shared engine/CThingMapManager.h: PWorld +0x04, ThingMaps +0x08, Dimensions +0x30.
// Shape: the box is asked for once per extent; `/ 128` signed; Dimensions.Y is stored after the push of the resize argument.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL   // retail calls vector<CThingMapInfo>::resize(n) 0x00639810
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTHINGMAP_INITLAYERINFO
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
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
#define FABLE_RETAIL_CTHINGMAPMANAGER_INIT
#define FABLE_RETAIL_CTHINGMAPMANAGER_CLEAR_DECL
#include "engine/CThingMapManager.h"
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

void NThingMap::CThingMapManager::Init(CWorld* world, long)
{
    NThingMap::InitLayerInfo();
    PWorld = world;
    Clear();
    Dimensions.X = world->GetWorldMap().GetDimensions().GetWidth() / 128;
    Dimensions.Y = world->GetWorldMap().GetDimensions().GetHeight() / 128;
    ThingMaps.resize(Dimensions.X * Dimensions.Y);
}
