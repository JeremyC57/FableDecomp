// Leaf: ?IsValidTeleportPos@CTCAssassinRush@@AAE_NABVC3DVector@@0ABVCWorldMap@@PBVCTCPhysicsBase@@M@Z
// Inline-budget: same search and list-base cleanup contexts as the verified 0079A890 teleport sibling.
#define FABLE_RETAIL_ASSASSIN_RUSH_TELEPORT_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_CPHYSICSCOLLIDERESPONSE_CTOR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_NOINLINE_PASS27
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "engine/C3DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsCollideResponse.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CWorldMap.h"
#include "engine/CTCAssassinRush.h"

bool CTCAssassinRush::IsValidTeleportPos(const C3DVector& target_pos, const C3DVector& teleport_pos,
                                         const CWorldMap& worldmap, const CTCPhysicsBase* ptc_creature_physics,
                                         float creature_safe_radius)
{
    long map_no = worldmap.GetMapNumberAt(teleport_pos);
    if (worldmap.IsMapLoaded(map_no) && worldmap.IsPosPassable(teleport_pos.ToC2DCoordI())) {
        bool collided = false;
        C2DBoxI search_area(teleport_pos.ToC2DCoordI(), long(creature_safe_radius));
        std::list<CThing*> things;
        PeekThingSearchTools().GetAllThingsInRoughArea<CThing>(search_area, CThingFilter_None(), things);
        std::list<CThing*>::iterator it, endit;
        for (it = things.begin(), endit = things.end(); it != endit; ++it) {
            CThing* something = *it;
            const CTCPhysicsBase* ptc_physics_thing;
            if (something->PeekTC(&ptc_physics_thing)) {
                CPhysicsCollideResponse response;
                if (ptc_creature_physics->HasCollidedWithThingFromTo(*ptc_physics_thing, target_pos, teleport_pos, response)) {
                    collided = true;
                    break;
                }
            }
        }
        return !collided;
    }
    return false;
}
