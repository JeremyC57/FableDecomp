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
#endif
#endif
