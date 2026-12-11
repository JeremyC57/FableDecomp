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
