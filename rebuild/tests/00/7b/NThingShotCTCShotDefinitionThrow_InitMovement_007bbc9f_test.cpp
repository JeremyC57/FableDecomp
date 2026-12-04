#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stddef.h>

struct Vec3 { float x, y, z; };
struct Physics { void** table; };
struct Thing { unsigned char before_physics[0x60]; Physics* physics; Vec3 position; };
struct Shot { void** table; Thing* parent; Vec3 target; };
typedef char check_physics_offset[offsetof(Thing,physics)==0x60 ? 1 : -1];
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
static Shot* expected_shot;
static int sequence;
static bool failed;
static Vec3 stored;

#ifdef _MSC_VER
extern "C" void __fastcall production_init(Shot*,void*);
#pragma comment(linker, "/alternatename:@production_init@8=?InitMovement@CTCShotDefinitionThrow@NThingShot@@MAEXXZ")
#pragma comment(linker, "/alternatename:?GetShootAtPos@CTCShotDefinitionBase@NThingShot@@IBE?AVC3DVector@@XZ=@fixture_target@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@fixture_position@8")
#pragma comment(linker, "/alternatename:?SetVelocity@CTCPhysicsBase@@QAEXABVC3DVector@@@Z=@fixture_velocity@12")
extern "C" Vec3* __fastcall fixture_target(Shot* shot,void*,Vec3* out) {
    if (shot!=expected_shot || sequence++!=0) failed=true;
    *out=shot->target; return out;
}
extern "C" const Vec3* __fastcall fixture_position(Thing* thing,void*) {
    if (thing!=expected_shot->parent || sequence++!=1) failed=true;
    return &thing->position;
}
extern "C" void __fastcall fixture_gravity(Physics* physics,void*,int enabled) {
    if (physics!=expected_shot->parent->physics || sequence++!=2 || !enabled) failed=true;
}
extern "C" void __fastcall fixture_velocity(Physics* physics,void*,const Vec3* velocity) {
    if (physics!=expected_shot->parent->physics || sequence++!=3) failed=true;
    stored=*velocity;
}
#else
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ONE_EXPRESSION
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_LOCALS
#define FABLE_RETAIL_C3DVECTOR_SCALE_X_PAREN
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_APPLYACCELERATION
#define FABLE_RETAIL_CTCPHYSICSBASE_SETVELOCITY_OUTOFLINE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#include "rebuild_abi.h"
#include "engine/GFSqr.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"

namespace NThingShot {
C3DVector CTCShotDefinitionBase::GetShootAtPos() const {
    const Shot* shot=reinterpret_cast<const Shot*>(this);
    if (shot!=expected_shot || sequence++!=0) failed=true;
    return C3DVector(shot->target.x,shot->target.y,shot->target.z);
}
}
const C3DVector& CThing::GetPos() const {
    const Thing* thing=reinterpret_cast<const Thing*>(this);
    if (thing!=expected_shot->parent || sequence++!=1) failed=true;
    static C3DVector result;
    result=C3DVector(thing->position.x,thing->position.y,thing->position.z);
    return result;
}
void CTCPhysicsBase::SetVelocity(const C3DVector& velocity) {
    if (reinterpret_cast<Physics*>(this)!=expected_shot->parent->physics || sequence++!=3) failed=true;
    stored.x=velocity.X;stored.y=velocity.Y;stored.z=velocity.Z;
}
class FixtureThrow : public NThingShot::CTCShotDefinitionThrow { public: void RunFixture() { NThingShot::CTCShotDefinitionThrow::InitMovement(); } };
static void production_init(Shot* shot) {
    reinterpret_cast<FixtureThrow*>(shot)->RunFixture();
}
static void fixture_gravity(Physics* physics, bool enabled) {
    if (physics!=expected_shot->parent->physics || sequence++!=2 || !enabled) failed=true;
}
#endif

static bool close_value(float got,double want) { return fabs(got-want)<0.00006*(1+fabs(want)); }
int main() {
    void* shot_vtable[35] = {};
    void* physics_vtable[40] = {};
    Physics physics = { physics_vtable };
    Thing thing;
    Shot shot;
    memset(&thing,0,sizeof thing);
    thing.physics=&physics;shot.parent=&thing;shot.table=shot_vtable;expected_shot=&shot;
#ifdef _MSC_VER
    shot_vtable[33]=(void*)&production_init;physics_vtable[38]=(void*)&fixture_gravity;
    typedef void (__fastcall *Run)(Shot*,void*);
#else
    // The Itanium ABI has two destructor entries in these virtual tables.
    shot_vtable[34]=(void*)&production_init;physics_vtable[39]=(void*)&fixture_gravity;
    typedef void (*Run)(Shot*);
#endif
    for (int i=0;i!=48;++i) {
        double x=(i%4)*4.0-5.0, y=(i%5)*3.0-6.0, z=(i%6)*4.0-9.0;
        if (i==0) x=y=z=0.0;
        if (i==1) { x=3.0;y=4.0;z=5.0; }
        thing.position.x=(float)(i%3);thing.position.y=(float)(i%7);thing.position.z=(float)-(i%5);
        shot.target.x=thing.position.x+(float)x;shot.target.y=thing.position.y+(float)y;shot.target.z=thing.position.z+(float)z;
        sequence=0;failed=false;stored.x=stored.y=stored.z=-777.0f;
#ifdef _MSC_VER
        ((Run)shot.table[33])(&shot,0);
#else
        ((Run)shot.table[34])(&shot);
#endif
        double dist=sqrt(x*x+y*y);
        double inverse_squared=dist ? (dist-z)/(dist*dist*0.12) : 0.0;
        bool sets=inverse_squared>DELTA_NOTIONAL_ZERO;
        if (failed || sequence!=(sets?4:3)) return 1;
        if (sets) {
            double component=sqrt(0.5/inverse_squared);
            if(!close_value(stored.x,component*x/dist) || !close_value(stored.y,component*y/dist) ||
               !close_value(stored.z,component)) return 2;
        } else if(stored.x!=-777.f || stored.y!=-777.f || stored.z!=-777.f) return 3;
    }
    puts("007bbc9f_TEST PASS (48 virtual launch/gravity/velocity cases)");
    return 0;
}