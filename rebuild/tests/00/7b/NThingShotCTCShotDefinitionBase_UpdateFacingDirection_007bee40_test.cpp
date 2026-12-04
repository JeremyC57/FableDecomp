#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;

#ifndef FABLE_TEST_SEPARATE_NORMALISER
#include "../src/compiled/00/a1/C3DVector_AccurateNormalise_00a14440.cpp"
#endif

class FacingProbe : public NThingShot::CTCShotDefinitionBase {
public:
    void UpdateForTest() { NThingShot::CTCShotDefinitionBase::UpdateFacingDirection(); }
};

struct ThreeFloats { float x, y, z; };
union AlignedStorage {
    void* alignment;
    unsigned char bytes[1024];
};

static unsigned calls;
static float result[6];
static void* expectedPhysics;
static bool receiverMatched;

#ifdef _MSC_VER
static void __fastcall ObserveBasis(void* physics, void*, const CRightHandedSet& basis)
#else
static void ObserveBasis(void* physics, const CRightHandedSet& basis)
#endif
{
    ++calls;
    receiverMatched = physics == expectedPhysics;
    memcpy(result, &basis, sizeof(result));
}

static bool nearValue(double a, double b) { return fabs(a-b) < 0.00002; }

static bool RunCase(bool face, bool hasPhysics, const ThreeFloats& start, const ThreeFloats& end)
{
    AlignedStorage shot = {0}, thing = {0}, def = {0}, physics = {0};
    void* table[80] = {0};
#ifdef _MSC_VER
    table[75] = (void*)&ObserveBasis;
#else
    table[76] = (void*)&ObserveBasis;
#endif
    void* v = table;
    memcpy(physics.bytes, &v, sizeof(v));
    memcpy(physics.bytes+0x0c, &end, sizeof(end));
    memcpy(physics.bytes+0x18, &start, sizeof(start));
    v = hasPhysics ? physics.bytes : 0;
    memcpy(thing.bytes+0x60, &v, sizeof(v));
    v = thing.bytes;
    memcpy(shot.bytes+0x04, &v, sizeof(v));
    v = def.bytes;
    memcpy(shot.bytes+0x38, &v, sizeof(v));
    def.bytes[0x88] = face;
    calls = 0;
    receiverMatched = false;
    expectedPhysics = physics.bytes;
    memset(result, 0, sizeof(result));
    reinterpret_cast<FacingProbe*>(shot.bytes)->UpdateForTest();

    const double x=end.x-start.x, y=end.y-start.y, z=end.z-start.z;
    const double length=sqrt(x*x+y*y+z*z);
    const double xy=sqrt(x*x+y*y);
    bool changes=face && hasPhysics && length>DELTA_NOTIONAL_ZERO && xy/length>DELTA_NOTIONAL_ZERO;
    if (!changes) return calls==0;
    if (calls!=1 || !receiverMatched) return false;
    const double expected[6]={-x*z/(length*xy),-y*z/(length*xy),xy/length,x/length,y/length,z/length};
    for (int i=0;i<6;++i)
        if (!nearValue(result[i],expected[i])) return false;
    return true;
}

int main()
{
    const ThreeFloats start[]={{0,0,0},{2.5f,-4,1.5f}};
    const ThreeFloats displacement[]={{0,0,0},{1,0,0},{-1,0,0},{0,1,0},{0,0,1},{0,0,-3},
        {0.00002f,0,0},{0.001f,0,0},{0.00001f,0,1},{0.001f,0,1},{3,-4,12},{-2,-3,-6}};
    unsigned count=0;
    for(unsigned i=0;i<sizeof(start)/sizeof(start[0]);++i)
        for(unsigned j=0;j<sizeof(displacement)/sizeof(displacement[0]);++j)
            for(unsigned flags=0;flags<4;++flags) {
                ThreeFloats end={start[i].x+displacement[j].x,start[i].y+displacement[j].y,start[i].z+displacement[j].z};
                if (!RunCase((flags&1)!=0,(flags&2)!=0,start[i],end)) {
                    printf("007bee40_TEST FAIL %u %u %u %u\n",i,j,flags,calls);
                    return 1;
                }
                ++count;
            }
    printf("007bee40_TEST PASS %u\n",count);
    return count==96?0:1;
}