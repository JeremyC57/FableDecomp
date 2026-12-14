#define FABLE_TEST_LINK_SUBJECT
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
#ifdef _MSC_VER
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#endif
#include "fable_assert.h"
#include "engine/C2DLineF.h"
#include "engine/CPlane.h"
#include "engine/CPhysicsMesh.h"
#include "engine/GFAngles.h"

typedef CVectorMap<CCharString,C3DHelperPoint,CCompareString<C3DHelperPoint> > HelperMap;
template<> HelperMap::iterator HelperMap::LowerBound(const CCharString&);

#include <stdio.h>
#include <string.h>
#include <assert.h>
namespace {
struct TestEntry { const char* key; long payload[4]; };
struct TestMap { TestEntry* first; TestEntry* last; TestEntry* allocated; long compare; };
}
inline bool CCharString::FastCompare(const CCharString& other) const
{
    return strcmp(reinterpret_cast<const char*>(PStringData),
                  reinterpret_cast<const char*>(other.PStringData))<0;
}
int main()
{
    char words[64][8];
    for (unsigned i=0;i<64;++i) sprintf(words[i],"%02u",i);
    TestEntry entries[16];
    TestMap m={entries,entries,entries+16,0};
    assert(sizeof(m)==sizeof(HelperMap));
    assert(sizeof(TestEntry)==sizeof(HelperMap::value_type));
    for (unsigned trial=0;trial<8192;++trial) {
        unsigned n=trial%17;
        unsigned step=(trial/17)%4;
        unsigned start=(trial/68)%13;
        for (unsigned j=0;j<n;++j) entries[j].key=words[start+step*j];
        m.last=entries+n;
        const char* key=words[(trial/7)%64];
        unsigned expected=0;
        while (expected<n && strcmp(entries[expected].key,key)<0) ++expected;
        const CCharString& wanted=*reinterpret_cast<const CCharString*>(&key);
        assert(!wanted.FastCompare(wanted));
        HelperMap::iterator found=reinterpret_cast<HelperMap*>(&m)->LowerBound(wanted);
        assert(static_cast<void*>(found)==entries+expected);
    }
    puts("00a747b0_TEST PASS (8192 lower bounds)");
    return 0;
}
