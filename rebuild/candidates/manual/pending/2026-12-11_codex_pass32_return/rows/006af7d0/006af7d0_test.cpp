#include <math.h>
#include <stdio.h>
#include <float.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "006af7d0.cpp"
#else
#define FABLE_RETAIL_C3DVECTOR_CROSS_GROUP_LEADING_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
// CTCPhysicsBase::ImpulseRespondToCollision(const CPhysicsCollideResponse&, C3DVector&) const -- remove motion into an impact plane
// Grade: DIFFER(612v612) -- The original scoped axis locals on the shared physics headers improve the shape, but the response-basis computations and x87 operands differ.
// Leaf: ?ImpulseRespondToCollision@CTCPhysicsBase@@IBEXABVCPhysicsCollideResponse@@AAVC3DVector@@@Z
// Retail: 0x006AF7D0, 612 bytes, const thiscall.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE_COLLISION
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#include "fable_string.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsCollideResponse.h"

namespace NGlobalConsole { extern bool GJossTestPhysics; }


#endif
namespace NGlobalConsole { bool GJossTestPhysics=false; }
struct TestPhysics : CTCPhysicsBase { using CTCPhysicsBase::ImpulseRespondToCollision; };
static int calls, failures;
static C3DVector before[2];
C3DVector& C3DVector::AccurateNormalise()
{
    if(calls>=2) { ++failures; return *this; }
    before[calls++]=*this;
    float k=1.0f/(float)sqrt(X*X+Y*Y+Z*Z);
    X*=k; Y*=k; Z*=k; return *this;
}
static bool close(float a,float b)
{
    return fabs(a-b)<0.00002f;
}
static bool same(const C3DVector& a,const C3DVector& b)
{
    return close(a.X,b.X)&&close(a.Y,b.Y)&&close(a.Z,b.Z);
}
static C3DVector unit(float a,float b,float c)
{
    double k=1.0/sqrt(a*a+b*b+c*c);
    return C3DVector((float)(a*k),(float)(b*k),(float)(c*k));
}
static C3DVector cross(const C3DVector& a,const C3DVector& b)
{
    return C3DVector(a.Y*b.Z-a.Z*b.Y,a.Z*b.X-a.X*b.Z,a.X*b.Y-a.Y*b.X);
}
static void test(const C3DVector& n, C3DVector v, bool alternate)
{
    void* storage[sizeof(TestPhysics)/4+1];
    TestPhysics* physics=(TestPhysics*)storage;
    CPhysicsCollideResponse response;
    response.CollideNormal=n;
    NGlobalConsole::GJossTestPhysics=alternate; calls=0;
    const float dot=n.X*v.X+n.Y*v.Y+n.Z*v.Z;
    const bool remove=!alternate||dot<0;
    const C3DVector expected(remove ? v.X-dot*n.X : v.X,
                             remove ? v.Y-dot*n.Y : v.Y,
                             remove ? v.Z-dot*n.Z : v.Z);
    physics->ImpulseRespondToCollision(response,v);
    if(!same(v,expected) || calls!=(alternate?2:0)) ++failures;
    if(alternate) {
        const C3DVector reference=n.Y>n.Z ? C3DVector(0,0,1) : C3DVector(0,1,0);
        C3DVector x=cross(n,reference);
        C3DVector y=cross(n,unit(x.X,x.Y,x.Z));
        if(!same(before[0],x)||!same(before[1],y)) ++failures;
    }
}
int main()
{
    const C3DVector normals[]={C3DVector(1,0,0),C3DVector(0,1,0),C3DVector(0,0,1),
        unit(2,3,4),unit(2,4,3),unit(3,-1,2),unit(3,2,2)};
    const C3DVector velocities[]={C3DVector(0,0,0),C3DVector(4,2,8),C3DVector(-4,-2,-8),C3DVector(-1,5,-3)};
    for(int a=0;a<2;++a)
        for(int i=0;i<7;++i)
            for(int j=0;j<4;++j) test(normals[i],velocities[j],a!=0);
    if(failures){ printf("%d failures\n",failures);return 1; }
    puts("006af7d0_TEST PASS"); return 0;
}
