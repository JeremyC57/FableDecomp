// CWorldMap::GetHeightZBelowAt(const C3DVector& pos, float radius, bool useTheme, const CThingFilterBase& filter) const -- the highest surface below pos: starts from the ground (or theme) height, gathers the things whose rough area overlaps a circle of `radius` round pos and pass `filter`, and raises the height to any physics-mesh hit (+0.007) on the 200-unit drop segment below pos that lies under pos
// Leaf: ?GetHeightZBelowAt@CWorldMap@@QBEMABVC3DVector@@M_NABVCThingFilterBase@1@@Z
// Name fix (P4A round 23, CWorldMap unit): the filter is CWorldMap's nested CThingFilterBase (Ego_r.pdb / FableWin.pdb spelling above, the one
//   the landed caller 0x0077C960 binds); was ?GetHeightZBelowAt@CWorldMap@@QBEMABVC3DVector@@M_NABUCThingFilterBase@@@Z (a global struct).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0063E950, 463 bytes, `ret 10h`.
//   PDB ?GetHeightZBelowAt@CWorldMap@@QBEMABVC3DVector@@M_NABVCThingFilterBase@1@@Z.
// Callees: __ftol2 0x00BFEA70 (x4), C2DBoxI::ValidateOrientationAndFlip 0x00A3A150, malloc 0x00BFEA0E / free 0x00BFEA14
//   (the STLport list<CThing*> sentinel and nodes), CThingSearchTools::GetAllThingsInRoughArea<CThing, list<CThing*>, CFilter_Bind2<
//   CThingFilter_OverlappingCircle, CThingFilterBase> > 0x0063FD40 (this TU's template instance, body from the shared header), GetThemeSizeZAt 0x0063A390 / GetGroundSizeZAt 0x0063A300,
//   CTCPhysicsBase virtual slot 93 (+0x174), GetPhysicsMeshObject 0x006B0850, CPhysicsMeshObject::
//   GetPointIntersectionFromTo 0x00A12450, ~CPhysicsMeshObject 0x00A127D0; floats 1.0f @ 0x0122DED8, 200.0f @
//   0x0125A168, 0.007f @ 0x0125A164.
// Layout: shared engine headers (the switches of the landed instance row 0x0063FD40). With the template body in view VC7.1 knows that the
//   walk only appends nodes and keeps the list sentinel in a register across the call.
// Slot 93 (+0x174) is CTCPhysicsBase::GetPhysicsMeshInfo.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHT_BELOW
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_CALCULATERADIUS
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGCIRCLE_BODY
#define FABLE_RETAIL_CWORLDMAP_LINESEGMENT
#define FABLE_RETAIL_C2DBOXI_VALIDATEORIENTATION
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#include "stlport/fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DExtentsI.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CWorldMap.h"
#include "engine/CThingFilter_OverlappingCircle.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"

float CWorldMap::GetHeightZBelowAt(const C3DVector& pos, float radius, bool useTheme, const CThingFilterBase& filter) const
{
    float size = radius + radius;
    C2DBoxI box((long)(pos.X - size - 1.0f), (long)(pos.Y - size - 1.0f), (long)(size + pos.X + 1.0f), (long)(size + pos.Y + 1.0f));
    box.ValidateOrientationAndFlip();
    std::list<CThing*> things;
    CThingFilter_OverlappingCircle circle(pos, radius);
    World.GetThingSearchTools().GetAllThingsInRoughArea<CThing>(box, CFilter_Bind2<CThingFilter_OverlappingCircle, CThingFilterBase>(circle, filter), things);
    float height = useTheme ? GetThemeSizeZAt(pos) : GetGroundSizeZAt(pos);
    C3DVector from = pos;
    C3DVector to(from.X, from.Y, from.Z - 200.0f);
    for (std::list<CThing*>::iterator it = things.begin(); it != things.end(); ++it) {
        const CTCPhysicsBase* physics = (*it)->GetPhysicsTC();
        if (physics && physics->GetPhysicsMeshInfo()) {
            CPhysicsMeshObject mesh = physics->GetPhysicsMeshObject();
            CMeshIntersectionData data;
            if (mesh.GetPointIntersectionFromTo(from, to, data)) {
                float z = data.IntersectionPosition.Z + 0.007f;
                if (z > height && z < from.Z)
                    height = z;
            }
        }
    }
    return height;
}
