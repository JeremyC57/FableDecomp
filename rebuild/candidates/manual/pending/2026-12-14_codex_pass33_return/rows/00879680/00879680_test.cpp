#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_PROJECTILE_UPDATE_PASS28
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF

#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_CROSS_MEMBER_ALL_GROUP_PASS23
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#include "engine/CThingGameObject.h"
#include "engine/NCameraModes_CProjectileWeapon.h"
#include "engine/CCameraModeDef.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"


#include <stdio.h>
#include <math.h>
#include <string.h>
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
static C3DVector input;
static float actual;
typedef NCameraModes::CProjectileWeapon Camera;
typedef float (Camera::*Solve)(const C3DVector&) const;
static Solve solve;
template<Solve fn> struct Access {
    Access() { solve=fn; }
    static Access instance;
};
template<Solve fn> Access<fn> Access<fn>::instance;
template struct Access<&Camera::GetPhiForPosition>;
#ifndef FABLE_TEST_WITH_CAMERA_OWNERS
// Test-only construction of the external STLport const range copy. It is
// used by both the growth and extension paths of vector<float> assignment.
namespace std {
template<class I,class O> O FABLE_FASTCALL __uninitialized_copy(I first,I last,O out,const __true_type&)
{
    for (;first!=last;++first,++out) *out=*first;
    return out;
}
template float* FABLE_FASTCALL __uninitialized_copy<const float*,float*>(const float*,const float*,float*,const __true_type&);
}
#endif
template<class T> T& field(void* image,unsigned offset)
{
    return *reinterpret_cast<T*>(static_cast<char*>(image)+offset);
}
#ifndef FABLE_TEST_WITH_CAMERA_OWNERS
const CThingGameObject* NCameraModes::CBase::GetObservedThing() const
{
    void* manager = field<void*>(const_cast<CBase*>(this), 0x40);
    void* handle = field<void*>(manager, 0x104);
    return field<const CThingGameObject*>(handle, 0);
}
const C3DVector& CThing::GetPos() const
{
    return field<C3DVector>(field<void*>(const_cast<CThing*>(this), 0x60), 0xc);
}
#endif
static double turn(double value) { return value-floor(value); }
int main()
{
    unsigned direct=0,tangent=0,cotangent=0;
    const double tau=6.283185307179586;
    for(unsigned n=0;n<1536;++n) {
        unsigned camera[70]={0},manager[96]={0},thing[48]={0},physics[12]={0},def[56]={0};
        struct Link {void* object; unsigned references;} link={thing,2};
        field<void*>(camera,0x40)=manager;
        field<void*>(camera,0x44)=def;
        field<void*>(manager,0x104)=&link;
        field<void*>(thing,0x60)=physics;
        C3DVector& centre=field<C3DVector>(physics,0xc);
        centre=C3DVector(n%7,-2,4);
        float x=(int(n*13%43)-21)*.5f,y=(int(n*17%47)-23)*.5f;
        if (n%5==0) { x=.5f; y=n%2 ? -1.f : 1.00005f; }
        if (n%13==0) { x=3.75f; y=x; }
        float phi=static_cast<float>((int(n%93)-46)*.1379);
        float degrees=7.25f+(n%11)*11;
        field<float>(camera,0xd0)=phi;
        field<float>(def,0xa0)=degrees;
        bool rotated=n%2!=0;
        field<C3DVector>(camera,0xa9)=rotated ? C3DVector(0,1,0) : C3DVector(1,0,0);
        field<C3DVector>(camera,0xb5)=rotated ? C3DVector(-1,0,0) : C3DVector(0,1,0);
        field<C3DVector>(camera,0xc1)=C3DVector(0,0,1);
        input=rotated ? C3DVector(centre.X-y,centre.Y+x,8) : C3DVector(centre.X+x,centre.Y+y,-8);
        unsigned before[70];memcpy(before,camera,sizeof(camera));
        const C3DVector initial=input;
        actual=(reinterpret_cast<Camera*>(camera)->*solve)(input);
        if (memcmp(before,camera,sizeof(camera)) || memcmp(&initial,&input,sizeof(input)) || link.references!=2) return 2;
        if (fabs(x)<=1.0f+DELTA_NOTIONAL_ZERO && fabs(y)<=1.0f+DELTA_NOTIONAL_ZERO) {
            if (actual!=phi) return 3;
            ++direct;
        } else {
            // Solve y*cos(t+k)+x*sin(t+k)=cos(k) on the unit circle.
            double k=.25-degrees/360.,theta=atan2(x,y)/tau;
            double span=acos(cos(k*tau)/sqrt(double(x)*x+double(y)*y))/tau;
            long base=phi>0 ? long(phi) : long(phi)-1;
            double a=base+turn(theta+span-k),b=base+turn(theta-span-k);
            double best=fabs(phi-a)<fabs(phi-b) ? a : b;
            if (fabs(actual-best)>.0011) {
                printf("case %u x=%f y=%f phi=%f k=%f actual=%f a=%f b=%f expected=%f\n",n,x,y,phi,k,actual,a,b,best);
                return 4;
            }
            if (fabs(x)>fabs(y)) ++tangent; else ++cotangent;
        }
    }
    printf("%u unchanged, %u tangent and %u cotangent solutions\n00879680_TEST PASS\n",direct,tangent,cotangent);
    return 0;
}
