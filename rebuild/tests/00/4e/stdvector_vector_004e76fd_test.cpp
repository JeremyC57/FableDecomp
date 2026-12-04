#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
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

typedef std::vector<Flash> Flashes;
static unsigned int seen, expected;
static bool observe;
namespace std {
template<> vector<Flash>::~vector();
template<> void FABLE_FASTCALL __destroy_aux<Flash*>(Flash* a,Flash* b,const __false_type&) {
    if (observe) {
        ++seen;
        if (a!=b && (unsigned int)(b-a)!=expected) seen=999;
    }
    for(;a!=b;++a) a->~Flash();
}
}
static Flash makeFlash(int v) {
    Flash flash;
    flash.CreationFrame=v;
    for(int j=0;j<v%4;++j)flash.FlashGeometry.push_back(makeEntry((float)(v+j)));
    return flash;
}

int main() {
    for (unsigned int size=0;size<17;++size) {
        void* storage=malloc(sizeof(Flashes));Flashes* flashes=new(storage) Flashes;
        observe=false;
        for(unsigned int i=0;i<size;++i){Flash f=makeFlash(7+i);flashes->push_back(f);}
        for(unsigned int j=0;j<size;++j)if(!checkFlash((*flashes)[j],(7+j)%4,(float)(7+j),7+j))return 1;
        expected=size;seen=0;observe=true;flashes->~Flashes();observe=false;
        if(seen!=1)return 2;free(storage);
    }
    puts("AUTO_TINY_004e76fd_TEST PASS");return 0;
}
