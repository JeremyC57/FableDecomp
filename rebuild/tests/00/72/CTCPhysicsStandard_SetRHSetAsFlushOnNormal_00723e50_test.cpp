#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <math.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00723e50.cpp"
#else
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_MESH_DUMMY_INVERSE_STEP_PASS26
// Inferred: retail subtracts the exact single-precision quarter-turn at 0x00723E6D.
#define FABLE_RETAIL_TRIG_GROUPED_RESULT
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLUSHNORMAL_PASS26
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_INITFROMANGLES_GFSIN
#define FABLE_RETAIL_C3DVECTOR_ANGLE_FORMALS_MAGNITUDE_PASS26
#include "engine/CTCPhysicsStandard.h"
#ifdef _MSC_VER
#pragma intrinsic(sin,cos)
#endif
#endif

// Native ABI fixture for a virtual object supplied by the engine. The original retail table contains slots 0..98.
struct TestObject {
    void* table[99];
    union { double alignment; unsigned char raw[sizeof(CTCPhysicsStandard)]; } object;
    float heading;
    unsigned calls;
    CTCPhysicsStandard* physics() { return reinterpret_cast<CTCPhysicsStandard*>(object.raw); }
    CRightHandedSet& current() { return *reinterpret_cast<CRightHandedSet*>(object.raw+0x50); }
    CRightHandedSet& previous() { return *reinterpret_cast<CRightHandedSet*>(object.raw+0x68); }
};
static TestObject instance;
static unsigned failures;
static void check(bool b) { if(!b) ++failures; }

static void __fastcall UpdateOld(void* self, int) {
    check(self==instance.physics() && instance.calls==0);
    instance.previous()=instance.current();

    ++instance.calls;
}
static float __fastcall Facing(void* self,int) {
    check(self==instance.physics() && instance.calls==1); ++instance.calls;
    return instance.heading;

}
unsigned long GFastOneOverSqrtTable[128];
static void init_table()
{
    for(unsigned i=0;i<128;++i) {
        float a=(i<64?2.0f:1.0f)*(1.0f+((i&63)+0.5f)/64.0f);
        float r=1.0f/(float)sqrt(a); unsigned bits;memcpy(&bits,&r,4);
        GFastOneOverSqrtTable[i]=(bits>>15)&255;
    }
}
static bool same(const C3DVector& a,const C3DVector& b) {
    return fabs((double)a.X-b.X)<0.001f && fabs((double)a.Y-b.Y)<0.001f && fabs((double)a.Z-b.Z)<0.001f;
}
static void exercise(float heading, const C3DVector& input, int alias)
{
    memset(&instance.object,0,sizeof instance.object);
    instance.table[63]=reinterpret_cast<void*>(&Facing);
    instance.table[95]=reinterpret_cast<void*>(&UpdateOld);
    *reinterpret_cast<void***>(instance.object.raw)=instance.table;
    instance.heading=heading;instance.calls=0;
    C3DVector old_up(2,3,4),old_forward(5,-7,2);

    instance.current().SetUp(old_up);instance.current().SetForward(old_forward);
    instance.previous().SetUp(C3DVector(7,8,9));instance.previous().SetForward(C3DVector(-3,-2,-1));
    const C3DVector* normal=&input;
    const C3DVector* expected_normal=&input;
    if(alias==1 || alias==2) {
        normal=alias==1?&instance.current().GetForward():&instance.previous().GetForward(); expected_normal=&old_forward;
    }
    if(alias==3 || alias==4) {
        normal=alias==3?&instance.current().GetUp():&instance.previous().GetUp();expected_normal=&old_up;
    }

    const double rad=(heading-.25f)*6.2831854820251465;
    const float rx=(float)sin(rad),ry=(float)cos(rad);
    C3DVector expected(ry*expected_normal->Z,-rx*expected_normal->Z,rx*expected_normal->Y-ry*expected_normal->X);
    const double length=sqrt(expected.X*expected.X+expected.Y*expected.Y+expected.Z*expected.Z);
    if(length) { expected.X/=length;expected.Y/=length;expected.Z/=length; }
    instance.physics()->CTCPhysicsStandard::SetRHSetAsFlushOnNormal(*normal);
    check(instance.calls==2);
    check(same(instance.previous().GetForward(),old_forward) && same(instance.previous().GetUp(),old_up));
    check(same(instance.current().GetForward(),expected));
    check(same(instance.current().GetUp(),alias==1?expected:*expected_normal));
}
int main()
{
    init_table();
    const float headings[]={0,.125f,.25f,.5f,.75f,-.125f};
    const C3DVector normals[]={C3DVector(0,0,1),C3DVector(2,4,-1),C3DVector(1,0,0),C3DVector(0,0,0)};
    for(int h=0;h<6;++h) {
        for(int n=0;n<4;++n) exercise(headings[h],normals[n],0);
        for(int a=1;a<=4;++a) exercise(headings[h],normals[0],a);
    }
    unsigned state=0x79e4192u;
    for(unsigned i=0;i<2048;++i) {
        state=1664525u*state+1013904223u;
        const float heading=(int((state>>6)&8191)-4096)/1024.0f;
        state=1664525u*state+1013904223u;
        const float x=(int((state>>9)&255)-127)/8.0f;
        const float y=(int((state>>18)&255)-127)/8.0f;
        const float z=(1+int(state&127))/8.0f*(i&1?-1.0f:1.0f);
        const C3DVector normal(x,y,z);
        for(int alias=0;alias<=4;++alias) exercise(heading,normal,alias);
    }
    if(failures) {printf("FAIL %u\n",failures);return 1;}
    puts("00723e50_TEST PASS (10288 heading, normal and alias cases)");return 0;
}
