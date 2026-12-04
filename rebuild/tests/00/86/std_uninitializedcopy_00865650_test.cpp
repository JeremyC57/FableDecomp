#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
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
    for(int n=0;n<12;++n) {
        Flash src[12]; 
        for(int i=0;i<12;++i) { src[i].CreationFrame=100+i; for(int j=0;j<i%4+1;++j) src[i].FlashGeometry.push_back(makeEntry((float)(10*i+j))); }
        void* storage=malloc(12*sizeof(Flash)); if(!storage)return 1;
        Flash* out=static_cast<Flash*>(storage);
        Flash* end=std::__uninitialized_copy<Flash*,Flash*>((Flash*)src,(Flash*)src+n,out,std::__false_type());
        if(end!=out+n)return 2;
        for(int j=0;j<n;++j) { const int i=j;
            if(!check(out[j].FlashGeometry,i%4+1,(float)(10*i)))return 3;
            if(out[j].CreationFrame!=100+i)return 5;
            (*out[j].FlashGeometry.begin()).Top.X=-17;
            if(!check(src[i].FlashGeometry,i%4+1,(float)(10*i)))return 4;
            out[j].~Flash();
        }
        free(storage);
    }
    puts("00865650_TEST PASS");
    return 0;
}
