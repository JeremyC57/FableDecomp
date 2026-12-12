// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT), so the test links the row object instead of including
// the row text by Codex's file name "00971b60.cpp". The repo test links only the row object, so the test defines test models of the
// four landed callees over the fixture layout: CBaseIntelligentPointer::GetPItem 0x00A01B50 (link record +4: the object, or
// the inlined ClearData's release of a dead record),
// C3DVector::RotateXY 0x00A14040 (heading atan2(X, Y) and elevation in turns, the sum re-expanded at the same length),
// CThing::GetPos 0x004C73D0 (PhysicsTC +0x60, Position +0x0C) and GFInitMaths 0x00A0DB60 (the b1n model). Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_DISTANT_POS_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_HOST_BITS_PASS23
#define FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_GROUPED
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_JackOfBladesBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"

#else
#include "00971b60.cpp"
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
unsigned long GFastOneOverSqrtTable[128];
float GFastCosTable[1026],GFastArcCosTable[1028],g_ASinTable[1028];
void FABLE_FASTCALL GFInitMaths();
class JackProbe : public CAIStateGroup_JackOfBladesBase {
public: void run(C3DVector& position) { GetDistantPos(position); }
};
template<class T> struct Image {
    unsigned word[(sizeof(T)+3)/4];
    T* ptr() { return reinterpret_cast<T*>(word); }
};
struct LinkRecord { void* object; unsigned refs; };
template<class T> static T& field(void* image,unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(image)+offset);
}
// Test models of the landed callees (see the header comment).
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    LinkRecord*& data=field<LinkRecord*>(const_cast<CBaseIntelligentPointer*>(this),4);
    if (data) {
        if (data->object) return static_cast<CBaseObject*>(data->object);
        --data->refs; data=0;   // the inlined ClearData 0x00A01B20 (the fixture record is on the stack, so no delete)
    }
    return 0;
}
const C3DVector& CThing::GetPos() const {
    return field<C3DVector>(field<void*>(const_cast<CThing*>(this),0x60),12);
}
void C3DVector::RotateXY(float angle) {
    const double turn=6.283185307179586;
    double flat=sqrt((double)X*X+(double)Y*Y),length=sqrt(flat*flat+(double)Z*Z);
    double heading=atan2((double)X,(double)Y)/turn+angle,elevation=atan2((double)Z,flat)/turn;
    X=(float)(length*cos(elevation*turn)*sin(heading*turn));
    Y=(float)(length*cos(elevation*turn)*cos(heading*turn));
    Z=(float)(length*sin(elevation*turn));
}
void FABLE_FASTCALL GFInitMaths() {
    union { unsigned long I; float F; } in, out;
    for (unsigned long i=0;i<128;++i) {
        in.I=(i|0x1F80)<<17;
        out.F=(float)(1.0/sqrt(in.F));
        GFastOneOverSqrtTable[i]=((out.I+0x2000)>>15)&0xFF;
    }
    GFastOneOverSqrtTable[64]=0xFF;
    for (unsigned long i=0;i<1024;++i) GFastCosTable[i]=(float)cos((float)(i*2)*0.0030679617f);
    GFastCosTable[1024]=GFastCosTable[0];
    for (unsigned long i=0;i<1025;++i) GFastArcCosTable[i]=(float)acos((float)i*0.0019512195f-1.0f);
    GFastArcCosTable[1025]=0.0f;
    for (unsigned long i=0;i<1025;++i) g_ASinTable[i]=(float)asin((float)i*0.0019512195f-1.0f);
    g_ASinTable[1025]=0.0f;
}
struct PhysicsImage { unsigned prefix[3]; C3DVector position; };
static unsigned alive,stale,dead,absent,coincident;
static void require(bool value) { if (!value) abort(); }
static void exercise(unsigned seed) {
    Image<JackProbe> state;
    Image<CAIBrain> brain;
    Image<CThingAICreature> creature;
    Image<CThing> arena;
    memset(&state,0,sizeof(state)); memset(&arena,0,sizeof(arena));
    PhysicsImage centre,actor;
    centre.position=C3DVector((int(seed%29)-14)*.75f,(int(seed%43)-21)*1.25f,(int(seed%59)-29)*.0625f);
    actor.position=C3DVector((int(seed%13)-6)*2.5f,(int(seed%37)-18)*.125f,(int(seed%7)-3)*5.0f);
    if (seed%31==0) actor.position=centre.position;
    field<void*>(state.ptr(),4)=brain.ptr();
    field<void*>(brain.ptr(),0x18)=creature.ptr();
    field<void*>(creature.ptr(),0x60)=&actor;
    field<void*>(arena.ptr(),0x60)=&centre;
    unsigned mode=seed%5;
    LinkRecord link={mode==1 ? 0 : arena.ptr(),2};
    field<LinkRecord*>(state.ptr(),0x20)=mode==0 ? 0 : &link;
    field<unsigned char>(arena.ptr(),0x91)=mode==2 ? 1 : 0;
    C3DVector result(123,234,345),saved(result);
    state.ptr()->run(result);
    if (mode<3) {
        require(!memcmp(&result,&saved,sizeof(result)));
        if (mode==0) ++absent;
        if (mode==1) { require(link.refs==1 && !field<LinkRecord*>(state.ptr(),0x20)); ++stale; }
        if (mode==2) { require(link.refs==2 && field<LinkRecord*>(state.ptr(),0x20)==&link); ++dead; }
    } else {
        // Positive heading is measured clockwise from +Y, in turns.
        double x=centre.position.X-actor.position.X,y=centre.position.Y-actor.position.Y,z=centre.position.Z-actor.position.Z;
        double length=sqrt(x*x+y*y+z*z);
        double scale=length ? 20.0/length : 0;
        const double c=0.7071067811865475244;
        double expected[]={centre.position.X+scale*c*(x+y),centre.position.Y+scale*c*(y-x),centre.position.Z+scale*z};
        require(fabs(result.X-expected[0])<0.002 && fabs(result.Y-expected[1])<0.002 && fabs(result.Z-expected[2])<0.002);
        require(link.refs==2 && field<LinkRecord*>(state.ptr(),0x20)==&link);
        if (!length) ++coincident;
        ++alive;
    }
}
int main() {
    GFInitMaths();
    for (unsigned i=0;i<8192;++i) exercise(i);
    require(alive && stale && dead && absent && coincident);
    printf("%u live (%u coincident), %u stale, %u dead, %u absent arena positions\n",alive,coincident,stale,dead,absent);
    puts("00971b60_TEST PASS"); return 0;
}