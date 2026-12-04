#define FABLE_RETAIL_CREATURE_HIT_FLASH_COPY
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
int main() {
    for(int n=0;n<24;++n) {
        NCreatureHitNotification::CFlash src; src.CreationFrame=-2048+n;
        for(int j=0;j<n;++j) src.FlashGeometry.push_back(makeEntry((float)j+13));
        NCreatureHitNotification::CFlash copied(src);
        if(copied.CreationFrame!=src.CreationFrame || !check(copied.FlashGeometry,n,13))return 1;
        if(n) (*copied.FlashGeometry.begin()).Top.X=123456.0f;
        if(!check(src.FlashGeometry,n,13))return 2;
    }
    puts("00864f80_TEST PASS 24");
    return 0;
}
