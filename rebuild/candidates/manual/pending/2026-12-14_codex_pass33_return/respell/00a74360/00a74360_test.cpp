#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_NAVIGATION_LINE_CALLER_PASS33
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_PHYSICS_MESH_BASELINE_PASS30
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_C2DLINEF_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#include "fable_assert.h"
#include "engine/C2DLineF.h"
#include "engine/CPlane.h"
#include "engine/CPhysicsMesh.h"
#include "engine/GFAngles.h"


namespace {
typedef CArray<C2DLineF> Lines;
typedef std::vector<Lines> Layers;
typedef std::vector<C2DLineF> Segments;
typedef void (CPhysicsMesh::*Builder)();
Builder build;
typedef long (CPhysicsMesh::*Counter)() const;
Counter countLayers;
Builder rebuild;
template<Counter c,Builder b> struct Hooks {
    Hooks() { countLayers=c; rebuild=b; }
    static Hooks instance;
};
template<Counter c,Builder b> Hooks<c,b> Hooks<c,b>::instance;
template struct Hooks<&CPhysicsMesh::CalculateNumberOfNavigationLineLevels,
                      &CPhysicsMesh::CalculateLayeredNavigationLineInfo>;
template<Builder fn> struct Access {
    Access() { build=fn; }
    static Access instance;
};
template<Builder fn> Access<fn> Access<fn>::instance;
template struct Access<&CPhysicsMesh::CalculateNavigationLineInfo>;
union Image { unsigned long align; unsigned char data[sizeof(CPhysicsMesh)]; } mesh;
long levels;
unsigned calls, seen, limit;
Layers* layers;
}
inline long CPhysicsMesh::CalculateNumberOfNavigationLineLevels() const
{
    assert(static_cast<const void*>(this)==mesh.data && !calls++);
    return levels;
}
inline void CPhysicsMesh::CalculateLayeredNavigationLineInfo()
{
    assert(static_cast<void*>(this)==mesh.data && calls++==1 && seen==limit);
    assert(layers->size()==limit);
    for (unsigned i=0;i<limit;++i) assert((*layers)[i].empty());
}
namespace std {
template<> inline C2DLineF* vector<C2DLineF>::erase(C2DLineF* a,C2DLineF* b)
{
    assert(this==&(*layers)[seen++] && a==begin() && b==end());
    _M_finish=_M_start;
    return begin();
}
template<> inline Lines* vector<Lines>::erase(Lines* a,Lines* b)
{
    assert(this==layers && b==end() && a==begin()+limit);
    while (_M_finish!=a) (--_M_finish)->~Lines();
    return a;
}
template<> inline Segments& vector<C2DLineF>::operator=(const Segments& source)
{
    assert(source.empty() && empty());
    return *this;
}
}
int main()
{
    CPhysicsMesh* owner=reinterpret_cast<CPhysicsMesh*>(mesh.data);
    layers=new (mesh.data+0x48) Layers;
    limit=levels=1;
    layers->resize(1,Lines());
    assert((owner->*countLayers)()==1);
    (*layers)[0].clear();
    (owner->*rebuild)();
    assert(calls==2);
    layers->~Layers();
    for(unsigned t=0; t<2048; ++t) {
        memset(mesh.data,0,sizeof(mesh.data));
        levels=long(t%10)-2;
        limit=levels>0 ? levels : 1;
        bool flag=(t&128)!=0;
        mesh.data[12]=flag;
        layers=new (mesh.data+0x48) Layers;
        unsigned initial=(t/10)%9;
        layers->resize(initial,Lines());
        for (unsigned j=0;j<initial;++j) {
            Lines& list=(*layers)[j];
            list.push_back(C2DLineF(C3DVector(1,2,3),C3DVector(4,5,6)));
        }
        calls=seen=0;
        (owner->*build)();
        assert(calls==2 && seen==limit && mesh.data[12]==(flag || levels!=0));
        layers->~Layers();
    }
    puts("00a74360_TEST PASS (2048 level counts and resizes)");
    return 0;
}
