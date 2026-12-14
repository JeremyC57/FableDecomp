#define FABLE_TEST_LINK_SUBJECT
#include <cstdlib>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCWeaponTrail.h"
typedef std::vector<std::pair<C3DVector,C3DVector> > PointPairs;
typedef std::vector<PointPairs> Trails;
typedef std::pair<C3DVector,C3DVector> Points;
typedef std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> TrailList;
template<class T> struct Range {T* first;T* last;T* limit;};
union WeaponMemory {unsigned long align;char bytes[sizeof(CTCWeaponTrail)];};
static WeaponMemory fixture;
static unsigned long lists[8];
static unsigned available,phase,readErrors,visits;
inline bool CTCWeaponTrail::GetLastWeaponTrailPoints(PointPairs& points,const TrailList& list)const {
    if(reinterpret_cast<const void*>(this)!=fixture.bytes || reinterpret_cast<const void*>(&list)!=lists+visits)++readErrors;
    unsigned i=visits++;unsigned count=(phase+i)%5;
    for(unsigned k=0;k<count;++k)points.push_back(Points(C3DVector(float(10*i+k),1,2),C3DVector(3,4,float(10*i+k))));
    return (available&(1<<i))!=0;
}
inline bool CTCWeaponTrail::GetLastWeaponTrailPoints(PointPairs& points,long trailIndex)const{
    return trailIndex<NoTrails && GetLastWeaponTrailPoints(points,trailIndex>=0?Trail[trailIndex]:Trail[0]);
}
static void verifyCollectorFixture(){
    Range<TrailList>& storage=*reinterpret_cast<Range<TrailList>*>(fixture.bytes+0x48);
    storage.first=reinterpret_cast<TrailList*>(lists);storage.last=storage.limit=storage.first+1;
    *reinterpret_cast<long*>(fixture.bytes+0x0c)=1;available=1;phase=0;visits=0;
    PointPairs points;if(!reinterpret_cast<CTCWeaponTrail*>(fixture.bytes)->GetLastWeaponTrailPoints(points,0) || visits!=1 || !points.empty())std::abort();
}
static void ensureStorageCopies(){
    PointPairs before;before.push_back(Points(C3DVector(1,2,3),C3DVector(4,5,6)));
    PointPairs after(before);Trails outputs;outputs.push_back(after);
    if(outputs[0][0].first.X!=1 || outputs[0][0].second.Z!=6)std::abort();
}
int main(){
    verifyCollectorFixture();ensureStorageCopies();
    unsigned cases=0;
    Range<TrailList>& trailData=*reinterpret_cast<Range<TrailList>*>(fixture.bytes+0x48);
    trailData.first=reinterpret_cast<TrailList*>(lists);
    for(unsigned n=0;n<=7;++n)for(available=0;available<128;++available)for(phase=0;phase<5;++phase){
        trailData.last=trailData.limit=trailData.first+n;*reinterpret_cast<long*>(fixture.bytes+0x0c)=n;
        Trails result;PointPairs preserved;preserved.push_back(Points(C3DVector(99,1,2),C3DVector(3,4,98)));result.push_back(preserved);
        visits=0;reinterpret_cast<CTCWeaponTrail*>(fixture.bytes)->GetAllTrailsLastWeaponTrailPoints(result);
        if(readErrors || visits!=n || result[0][0].first.X!=99 || result[0][0].second.Z!=98)return 1;
        unsigned expected=1;
        for(unsigned i=0;i<n;++i)if(available&(1<<i)){
            if(expected>=result.size() || result[expected].size()!=(phase+i)%5)return 2;
            for(unsigned k=0;k<result[expected].size();++k)
                if(result[expected][k].first.X!=float(10*i+k) || result[expected][k].second.Z!=float(10*i+k))return 3;
            ++expected;
        }
        if(result.size()!=expected)return 4;++cases;
    }
    std::printf("0076ea60_TEST PASS %u trail collections and nested vector copies\n",cases);return 0;
}
