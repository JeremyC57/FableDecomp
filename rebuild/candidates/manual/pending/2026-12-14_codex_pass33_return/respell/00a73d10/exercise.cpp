#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define TEST_GROUP
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SOURCE_DEST_SUMS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_MATRIX
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVIGATION
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_MESH_VOLUME_POINT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/C3DMeshVolume.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CPlane.h"
template<class T> union Image {
    unsigned long alignment;
    unsigned char storage[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(storage); }
    void write(unsigned offset,const void* value) {
        assert(offset+4<=sizeof(T));
        memcpy(storage+offset,value,4);
    }
};
#ifdef TEST_FORWARD
static C3DVector point;
static const CContainmentVolume* expected;
static unsigned calls;
inline bool CContainmentVolume::IsContainingPoint(const C3DVector& value) const {
    assert(this==expected && &value==&point);
    ++calls;
    return value.X>value.Z;
}
int main() {
    Image<C3DMeshVolume> record={0};
    Image<CContainmentVolume> volumes[4]={0};
    assert(sizeof(C3DMeshVolume)==12);
    for(int i=0;i<8192;++i) {
        expected=volumes[i%4].get();
        record.write(4,&expected);
        point.X=float(i%13); point.Y=-float(i%19); point.Z=float(i%11);
        calls=0;
        assert(record.get()->IsContainingPoint(point)==(point.X>point.Z) && calls==1);
        if(!i) expected->IsContainingPoint(point);
    }
    puts("00a2e710_TEST PASS 8192");
}
#else
typedef std::pair<long,C3DMeshVolume> Entry;
static Image<Entry> records[6];
static Image<CPhysicsMesh> mesh;
static C3DVector point;
static void setCount(long count) {
    Entry* list=records[0].get();
    Entry* last=list+count;
    mesh.write(0x54,&list);
    mesh.write(0x58,&last);
    mesh.write(0x5c,&last);
}
#ifdef TEST_GROUP
static CPlane planes[6][2];
static Image<CContainmentVolume> volumes[6];
static Image<CPhysicsMeshObject> object;
static void component(C3DVector& v,int axis,float value) {
    v.X=axis==0?value:0;
    v.Y=axis==1?value:0;
    v.Z=axis==2?value:0;
}
static void setup(long i,long count,long axis) {
    for(long j=0;j<count;++j) {
        const CContainmentVolume* target=volumes[j].get();
        CPlane* p=planes[j];
        component(p[0].Normal,axis,1);
        component(p[1].Normal,axis,-1);
        p[0].Distance=float(2*j-5);
        p[1].Distance=float(1-2*j);
        unsigned size=(i%17==0 && j==2)?0:2;
        volumes[j].write(4,&p);
        volumes[j].write(8,&size);
        records[j].write(8,&target);
    }
}
#else
static unsigned visits;
static long hit;
inline bool C3DMeshVolume::IsContainingPoint(const C3DVector& value) const {
    assert(&value==&point && this==&records[visits].get()->second);
    return long(visits++)==hit;
}
#endif
int main() {
    assert(sizeof(Entry)==16 && sizeof(records[0])==16);
#ifdef TEST_GROUP
    CPhysicsMesh* base=mesh.get();
    object.write(4,&base);
    const float matrix[12]={1,0,0, 0,1,0, 0,0,1, 7,-3,11};
    memcpy(object.storage+8,matrix,sizeof matrix);
#else
    records[0].get()->second.IsContainingPoint(point);
#endif
    for(long i=0;i<8192;++i) {
        long count=i%7;
        setCount(count);
        long answer=0;
        for(long j=0;j<count;++j) {
            long level=10*j-21;
            records[j].write(0,&level);
        }
#ifdef TEST_GROUP
        long axis=(i/7)%3;
        float x=float((i/21)%37-14)*0.5f;
        setup(i,count,axis);
        component(point,axis,x);
        for(long j=0;j<count;++j) {
            if((i%17==0 && j==2) || (x>float(2*j-5) && x<float(2*j-1))) {
                answer=10*j-21;
                break;
            }
        }
        C3DVector world(point.X+7,point.Y-3,point.Z+11);
        assert(object.get()->GetNavigationLevelAt(world)==answer);
#else
        hit=(i/7)%8-1;
        visits=0;
        point.X=float(i); point.Y=-float(i); point.Z=1;
        if(hit>=0 && hit<count) answer=10*hit-21;
#endif
        assert(mesh.get()->GetNavigationLevelAt(point)==answer);
#ifndef TEST_GROUP
        assert(visits==unsigned(answer?hit+1:count));
#endif
    }
#ifdef TEST_GROUP
    puts("00a73d10_GROUP PASS 8192");
#else
    puts("00a73d10_TEST PASS 8192");
#endif
}
#endif
