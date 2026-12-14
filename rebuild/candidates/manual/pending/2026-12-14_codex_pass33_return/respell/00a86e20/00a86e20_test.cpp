#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#include <stdio.h>
#include <new>
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
static unsigned long stamps[65536];
unsigned long g_PhysicsFacesQueryStamp;
unsigned long* g_PhysicsFacesTriangleStamps=stamps;
struct Probe : CPhysicsFacesSegmentLeaf {
    void collect(std::vector<long>& out) const {
        C3DVector point;
        CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(0,point,point,out);
    }
};
int main(){
    union {double align;unsigned char data[sizeof(Probe)];} storage;
    Probe* subject=reinterpret_cast<Probe*>(storage.data);
    typedef CArray<unsigned short> List;
    for(unsigned n=0;n<4096;++n){
        List* v=new(&subject->TriangleListIndex) List();
        unsigned count=n%151, groups=1+(n%47), unique=count<groups?count:groups;
        for(unsigned j=0;j<count;++j)v->push_back(static_cast<unsigned short>(65535-n*37+j%groups));
        std::vector<long> out;
        if(n&1)out.push_back(-1);
        unsigned start=out.size();
        ++g_PhysicsFacesQueryStamp;
        subject->collect(out);subject->collect(out);
        if(out.size()!=start+unique)return 1;
        if(start && out[0]!=-1)return 2;
        ++g_PhysicsFacesQueryStamp;subject->collect(out);
        if(out.size()!=start+unique*2)return 3;
        for(unsigned i=0;i<unique;++i){
            unsigned short key=(*v)[i];
            if(out[start+i]!=key || out[start+unique+i]!=key || stamps[key]!=g_PhysicsFacesQueryStamp)return 4;
        }
        v->~List();
    }
    puts("00a86e20_TEST PASS 4096 triangle and stamp cases");
    return 0;
}
