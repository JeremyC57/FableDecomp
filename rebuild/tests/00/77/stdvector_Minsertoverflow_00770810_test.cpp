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
namespace std {
template<> void vector<Geometry>::_M_insert_overflow(Geometry*,const Geometry&,const std::__false_type&,unsigned int,bool);
}
class GrowList: public std::vector<Geometry> {
public:
    void grow(unsigned int i,const Geometry& value,unsigned int n,bool atEnd) {
        Geometry* position=i ? begin()+i : begin();
        _M_insert_overflow(position,value,std::__false_type(),n,atEnd);
    }
};
int main() {
    for(int n=1;n<=5;++n) for(int where=0;where<=2;++where) {
        GrowList rows; Geometry first,second,middle;
        first.push_back(makeEntry(10)); second.push_back(makeEntry(20)); middle.push_back(makeEntry(30));
        rows.grow(0,first,1,true); rows.grow(1,second,1,true);
        rows.grow(where,middle,n,where==2);
        if(rows.size()!=(unsigned)(n+2))return 1;
        for(int i=0;i<n+2;++i) {
            const float start=i<where?(i?20.0f:10.0f):i<where+n?30.0f:(i-n?20.0f:10.0f);
            if(!check(rows[i],1,start))return 2;
        }
        (*rows[where].begin()).Top.X=100;
        if(!check(middle,1,30))return 3;
    }
    puts("00770810_TEST PASS");
    return 0;
}
