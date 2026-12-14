#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_SETPOSITIONMATRIX
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCAMERACOLLISIONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKPHYSICSMESHINFO
#define FABLE_RETAIL_CTCCAMERACOLLISION_ONCREATE
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_MESH_OBJECT_POSITION_CTOR_PASS31
#define FABLE_RETAIL_PHYSICS_INFO_CAMERA_MESH_PASS33
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CTCCameraCollision.h"
#include "engine/CCameraCollisionDef.h"
#include "engine/CWorld.h"
#include "engine/CMeshDataBank.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#include "engine/CPhysicsMeshInfo.h"
#include "engine/CThingPhysicsMeshInfo.h"


#include "engine/CRightHandedSet.h"
static unsigned long thing[512], physics[512], camera[4], def[11], world[4096], bank[512], entry[4], mesh[128], axes[6];
static CThingPhysicsMeshInfo info;
static void* slots[94];
static void* meshSlots[2];
static unsigned step, destroyed;
static bool present;
static float scale;
static int index;
static void __fastcall cameraUnexpected() { assert(false); }
static const CThingPhysicsMeshInfo* __fastcall meshInfo(void* p) {
    assert(p==physics && step++==0);
    return &info;
}
static const CRightHandedSet& __fastcall rotation(void* p) {
    assert(p==physics && step++==3);
    return *reinterpret_cast<const CRightHandedSet*>(axes);
}
static void __fastcall drop(void* p) {
    assert(p==mesh && mesh[1]==0 && !destroyed);
    ++destroyed;
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline const CWorld& CTCBase::PeekWorld() const
{
    assert(static_cast<const void*>(this)==camera && step++==1);
    return *reinterpret_cast<const CWorld*>(world);
}
inline const CPhysicsMeshInfo* CMeshDataBank::PeekPhysicsMeshInfo(unsigned long i) const
{
    assert(static_cast<const void*>(this)==bank && i==static_cast<unsigned long>(index) && step++==2);
    return reinterpret_cast<const CPhysicsMeshInfo*>(entry);
}
inline CIVCountedPointer<const CPhysicsMesh> CPhysicsMeshInfo::GetMesh() const
{
    assert(static_cast<const void*>(this)==entry && step++==4);
    if (present) ++mesh[1];
    CIVCountedPointer<const CPhysicsMesh> result;
    CPhysicsMesh* ptr = present ? reinterpret_cast<CPhysicsMesh*>(mesh) : 0;
    memcpy(&result,&ptr,sizeof(ptr));
    return result;
}
#ifndef FABLE_TEST_CAMERA_OWNERS
inline void CPhysicsMeshObject::SetPositionMatrix(const C3DVector& pos,const CRightHandedSet& rotation,float value)
{
    assert(static_cast<const void*>(&pos)==physics+3);
    assert(static_cast<const void*>(&rotation)==axes && value==scale && step++==5);
    Scale=value;
    OO_Scale=0;
    memset(&PositionMatrix,0,sizeof(PositionMatrix));
}
inline CPhysicsMeshObject::CPhysicsMeshObject(const CIVCountedPointer<const CPhysicsMesh>& meshValue,
    const C3DVector& position,const CRightHandedSet& orientation,float value) : Mesh(meshValue)
{
    SetPositionMatrix(position,orientation,value);
}
inline CPhysicsMeshObject::~CPhysicsMeshObject() {}
#endif
struct CameraFixture : CTCCameraCollision {
    static const CWorld& (CTCBase::*peek())() const { return &CameraFixture::PeekWorld; }
};
const CWorld& (CTCBase::*worldFixture)() const=CameraFixture::peek();
const CPhysicsMeshInfo* (CMeshDataBank::*infoFixture)(unsigned long) const=&CMeshDataBank::PeekPhysicsMeshInfo;
CIVCountedPointer<const CPhysicsMesh> (CPhysicsMeshInfo::*meshFixture)() const=&CPhysicsMeshInfo::GetMesh;
#ifdef FABLE_TEST_CAMERA_OWNERS
static const unsigned expected=5;
#else
static const unsigned expected=6;
#endif
int main()
{
    {
        CBaseClass root;
        step=5;
        CIVCountedPointer<const CPhysicsMesh> empty;
        CPhysicsMeshObject check(empty,*reinterpret_cast<C3DVector*>(physics+3),*reinterpret_cast<CRightHandedSet*>(axes),0);
        assert(step==expected);
    }
    for(int k=0;k<94;++k) slots[k]=reinterpret_cast<void*>(&cameraUnexpected);
    slots[93]=reinterpret_cast<void*>(&meshInfo);
    slots[72]=reinterpret_cast<void*>(&rotation);
    meshSlots[1]=reinterpret_cast<void*>(&drop);
    physics[0]=reinterpret_cast<unsigned long>(slots);
    mesh[0]=reinterpret_cast<unsigned long>(meshSlots);
    camera[1]=reinterpret_cast<unsigned long>(thing);
    camera[3]=reinterpret_cast<unsigned long>(def);
    thing[24]=reinterpret_cast<unsigned long>(physics);
    world[15]=reinterpret_cast<unsigned long>(bank);
    CTCCameraCollision& subject=*reinterpret_cast<CTCCameraCollision*>(camera);
    for(unsigned i=0;i<4096;++i) {
        index=int(i)-13;
        def[10]=index;
        info.RenderSizeX=float(i%137)*100.0f;
        scale=info.RenderSizeX*0.01f;
        const unsigned previous=(i>>1)%7;
        mesh[1]=previous;
        present=(i&1)!=0;
        step=destroyed=0;
        {
            CPhysicsMeshObject result=subject.GetCameraPhysicsMeshObject();
            unsigned long* storage=reinterpret_cast<unsigned long*>(&result);
            assert(storage[1]==(present?reinterpret_cast<unsigned long>(mesh):0));
            assert(reinterpret_cast<float*>(storage)[14]==scale);
            assert(step==expected && mesh[1]==previous+unsigned(present) && !destroyed);
        }
        assert(mesh[1]==previous && destroyed==unsigned(!previous && present));
    }
    puts("007e30a0_TEST PASS 4096 camera mesh, scale and lifetime cases");
    return 0;
}
