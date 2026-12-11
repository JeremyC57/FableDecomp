#include <stdio.h>
#include <math.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00723e50.cpp"
#else
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_MESH_DUMMY_INVERSE_STEP_PASS26
// Inferred: retail subtracts the exact single-precision quarter-turn at 0x00723E6D.
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_GROUPED_SUM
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
#ifdef FABLE_TEST_REAL_PHYSICS_SLOTS
extern "C" void __fastcall RealUpdate(void*,int);
extern "C" float __fastcall RealFacing(void*,int);
#pragma comment(linker,"/alternatename:@RealUpdate@8=?UpdateOldRHSet@CTCPhysicsStandard@@MAEXXZ")
#pragma comment(linker,"/alternatename:@RealFacing@8=?GetFacingAngleXY@CTCPhysicsStandard@@UBEMXZ")
// 00723930 calls GetWorld then the genuine static CWorld::GetFrame. Frame one differs from the initially zero retained stamp.
extern "C" int& __fastcall TestWorld(void*,int) { static int world; return world; }
extern "C" long __fastcall TestFrame() { return 1; }
#pragma comment(linker,"/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@TestWorld@8")
#pragma comment(linker,"/alternatename:?GetFrame@CWorld@@SIJXZ=@TestFrame@0")
#endif
static void __fastcall UpdateOld(void* self, int) {
    check(self==instance.physics() && instance.calls==0);
    #ifdef FABLE_TEST_REAL_PHYSICS_SLOTS
    RealUpdate(self,0);
#else
    instance.previous()=instance.current();
#endif
    ++instance.calls;
}
static float __fastcall Facing(void* self,int) {
    check(self==instance.physics() && instance.calls==1); ++instance.calls;
#ifdef FABLE_TEST_REAL_PHYSICS_SLOTS
    return RealFacing(self,0);
#else
    return instance.heading;
#endif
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
    return fabs(a.X-b.X)<0.001f && fabs(a.Y-b.Y)<0.001f && fabs(a.Z-b.Z)<0.001f;
}
static void exercise(float heading, const C3DVector& input, int alias)
{
    memset(&instance.object,0,sizeof instance.object);
    instance.table[63]=reinterpret_cast<void*>(&Facing);
    instance.table[95]=reinterpret_cast<void*>(&UpdateOld);
    *reinterpret_cast<void***>(instance.object.raw)=instance.table;
    instance.heading=heading;instance.calls=0;
    C3DVector old_up(2,3,4),old_forward(5,-7,2);
#ifdef FABLE_TEST_REAL_PHYSICS_SLOTS
    old_forward.X=(float)sin(heading*6.2831854820251465);
    old_forward.Y=(float)cos(heading*6.2831854820251465);
#endif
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
    #ifdef FABLE_TEST_REAL_PHYSICS_SLOTS
    heading=(float)atan2(old_forward.X,old_forward.Y)*0.15915494f;
    if(heading<0.0f) heading+=1.0f;
#endif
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
    if(failures) {printf("FAIL %u\n",failures);return 1;}
    puts("00723e50_TEST PASS (48 cases)");return 0;
}
