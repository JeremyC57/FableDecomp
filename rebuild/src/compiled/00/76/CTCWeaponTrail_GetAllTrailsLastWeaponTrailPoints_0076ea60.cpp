// CTCWeaponTrail::GetAllTrailsLastWeaponTrailPoints(vector<vector<pair<C3DVector,C3DVector> > >& points) const -- for every weapon trail collect its newest points into a fresh vector and append that vector to the output when the trail produced any
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076EA60, 160 bytes, `ret 4`.
// Name: FableWin.pdb `?GetAllTrailsLastWeaponTrailPoints@CTCWeaponTrail@@QBEXAAV?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@...`
//   (void (vector<vector<pair<C3DVector,C3DVector> > >&) const); one caller (0x0078896F). Label correction: catalog
//   "WeaponTrail_ProcessCollisionPoints" -> CTCWeaponTrail::GetAllTrailsLastWeaponTrailPoints.
// Callees: the private CTCWeaponTrail::GetLastWeaponTrailPoints(vector&, const list<CWeaponTrailEntry>&) const 0x0076E4D0;
//   vector<pair<C3DVector,C3DVector> >'s copy constructor 0x0076FB00 (the push_back placement copy);
//   vector<vector<...> >::_M_insert_overflow(pos, x, const __false_type&, 1, true) 0x00770BB0; free 0x00BFEA14 (the
//   local vector's deallocate).
// Layout: the landed public GetLastWeaponTrailPoints(vector&, long) 0x0076E5F0 model: NoTrails +0x0c, Trail +0x48
//   (vector<list<CWeaponTrailEntry> >, 4-byte STLport lists).
// Shape: `for (long i = 0; i < NoTrails; ++i) { vector trailPoints; if (GetLastWeaponTrailPoints(trailPoints, i))
//   points.push_back(trailPoints); }` with the public (vector&, long) overload inlined (its `i < NoTrails` test and the
//   negative-index arm reading Trail[0]); STLport push_back with the placement copy's null test and `++_M_finish` as a
//   memory add; the overflow call's `__false_type()` tag is homed on the dead `points` argument slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/0076ea60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
// Leaf: ?GetAllTrailsLastWeaponTrailPoints@CTCWeaponTrail@@QBEXAAV?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@2@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCWeaponTrail.h"
typedef std::vector<std::pair<C3DVector,C3DVector> > PointPairs;
inline long CTCWeaponTrail::GetNoTrails() const {return NoTrails;}
inline bool CTCWeaponTrail::GetLastWeaponTrailPoints(PointPairs& points,long trailIndex) const
{
    if(trailIndex<NoTrails)
        return GetLastWeaponTrailPoints(points,trailIndex>=0?Trail[trailIndex]:Trail[0]);
    return false;
}
void CTCWeaponTrail::GetAllTrailsLastWeaponTrailPoints(std::vector<PointPairs>& points) const
{
    for(long i=0;i<GetNoTrails();++i){
        PointPairs trailPoints;
        if(GetLastWeaponTrailPoints(trailPoints,i))
            points.push_back(trailPoints);
    }
}
