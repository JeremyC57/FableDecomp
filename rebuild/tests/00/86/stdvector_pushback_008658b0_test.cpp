#define FABLE_RETAIL_STLP_VECTOR_C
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
namespace std { template<> void vector<Flash>::push_back(const Flash&); }
static Flash makeFlash(int v) {
    Flash flash;
    flash.CreationFrame=v;
    for(int j=0;j<v%4;++j)flash.FlashGeometry.push_back(makeEntry((float)(v+j)));
    return flash;
}

int main() {
    for(unsigned int size=1;size<=26;++size) {
        std::vector<Flash> flashes;
        for(unsigned int j=0;j<size;++j) {
            Flash f=makeFlash(10+j);flashes.push_back(f);
            f.CreationFrame=-1;f.FlashGeometry.push_back(makeEntry(99));
            if(flashes.size()!=j+1)return 1;
            for(unsigned int i=0;i<=j;++i)
                if(!checkFlash(flashes[i],(10+i)%4,(float)(10+i),10+i))return 2;
        }
    }
    puts("008658b0_TEST PASS");return 0;
}
template void std::vector<Flash>::_M_insert_overflow(Flash*,const Flash&,const std::__false_type&,unsigned int,bool);
template std::list<Entry>::~list();
