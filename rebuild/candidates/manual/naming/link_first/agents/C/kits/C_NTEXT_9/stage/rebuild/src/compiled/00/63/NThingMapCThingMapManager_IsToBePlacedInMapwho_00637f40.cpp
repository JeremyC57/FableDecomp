// NThingMap::CThingMapManager::IsToBePlacedInMapwho(const CTCMapwho& mapwho, const C3DVector& pos) const -- whether a thing of the mapwho component's physics radius at pos would touch any active thing map: compute its layer and four corner cells and test each corner's map info
// Leaf: ?IsToBePlacedInMapwho@CThingMapManager@NThingMap@@QBE_NABVCTCMapwho@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00637F40, 123 bytes (+ int3 padding), `ret 8`, bool in al.
// Identity: Ego_r.pdb `?IsToBePlacedInMapwho@CThingMapManager@NThingMap@@QBE_NABVCTCMapwho@@ABVC3DVector@@@Z`; the body
// calls the two PDB-named protected helpers GetThingMapwhoLevel(float) (`E` = unsigned char) and
// GetThingLayerCellPositions(float, const C2DVector&, long, CMapCellPosInfoGroup&). The catalog label
// "CThingMapManager_IsOverlappingCells" is descriptive.
// Callees: CThingMapManager::GetThingMapwhoLevel @ 0x006378E0, CThingMapManager::GetThingLayerCellPositions @ 0x00637E70
// (landed, `ret 10h`).
// Layout: the shared engine/CThingMapManager.h, engine/CTCMapwho.h, engine/CTCPhysicsBase.h (Radius +0x34).
// Shape: the radius is a float local; the layer is a long local assigned from the unsigned char result; `if (a || b || c || d) return true; return false;` gives
// retail's 8-bit `xor al,al` / `mov al,1` exits.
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
#include "engine/CThingMapManager.h"

bool NThingMap::CThingMapManager::IsToBePlacedInMapwho(const CTCMapwho& mapwho, const C3DVector& pos) const
{
    float radius = mapwho.GetParentThing().GetPhysicsTC()->GetRadius();
    long layer = GetThingMapwhoLevel(radius);
    CMapCellPosInfoGroup group;
    GetThingLayerCellPositions(radius, C2DVector(pos.X, pos.Y), layer, group);
    if (group.TLPos.PMapInfo || group.TRPos.PMapInfo || group.BLPos.PMapInfo || group.BRPos.PMapInfo)
        return true;
    return false;
}
