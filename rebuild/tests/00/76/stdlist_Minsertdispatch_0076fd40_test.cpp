#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_ONLY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CTCCreatureHitNotification.h"
#include <stdio.h>
#include <stdlib.h>
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Geometry;
static Entry makeEntry(float x) {
    return Entry(C3DVector(x,x+1,x+2),C3DVector(x+3,x+4,x+5),x+6);
}
static bool check(const Geometry& points,int count,float start) {
    int n=0;
    for(Geometry::const_iterator it=points.begin();it!=points.end();++it,++n) {
        const Entry& e=*it;
        float x=start+n;
        if(e.Top.X!=x || e.Top.Y!=x+1 || e.Top.Z!=x+2 || e.Bottom.X!=x+3 || e.Bottom.Y!=x+4 || e.Bottom.Z!=x+5 || e.CreationTime!=x+6) return false;
    }
    return n==count;
}
typedef Geometry::iterator Iter;
typedef Geometry::const_iterator Const;
typedef NCreatureHitNotification::CFlash Flash;
static bool checkFlash(const Flash& flash,int n,float start,long frame) {
    return flash.CreationFrame==frame && check(flash.FlashGeometry,n,start);
}
int main() {
    for(int n=0;n<16;++n) {
        Geometry src,dst; dst.push_back(makeEntry(100));
        for(int j=0;j<n;++j) src.push_back(makeEntry((float)j));
        const Geometry& from=src;
        dst._M_insert_dispatch(dst.begin(),from.begin(),from.end(),std::__false_type());
        const Geometry& actual=dst; Geometry::const_iterator it=actual.begin();
        for(int j=0;j<n;++j,++it) if((*it).Top.X!=j||(*it).CreationTime!=(float)(j+6)) return 1;
        if(it==actual.end()||(*it).Top.X!=100) return 2;
        ++it; if(it!=actual.end()||!check(src,n,0)) return 3;
    }
    puts("0076fd40_TEST PASS");
    return 0;
}
