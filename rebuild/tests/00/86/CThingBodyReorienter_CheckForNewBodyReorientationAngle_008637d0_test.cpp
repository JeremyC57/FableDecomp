// CThingBodyReorienter::CheckForNewBodyReorientationAngle()
// Leaf: ?CheckForNewBodyReorientationAngle@CThingBodyReorienter@@AAEXXZ
// Flags: /Gr
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CHECK_BODY_REORIENTATION_PASS30
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_GFANGLES_GET_ROUNDED_ANGLE_FORCEINLINE
#include "fable_assert.h"
#define FABLE_RETAIL_BODY_REORIENT_SLOPE_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR
#include <math.h>
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBodyReorienter.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include <math.h>
#include "engine/GFAngles.h"

extern const CCharString HEAD_POS_HELPER_NAME;
extern const CCharString EYE_LEFT_DUMMY_OBJECT_NAME;
extern const CCharString MAIN_FOCAL_POSITION_NAME;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
void check(bool condition,int line) {
    if (!condition) { fprintf(stderr,"body fixture line %d\n",line); exit(1); }
}
#define CHECK(x) check((x), __LINE__)
union ThingStorage { double alignment; unsigned char bytes[sizeof(CThing)]; };
union PhysicsStorage { double alignment; unsigned char bytes[sizeof(CTCPhysicsBase)]; };
ThingStorage bodies[3];
PhysicsStorage physics[3];
unsigned char appearance[sizeof(NGraphicAppearance::CTCGraphicAppearance)];
void* physics_slots[64];
C3DVector foot,head;
int helper, shape, requested_dir, head_y, current, calls, hit_tests, mesh_queries, facing_reads;
CThing* thing(int index) { return reinterpret_cast<CThing*>(bodies[index].bytes); }
int which_physics(const void* ptr) {
    for(int i=0;i<3;++i) if(ptr==physics[i].bytes) return i;
    CHECK(false); return 0;
}
struct PhysicsCalls {
    float facing() const { CHECK(which_physics(this)==0); ++facing_reads; return 0.375f; }
    bool impassable() const { return which_physics(this)>0 && shape==4; }
};
void bind_actors() {
    float(PhysicsCalls::*get_facing)()const=&PhysicsCalls::facing;
    bool(PhysicsCalls::*is_impassable)()const=&PhysicsCalls::impassable;
    CHECK(sizeof(get_facing)==sizeof(void*)&&sizeof(is_impassable)==sizeof(void*));
    memcpy(&physics_slots[63],&get_facing,sizeof(void*));
    memcpy(&physics_slots[62],&is_impassable,sizeof(void*));
    void* slots=physics_slots;
    for(int i=0;i<3;++i) {
        void* phys=physics[i].bytes; void* app=appearance;
        memcpy(physics[i].bytes,&slots,sizeof(void*));
        memcpy(bodies[i].bytes+0x60,&phys,sizeof(void*));
        memcpy(bodies[i].bytes+0x64,&app,sizeof(void*));
    }
}
}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CCharString::CCharString(const char*,long) : PStringData(0) {}
CCharString::~CCharString() {}
const CCharString HEAD_POS_HELPER_NAME("head",4);
const CCharString EYE_LEFT_DUMMY_OBJECT_NAME("eye",3);
const CCharString MAIN_FOCAL_POSITION_NAME("focal",5);
unsigned long GFastOneOverSqrtTable[128];
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { PData=reinterpret_cast<CBaseObjectPointer*>(p); }
const C3DVector& CThing::GetPos() const { CHECK(this==thing(0)); return foot; }
bool NGraphicAppearance::CTCGraphicAppearance::GetHelperPoint(const CCharString& name,long index,unsigned long flags,C3DVector& point,float scale) const {
    CHECK(this==(const void*)appearance && !index && !flags && scale==1.0f);
    ++calls;
    CHECK((calls==1 && &name==&HEAD_POS_HELPER_NAME)||(calls==3 && &name==&MAIN_FOCAL_POSITION_NAME));
    if (helper!=calls) return false;
    point=head; return true;
}
bool NGraphicAppearance::CTCGraphicAppearance::GetDummyObject(const CCharString& name,long index,unsigned long flags,C3DVector& point,CRightHandedSet&,float scale) const {
    CHECK(++calls==2 && this==(const void*)appearance && &name==&EYE_LEFT_DUMMY_OBJECT_NAME && !index && !flags && scale==1.0f);
    if(helper!=2) return false;
    point=head; return true;
}
CPhysicsMeshObject CTCPhysicsBase::GetPhysicsMeshObject() const {
    current=which_physics(this); CHECK(current>0); ++mesh_queries; return CPhysicsMeshObject();
}
CPhysicsMeshObject::~CPhysicsMeshObject() {}
bool CPhysicsMeshObject::GetPointIntersectionFromTo(const C3DVector& start,const C3DVector& end,CMeshIntersectionData& output) const {
    CHECK(start.X==foot.X && start.Y==foot.Y && start.Z==foot.Z && end.X==head.X && end.Y==head.Y && end.Z==head.Z);
    ++hit_tests;
    if(shape==1) return false;
    if(shape==2) output.Normal=C3DVector(-0.05f,0,0);
    else if(shape==3 || shape==4) output.Normal=C3DVector(-1,0,0.8f);
    else if(current==1) output.Normal=C3DVector(-1,0,0);
    else output.Normal=C3DVector(0,-1,0);
    return true;
}

// The public update entry grants the fixture access to the original private state and member.
void CThingBodyReorienter::UpdateBodyReorienation() {
    Body=thing(0); BodyReorientationDone=false; HaveFinalReorientationAngle=false;
    FinalReorientationAngleXY=0.875f; RotationDirection=(ERotationDirection)requested_dir;
    // A null smart pointer first exercises the skipped entry alongside every shape.
    PossibleIntersectingThings.push_back(CIntelligentPointer<CThing>((CThing*)0));
    if(shape!=0 && shape!=6) PossibleIntersectingThings.push_back(CIntelligentPointer<CThing>(thing(1)));
    if(shape==6 || shape==7) PossibleIntersectingThings.push_back(CIntelligentPointer<CThing>(thing(2)));
    CheckForNewBodyReorientationAngle();
    CHECK(calls==(helper?helper:3));
    if(!helper) {
        CHECK(BodyReorientationDone && !HaveFinalReorientationAngle && !facing_reads && !hit_tests);
        CHECK(FinalReorientationAngleXY==0.875f && RotationDirection==requested_dir); return;
    }
    CHECK(!BodyReorientationDone && facing_reads==1);
    int possible=shape==0?0:(shape==7?2:1); CHECK(mesh_queries==possible&&hit_tests==possible);
    if(shape<4) { CHECK(!HaveFinalReorientationAngle && FinalReorientationAngleXY==0.875f && RotationDirection==requested_dir); return; }
    int expected_dir=requested_dir?requested_dir:(shape==6||head_y>0?RD_ANTI_CLOCKWISE:RD_CLOCKWISE);
    float expected=shape==7?0.125f:(shape==6?(expected_dir==RD_CLOCKWISE?0.25f:0.75f):(expected_dir==RD_CLOCKWISE?0.5f:0.0f));
    CHECK(HaveFinalReorientationAngle && RotationDirection==expected_dir && fabs(FinalReorientationAngleXY-expected)<1e-5f);
}
int main() {
    bind_actors();
    for(int i=0;i<128;++i) {
        double m=((i&63)+0.5)/64.0;
        double v=(i&64)?1.0+m:2.0*(1.0+m);
        long f=(long)((2.0/sqrt(v)-1.0)*256.0);
        GFastOneOverSqrtTable[i]=(unsigned long)(f<0?0:f>255?255:f);
    }
    for(helper=0;helper<4;++helper) for(shape=0;shape<8;++shape) for(requested_dir=0;requested_dir<3;++requested_dir) for(head_y=-1;head_y<=1;head_y+=2) {
        calls=hit_tests=mesh_queries=facing_reads=0;
        foot=C3DVector(2,3,4);head=C3DVector(2,3.0f+head_y,6);
        CThingBodyReorienter actor; actor.UpdateBodyReorienation();
    }
    puts("008637d0_TEST PASS"); return 0;
}