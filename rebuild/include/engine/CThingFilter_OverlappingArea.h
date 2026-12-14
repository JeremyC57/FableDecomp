#ifdef FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#ifndef FABLE_ENGINE_CTHINGFILTER_OVERLAPPINGAREA_H
#define FABLE_ENGINE_CTHINGFILTER_OVERLAPPINGAREA_H
#include "stlport/fable_containers.h"
class C2DBoxI;
class CThing;
// Ego_r 24000 and FableWin 26046 give the base and private reference at offset zero.
// FableWin 01C90390 constructs from a const C2DBoxI reference.
class CThingFilter_OverlappingArea : public std::unary_function<CThing,bool> {
public:
    CThingFilter_OverlappingArea(const C2DBoxI& area) : Area(area) {}
    bool operator()(const CThing&) const;
private:
    const C2DBoxI& Area;
};
#ifdef FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/C2DBoxI.h"
#include "engine/GFFloatToLongCeil.h"
FABLE_FORCEINLINE bool CThingFilter_OverlappingArea::operator()(const CThing& thing) const
{
    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    if (physics) {
        C3DVector centre;
        float radius;
        physics->GetBoundingInfo(centre,radius);
        radius=(float)GFFloatToLongCeil(radius);
        C2DBoxI box(Area);
        box.BRX=(long)((float)box.BRX+radius);
        box.TLX=(long)((float)box.TLX-radius);
        box.TLY=(long)((float)box.TLY-radius);
        box.BRY=(long)((float)box.BRY+radius);
        long x=(long)centre.X;
        long y=(long)centre.Y;
        return x>=box.TLX && x<box.BRX && y>=box.TLY && y<box.BRY;
    }
    return false;
}
#endif
#endif
#endif
