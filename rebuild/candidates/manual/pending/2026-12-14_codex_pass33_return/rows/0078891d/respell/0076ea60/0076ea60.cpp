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
