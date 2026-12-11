#include <math.h>
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "004a1cb0.cpp"
#else
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY_CASTARG
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLD_TYPED_MEMBERS
#define FABLE_RETAIL_CWORLD_DEFINITION_REFERENCE_PASS23
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMATRIX3X4_ENUM_CTOR
#define FABLE_RETAIL_CMATRIX3X4_INVERSE_NO_TRANSLATE_PASS23
#define FABLE_RETAIL_CMATRIX3X4_SETINVERSE_DONOR_PASS26
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBUILDINGDEF
#define FABLE_RETAIL_CPHYSICSMESH_BOUNDS
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_PREPAREPRIMITIVES_PASS24
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#include "engine/EEngineInterpolationSet.h"
#include "engine/CWorld.h"
#include "engine/CThingManager.h"
#include "engine/CEnvironment.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingBuilding.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefPointer.h"
#include "engine/CMatrix3x4.h"
#include "engine/CRightHandedSet.h"
#include "engine/C3DBoundingBox.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/CEnginePrimitive.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CEnginePrimitiveWeatherMask.h"
#include "engine/CThingPhysicsMeshInfo.h"
#include "engine/CThingBuildingDef.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CParticleEmitterManager.h"
#endif

static unsigned char world[sizeof(CWorld)], prep[sizeof(CEnginePrimitivePrepareInfo)];
static unsigned char buildings[4][sizeof(CThingBuilding)], physics[4][sizeof(CTCPhysicsBase)];
static unsigned char defs[4][sizeof(CThingBuildingDef)], meshes[4][sizeof(CPhysicsMesh)];
static unsigned char mesh_info[4][sizeof(CThingPhysicsMeshInfo)], rotations[4][sizeof(CRightHandedSet)];
static unsigned char search[sizeof(CThingSearchTools)], manager[sizeof(CThingManager)];
static unsigned char type_info[256][20], env_storage[sizeof(CEnvironment)];
static unsigned char def_manager[sizeof(CGameDefinitionManager)];
static unsigned char particle_storage[sizeof(NParticleEngine::CParticleEmitterManager)];
static void* engine_storage[1], *camera_storage[1], *engine_table[24], *camera_table[3], *physics_table[94];
static unsigned char handles[4][8];
struct Node { Node* next; Node* prev; CClass* value; };
static Node head, nodes[4];
static int step, count, render, weather, manager_calls, particle_calls, camera_calls, masks, resized, env_calls;
static int checks, errors, active, mesh_reads[4]; static bool has[4], available[4], scales[4], scan[4];
static float factor[4];
static void check(bool x) { ++checks; if (!x) ++errors; }
static void put(void* p, unsigned offset, const void* value) { memcpy((char*)p+offset,&value,4); }
static void putfloat(void* p, unsigned offset, float value) { memcpy((char*)p+offset,&value,4); }
static float number(const void* p,unsigned i) { float f; memcpy(&f,(const char*)p+i,4); return f; }
static int index_for(const void* p) {
    for (int i=0;i<4;++i) if (physics[i]==p) return i;
    check(false); return 0;
}
static bool near(float a,float b) { return fabs(double(a)-b)<0.001*(1.0+fabs(b)); }

bool CEnvironment::IsEnvironmentRequiringWeatherMasks() const
{
    check(this==reinterpret_cast<CEnvironment*>(env_storage)); ++env_calls; return weather!=0;
}
extern "C" void* __fastcall get_definition(void* self,void*,void* out,long idx)
{
    check(self==def_manager && idx>=1 && idx<=4);
    CDefClassBase* def=reinterpret_cast<CDefClassBase*>(defs[idx-1]);
    ++*reinterpret_cast<int*>(defs[idx-1]+4);
    put(out,0,def); return out;
}
#pragma comment(linker,"/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@get_definition@16")
void CTCPhysicsBase::GetBoundingInfo(C3DVector& center, float& radius) const
{
    int i=index_for(this);
    center=C3DVector(i+1.0f,i-2.5f,4.25f-i); radius=i+5.0f;
}
void CThingManager::PreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info)
{
    check(this==reinterpret_cast<CThingManager*>(manager) && &info==reinterpret_cast<const CEnginePrimitivePrepareInfo*>(prep));
    ++manager_calls;
}
namespace NGlobalConsole { bool PrepareParticlePrimitives; }
namespace NParticleEngine {
CParticleEmitterManager& FABLE_FASTCALL GetParticleEmitterManager()
{
    check(NGlobalConsole::PrepareParticlePrimitives && manager_calls==1);
    return *reinterpret_cast<CParticleEmitterManager*>(particle_storage);
}
void CParticleEmitterManager::PreparePrimitives(const ::CEnginePrimitivePrepareInfo& info)
{
    check(this==reinterpret_cast<CParticleEmitterManager*>(particle_storage) && &info==reinterpret_cast<const CEnginePrimitivePrepareInfo*>(prep));
    ++particle_calls;
}
}
extern "C" void __fastcall resize_handles(void* array,void*,unsigned n)
{
    check(array==world+0x168 && n<=4);
    put(array,0,handles); put(array,4,handles+n); put(array,8,handles+4);
    ++resized;
}
#pragma comment(linker,"/alternatename:?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z=@resize_handles@12")
extern "C" void* __fastcall get_mesh_object(void* self,void*,void* out)
{
    int i=index_for(self); active=i; memset(out,0,sizeof(CPhysicsMeshObject)); put(out,4,meshes[i]); return out;
}
#pragma comment(linker,"/alternatename:?GetPhysicsMeshObject@CTCPhysicsBase@@QBE?AVCPhysicsMeshObject@@XZ=@get_mesh_object@12")
extern "C" void __fastcall destroy_mesh_object(void* object,void*)
{
    check(*reinterpret_cast<void**>((char*)object+4)==meshes[active]);
}
#pragma comment(linker,"/alternatename:??1CPhysicsMeshObject@@UAE@XZ=@destroy_mesh_object@8")
static void* __fastcall get_mesh_info(void* p,void*)
{
    int i=index_for(p); ++mesh_reads[i];
    return (mesh_reads[i]==1 ? available[i] : scales[i]) ? mesh_info[i] : 0;
}
static void* __fastcall get_orientation(void* p,void*) { return rotations[index_for(p)]; }
static void __fastcall camera_prepare(void* self,void*,const void* info)
{
    check(self==camera_storage && info==prep && manager_calls==1 && particle_calls==render);
    ++camera_calls;
}
static void __fastcall set_mask(void* self,void*,unsigned char* handle,const unsigned char* mask,unsigned flags)
{
    int i=active;
    int slot=0; for (int j=0;j<i;++j) if (scan[j]) ++slot;
    check(self==engine_storage && flags==0 && handle==handles[slot]);
    check(*reinterpret_cast<const unsigned*>(mask)==31 && *reinterpret_cast<const unsigned*>(mask+4)==0);
    float scale=scales[i] ? factor[i] : 1.0f;
    check(number(mask,0xc)==i+1.0f && number(mask,0x10)==i-2.5f && number(mask,0x14)==4.25f-i);
    check(number(mask,0x18)==i+5.0f && memcmp(mask+0x1c,meshes[i]+0x84,24)==0);
    check(number(mask,0x64)==scale && *reinterpret_cast<const unsigned*>(mask+0x68)==0);
    float inverse=100.0f/scale;
    for (int j=0;j<9;++j) {
        float wanted=(j==0||j==4) ? -inverse : (j==8 ? inverse : 0.0f);
        check(near(number(mask,0x34+4*j),wanted));
    }
    check(near(number(mask,0x34+36),(i+4.0f)*inverse));
    check(near(number(mask,0x34+40),(i-7.0f)*inverse));
    check(near(number(mask,0x34+44),-(i+0.25f)*inverse));
    ++masks;
}
int main()
{
    put(world,0x10,def_manager); put(world,0x18,env_storage); put(world,0x20,search);
    put(world,0x34,camera_storage); put(world,0x50,manager); put(prep,0x34,engine_storage);
    put(search,8,manager); put(manager,4,type_info); put(type_info[3],0,&head);
    engine_storage[0]=engine_table; camera_storage[0]=camera_table;
    physics_table[72]=reinterpret_cast<void*>(&get_orientation);
    physics_table[93]=reinterpret_cast<void*>(&get_mesh_info);
    engine_table[23]=reinterpret_cast<void*>(&set_mask); camera_table[2]=reinterpret_cast<void*>(&camera_prepare);
    for (step=0;step<512;++step) {
        count=step%5; render=(step/5)%2; weather=(step/10)%2;
        bool sent=(step%7)==0; world[0x164]=static_cast<unsigned char>(sent);
        NGlobalConsole::PrepareParticlePrimitives=render!=0;
        head.next=count ? nodes : &head; head.prev=count ? nodes+count-1 : &head;
        int want=0;
        for (int i=0;i<count;++i) {
            scan[i]=(step+i)%4!=0; has[i]=(step+3*i)%5!=0; available[i]=(step+5*i)%6!=0; scales[i]=(step+i*2)%3!=0;
            factor[i]=(step%3 ? 12.5f : -25.0f)*(i+1);
            nodes[i].next=i+1<count ? nodes+i+1 : &head; nodes[i].prev=i ? nodes+i-1 : &head;
            nodes[i].value=static_cast<CClass*>(reinterpret_cast<CThingBuilding*>(buildings[i]));
            buildings[i][0x91]=scan[i] ? 12 : 13;
            *reinterpret_cast<unsigned short*>(buildings[i]+0x8c)=static_cast<unsigned short>(i+1);
            put(buildings[i],0x60,physics[i]); put(physics[i],0,physics_table);
            putfloat(physics[i],0xc,i+4.0f); putfloat(physics[i],0x10,i-7.0f); putfloat(physics[i],0x14,i+0.25f);
            memset(rotations[i],0,24); putfloat(rotations[i],8,1); putfloat(rotations[i],16,1);
            putfloat(mesh_info[i],4,factor[i]);
            defs[i][0xa0]=has[i] ? 8:0; *reinterpret_cast<int*>(defs[i]+4)=100;
            *reinterpret_cast<int*>(meshes[i]+4)=100;
            for (int j=0;j<6;++j) putfloat(meshes[i],0x84+j*4,i*100.0f+j+0.25f);
            if (scan[i] && has[i] && available[i]) ++want;
        }
        env_calls=manager_calls=particle_calls=camera_calls=masks=resized=0; memset(mesh_reads,0,sizeof(mesh_reads));
        CWorld* target=reinterpret_cast<CWorld*>(world);
        target->CWorld::PreparePrimitivesForEngine(*reinterpret_cast<CEnginePrimitivePrepareInfo*>(prep));
        check(env_calls==int(!sent));
        check(resized==int(!sent && weather));
        check(masks==(!sent && weather ? want : 0));
        check(world[0x164]==(sent||weather));
        check(manager_calls==1 && camera_calls==1 && particle_calls==render);
    }
    printf("004a1cb0_TEST %s: 512 cases, %d checks, %d errors\n",errors ? "FAIL" : "PASS",checks,errors);
    return errors!=0;
}
