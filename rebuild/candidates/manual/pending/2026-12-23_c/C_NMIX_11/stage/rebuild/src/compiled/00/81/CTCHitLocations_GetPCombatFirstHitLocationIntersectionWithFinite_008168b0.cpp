// CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithFiniteLine(const C3DVector& start, const C3DVector& end, C3DVector& intersection_pos, C3DVector& outward_normal, float radius) -- the enabled hit location (of at most eight) that the line meets first, of those with the best key
// Leaf: ?GetPCombatFirstHitLocationIntersectionWithFiniteLine@CTCHitLocations@@QAEPAVCHitLocation@NHitLocations@@ABVC3DVector@@0AAV4@1M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008168B0, 244 bytes, `ret 14h`.
// Callees: the primitive of the hit location's definition (CHitLocationDef +0x3C; GetFirstIntersectionWithFiniteLine, slot 7), std::sort 0x00818C20, GetPBestHitLocationFromList 0x00815F00.
// Name: Ego_r.pdb and FableWin.pdb; the caller 0x007BFE30 binds it so. Twin: 0x008169B0, the same for a triangle.
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CThing.h"
#include "engine/CTCHitLocations.h"
#include "engine/THitLocationIntersectionElement.h"

// Written in line in Fable.exe; FableWin.exe calls both.
inline bool NHitLocations::CHitLocation::IsEnabled() const { return Enabled; }
inline bool NHitLocations::CHitLocation::GetFirstIntersectionWithFiniteLine(const C3DVector& start, const C3DVector& end, C3DVector& intersection_pos,
    C3DVector& outward_normal, float radius) const
{
    return PDef->PhysicalPrimitive.PPrimitive->GetFirstIntersectionWithFiniteLine(*POwnerThing, start, end, intersection_pos, outward_normal, radius);
}

namespace {                                          // file-local in Ego_r.pdb
NHitLocations::CHitLocation* FABLE_FASTCALL GetPBestHitLocationFromList(const THitLocationIntersectionElement* elements,
    unsigned long count, const C3DVector& origin, C3DVector& intersection_pos, C3DVector& outward_normal);   // 0x00815F00
}

NHitLocations::CHitLocation* CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithFiniteLine(const C3DVector& start,
    const C3DVector& end, C3DVector& intersection_pos, C3DVector& outward_normal, float radius)
{
    THitLocationIntersectionElement elements[8];
    unsigned long count = 0;
    for (std::vector<std::pair<NHitLocations::CHitLocation, long> >::iterator it = HitLocations.begin(); it != HitLocations.end(); ++it) {
        if (it->first.IsEnabled()) {
            C3DVector pos;
            C3DVector normal;
            if (it->first.GetFirstIntersectionWithFiniteLine(start, end, pos, normal, radius) && count < 8) {
                elements[count].key = it->second;
                elements[count].hit_location = &it->first;
                elements[count].intersection_pos = pos;
                elements[count].outward_normal = normal;
                ++count;
            }
        }
    }
    std::sort(elements, elements + count, THitLocationIntersectionElementPred());
    return GetPBestHitLocationFromList(elements, count, start, intersection_pos, outward_normal);
}
