#ifndef FABLE_ENGINE_CTHINGFILTER_OVERLAPPINGSPHERE_H
#define FABLE_ENGINE_CTHINGFILTER_OVERLAPPINGSPHERE_H
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class CThing;
// Ego_r TPI original functor base/members; native stack +80 stores vector
// then Radius=0 at+8c in AutoPlaceNearBuilding.
class CThingFilter_OverlappingSphere : public std::unary_function<CThing,bool> {
private:
    C3DVector SpherePos;
    float Radius;
public:
    CThingFilter_OverlappingSphere(const C3DVector& p,float r):SpherePos(p),Radius(r){}
#ifdef FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_OUTOFLINE
    // NF59 opt-in (row 0x006689E0): Ego_r.pdb 0x005451C0 ??RCThingFilter_OverlappingSphere@@QBE_NABVCThing@@@Z is out of line in both the
    // PDB build and retail (0x006689E0; its landed caller 0x00785DD0 binds it). Declaration only; the default keeps the inline body.
    bool operator()(const CThing& test_thing) const;
#else
#ifdef FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE
    // Inline-budget: rows 0x006FE5B0 (a CFilter_Bind2 call operator) and 0x008E60D0 expand this operator in retail:
    // both call CTCPhysicsBase::GetBoundingInfo 0x006AF640 themselves, and neither calls 0x006689E0.
    FABLE_FORCEINLINE
#endif
    bool operator()(const CThing& test_thing) const {
        float radius;
        C3DVector test_pos;
        test_thing.GetPhysicsTC()->GetBoundingInfo(test_pos,radius);
#ifdef FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_GFSQR
        // Opt-in (rows 0x00666EF0, 0x00785620): the radius sum through GFSqr, as in CThingFilter_OverlappingCircle. In the copy 0x006698D0 of
        // GetPFirstLeafThing<CFilter_Bind2<..>, CThingBuilding> retail squares Z, Y, X (0x00669942); the written-out product gives Z, X, Y.
        // Needs C3DVector's GFSqr (FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER).
        if ((test_pos-SpherePos).GetSquaredMagnitude() < GFSqr(radius+Radius))
#else
        if ((test_pos-SpherePos).GetSquaredMagnitude() <
            (radius+Radius)*(radius+Radius))
#endif
            return true;
        return false;
    }
#endif
};
#endif
