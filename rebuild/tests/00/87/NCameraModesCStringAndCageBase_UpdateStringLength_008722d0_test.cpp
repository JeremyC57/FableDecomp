// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT), so the test links the row object instead of including
// the row text by Codex's file name "008722d0.cpp". The repo test links only the row object: the two slot-31 procedures are test
// functions (Codex aliased the linked CSACCombat / CStringAndCageBase IsDriftToMaxStringLength bodies, which return true / false),
// and the three landed callees are test models over the fixture layout: NCameraModes::CBase::GetObservedThing 0x0084F1B0 (camera
// manager +0x40, its observed-thing link +0x104), GetCamTools 0x0084D080 (manager +0x78) and CThing::GetPos 0x004C73D0 (physics
// component +0x60, position +0x0C). Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGE_CONSTRUCT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_UPDATESTRINGLENGTH_PASS32
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE2
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_OUTOFLINE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE_PAREN
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CStringAndCageBase.h"
#else
#include "008722d0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>

// Slot 31 (IsDriftToMaxStringLength, thiscall, no arguments): ecx is the camera, as in a __fastcall first parameter.
static bool __fastcall DriftEnabledModel(const void*) { return true; }
static bool __fastcall DriftDisabledModel(const void*) { return false; }
#define DriftEnabled ((void (*)())&DriftEnabledModel)
#define DriftDisabled ((void (*)())&DriftDisabledModel)
const CThingGameObject* NCameraModes::CBase::GetObservedThing() const
{
    const char* manager = *reinterpret_cast<char* const*>(reinterpret_cast<const char*>(this) + 0x40);
    void* const* link = *reinterpret_cast<void* const* const*>(manager + 0x104);
    return reinterpret_cast<const CThingGameObject*>(link[0]);
}
const NCameraModes::CTools& NCameraModes::CBase::GetCamTools() const
{
    const char* manager = *reinterpret_cast<char* const*>(reinterpret_cast<const char*>(this) + 0x40);
    return *reinterpret_cast<const NCameraModes::CTools*>(manager + 0x78);
}
const C3DVector& CThing::GetPos() const
{
    const char* physics = *reinterpret_cast<char* const*>(reinterpret_cast<const char*>(this) + 0x60);
    return *reinterpret_cast<const C3DVector*>(physics + 0x0c);
}
static C3DVector input;
static bool result;
void NCameraModes::CStringAndCageBase::Update() { result=UpdateStringLength(input); }
template<class T> static T& at(void* image,unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(image)+offset);
}
static void require(bool ok) { if(!ok) abort(); }
static bool near(float a,double b) { return fabs(a-b)<0.00002*(1+fabs(b)); }
int main() {
    unsigned clipped=0,drifted=0,untouched=0,zeroDrift=0;
    for (unsigned seed=0;seed<16384;++seed) {
        unsigned camera[64]={0},manager[96]={0},thing[48]={0},physics[12]={0};
        struct Link { void* object; unsigned refs; } link={thing,2};
        void (*slots[32])()={0};
        bool enabled=(seed&1)!=0;
        slots[31]=enabled?DriftEnabled:DriftDisabled;
        at<void*>(camera,0)=slots;
        at<void*>(camera,0x40)=manager;
        at<void*>(manager,0x104)=&link;
        at<void*>(thing,0x60)=physics;
        C3DVector& centre=at<C3DVector>(physics,0x0c);
        centre=C3DVector(int(seed%23)-11,(int(seed%39)-19)*.25f,int(seed%33)-16);
        float dx=(int((seed*13)%27)-13)*.5f,dy=(int((seed*17)%31)-15)*.5f;
        float radius=(seed%25)*.5f;
        if (seed%23==0) dx=dy=0;
        if (seed%29==0) {dx=3;dy=4;radius=5;}
        if (seed%47==0) radius=-1;
        at<float>(camera,0xb4)=radius;
        input=C3DVector(centre.X+dx,centre.Y+dy,centre.Z+9);
        C3DVector before(input);
        reinterpret_cast<NCameraModes::CStringAndCageBase*>(camera)->NCameraModes::CStringAndCageBase::Update();
        double distance=sqrt(double(dx)*dx+double(dy)*dy);
        bool outside=distance>radius;
        require(result==(outside || enabled) && link.refs==2);
        if (!result) { require(!memcmp(&input,&before,sizeof(input))); ++untouched; }
        else if (distance==0) {require(_isnan(input.X) && _isnan(input.Y) && _isnan(input.Z));++zeroDrift;}
        else {
            double target=outside?radius:(10*distance+radius)/11;
            require(near(input.X,centre.X+dx*target/distance) && near(input.Y,centre.Y+dy*target/distance) && near(input.Z,centre.Z));
            if (outside) ++clipped; else ++drifted;
        }
    }
    printf("%u clamped, %u drifted, %u unchanged, %u zero-distance IEEE cases\n",clipped,drifted,untouched,zeroDrift);
    puts("008722d0_TEST PASS");return 0;
}