// Leaf: ?UpdateMovement@CTCCoopSpirit@@AAEXXZ
#define FABLE_RETAIL_CTCCOOPSPIRIT_MOVEMENT
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_ACCUMULATE_XYZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_MOVE_ACCESSORS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTCPHYSICSBASE_SETASMOVING
#include "rebuild_abi.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCoopSpirit.h"
#include "engine/GFAngles.h"


#include <math.h>
#include <stdio.h>
#include <string.h>
#include <float.h>

typedef void (CTCCoopSpirit::*MovementMethod)();
struct MovementTag { typedef MovementMethod type; friend MovementMethod lookupMovement(MovementTag); };
template<class Tag, typename Tag::type method> struct BindMovement {
    friend typename Tag::type lookupMovement(Tag) { return method; }
};
template struct BindMovement<MovementTag,&CTCCoopSpirit::UpdateMovement>;

extern const float DELTA_NOTIONAL_ZERO=0.0001f;
unsigned long GFastOneOverSqrtTable[128];
union ImageBlock { long words[512]; double alignment; };
static ImageBlock spirit, creature, physics;
template<class T> static T& field(ImageBlock& image,unsigned offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&image)+offset);
}
static int failures,cases,events;
static bool busy;
static float facing;
static void check(bool condition,int line) {
    if (!condition && failures++<8) printf("case %d failed at %d\n",cases,line);
}
#define VERIFY(c) check((c),__LINE__)
static void record(int n){events=events*10+n;}
void CTCCoopSpirit::UpdateAppliedMovement(){VERIFY(this==reinterpret_cast<CTCCoopSpirit*>(&spirit));record(3);}
void CTCCoopSpirit::UpdateAttractionToMaster(){VERIFY(this==reinterpret_cast<CTCCoopSpirit*>(&spirit));record(4);}
void CTCCoopSpirit::UpdateScreenRestrictingForces(){VERIFY(this==reinterpret_cast<CTCCoopSpirit*>(&spirit));record(5);}
void CTCPhysicsBase::SetAsMoving(bool value){VERIFY(value && this==reinterpret_cast<CTCPhysicsBase*>(&physics));record(1);}
bool CThingCreatureBase::IsPerformingAnyAction() const{VERIFY(this==reinterpret_cast<const CThingCreatureBase*>(&creature));record(6);return busy;}
struct FacingReceiver {
    void accept(float angle){VERIFY(this==reinterpret_cast<FacingReceiver*>(&physics));record(2);facing=angle;}
};
static void init() {
    static void* slots[100];
    void (FacingReceiver::*fn)(float)=&FacingReceiver::accept;
    for(int j=0;j<100;++j) memcpy(slots+j,&fn,sizeof(void*));
    field<void**>(physics,0)=slots;
    field<CTCPhysicsBase*>(creature,0x60)=reinterpret_cast<CTCPhysicsBase*>(&physics);
    field<CThing*>(spirit,4)=reinterpret_cast<CThingCreatureBase*>(&creature);
    for(unsigned i=0;i<128;++i) {
        unsigned e=i<64?126:127;
        unsigned bits=(e<<23)|((i&63)<<17);
        float sample;memcpy(&sample,&bits,4);
        int exp=(0x17c-e)/2;
        double mant=1.0/(sqrt((double)sample)*ldexp(1.0,exp-127));
        unsigned m=(unsigned)((mant-1.0)*256.0+0.5);
        GFastOneOverSqrtTable[i]=m>255?255:m;
    }
}
int main() {
    MovementMethod movement=lookupMovement(MovementTag());init();VERIFY(movement!=0);if(!movement){puts("00670820_TEST FAIL binding");return 1;}
    const float vectors[][3]={{0,0,0},{0.00009f,0,0},{0.0001f,0,0},{0.00011f,0,0},{0,1,0},{0,-1,0},{1,0,0},{-1,0,0},{0,0,2},{0,0,-2},{0.8f,0.6f,0},{-0.8f,0.6f,0.2f},{-0.8f,-0.6f,0.2f},{0.8f,-0.6f,-0.3f},{100,-80,42},{1.027f,0,0},{1.028f,0,0}};
    for(unsigned v=0;v<sizeof(vectors)/sizeof(vectors[0]);++v) for(int active=0;active<2;++active) for(int t=0;t<5;++t){
        ++cases;events=0;facing=-7;busy=active!=0;
        long start=t==0?-13:t*17;field<long>(spirit,12)=start;
        C3DVector& vel=field<C3DVector>(physics,0x28);
        vel.X=vectors[v][0];vel.Y=vectors[v][1];vel.Z=vectors[v][2];
        float len=(float)sqrt((double)vel.X*vel.X+(double)vel.Y*vel.Y+(double)vel.Z*vel.Z);
        CTCCoopSpirit& component=*reinterpret_cast<CTCCoopSpirit*>(&spirit);(component.*movement)();
        VERIFY(field<long>(spirit,12)==(busy?0:start+1));
        bool moves=len>DELTA_NOTIONAL_ZERO;VERIFY(events==(moves?123456:3456));
        if(moves){
            double expected=atan2((double)vectors[v][0],(double)vectors[v][1])/(2.0*3.141592653589793);
            if(expected<0)expected+=1.0;
            VERIFY(fabs(facing-expected)<0.00001);
        }else VERIFY(facing==-7);
        float scale=len>1.027f?1.027f/len:1.0f;
        VERIFY(fabs(vel.X-scale*vectors[v][0])<0.0003);VERIFY(fabs(vel.Y-scale*vectors[v][1])<0.0003);VERIFY(fabs(vel.Z-scale*vectors[v][2])<0.0003);
    }
    if(failures){printf("00670820_TEST FAIL %d of %d\n",failures,cases);return 1;}
    printf("00670820_TEST PASS %d\n",cases);return 0;
}