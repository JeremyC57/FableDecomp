#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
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
template<> void vector<Flash>::_M_insert_overflow(Flash*,const Flash&,const __false_type&,unsigned int,bool);
}
class GrowFlashes : public std::vector<Flash> {
public:
    void grow(unsigned int pos, const Flash& value, unsigned int count) {
        Flash* destination = pos ? begin()+pos : begin();
        _M_insert_overflow(destination, value, std::__false_type(), count, pos==size());
    }
};
static Flash makeFlash(int v) {
    Flash flash;
    flash.CreationFrame=v;
    for(int j=0;j<v%4;++j)flash.FlashGeometry.push_back(makeEntry((float)(v+j)));
    return flash;
}
int main() {
    for(unsigned int size=0;size<=6;++size) for(unsigned int where=0;where<=size;++where) {
        for(unsigned int count=1;count<=4;++count) {
            GrowFlashes flashes;
            for(unsigned int j=0;j<size;++j){Flash item=makeFlash(10+j);flashes.grow(j,item,1);}
            Flash value=makeFlash(31);flashes.grow(where,value,count);
            if(flashes.size()!=size+count) return 1;
            for(unsigned int i=0;i<flashes.size();++i) {
                int tag=i<where?10+i:i<where+count?31:10+i-count;
                if(!checkFlash(flashes[i],tag%4,(float)tag,tag))return 2;
            }
            flashes[where].FlashGeometry.push_back(makeEntry(90));
            if(!checkFlash(value,3,31,31))return 3;
        }
    }
    puts("008657e0_TEST PASS");return 0;
}
template std::list<Entry>::~list();

// Supply the range helper to this separately linked, single-unit fixture.
template void FABLE_FASTCALL std::__destroy_aux<Flash*>(Flash*,Flash*,const std::__false_type&);
