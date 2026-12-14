#ifdef FABLE_TEST_WITH_WORLD_MANAGERS
#define FABLE_TEST_WITH_WORLD_MESH
#endif
#ifdef FABLE_TEST_WITH_WORLD_MESH
#define FABLE_TEST_WITH_WORLD_HANDLES
#endif
#ifdef FABLE_TEST_WITH_WORLD_HANDLES
#define FABLE_TEST_WITH_WORLD_DEFS
#endif
#ifdef FABLE_TEST_WITH_WORLD_DEFS
#define FABLE_TEST_WITH_WORLD_RENDER
#endif
#define FABLE_TEST_LINK_SUBJECT
#ifndef FABLE_TEST_WITH_WORLD_DEFS
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#endif
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#include <math.h>
#include <stdio.h>
#include <string.h>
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
#ifdef FABLE_TEST_WITH_WORLD_RENDER
static bool hasSphere[4];static unsigned worldWeatherQueries,meshSpheres,physicsSpheres;
#endif
static int index_for(const void* p) {
    for (int i=0;i<4;++i) if (physics[i]==p) return i;
    check(false); return 0;
}
static bool near(float a,float b) { return fabs(double(a)-b)<0.001*(1.0+fabs(double(b))); }

#ifndef FABLE_TEST_WITH_WORLD_RENDER
inline bool CEnvironment::IsEnvironmentRequiringWeatherMasks() const
{
    check(this==reinterpret_cast<CEnvironment*>(env_storage)); ++env_calls; return weather!=0;
}

#endif
#ifndef FABLE_TEST_WITH_WORLD_DEFS
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long idx) const
{
    check(this == reinterpret_cast<const CDefinitionManager*>(def_manager) && idx >= 1 && idx <= 4);
    ++*reinterpret_cast<int*>(defs[idx - 1] + 4);
    return CDefPointer<const CDefClassBase>(reinterpret_cast<const CDefClassBase*>(defs[idx - 1]));
}
inline const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const
{
    check(this == reinterpret_cast<const CThingSearchTools*>(search) && type == 3);
    return *reinterpret_cast<const std::list<CClass*>*>(type_info[type]);
}

#endif
#ifndef FABLE_TEST_WITH_WORLD_RENDER
inline void CTCPhysicsBase::GetBoundingInfo(C3DVector& center, float& radius) const
{
    int i=index_for(this);
    center=C3DVector(i+1.0f,i-2.5f,4.25f-i); radius=i+5.0f;
}

#endif
#ifndef FABLE_TEST_WITH_WORLD_MANAGERS
inline void CThingManager::PreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info)
{
    check(this==reinterpret_cast<CThingManager*>(manager) && &info==reinterpret_cast<const CEnginePrimitivePrepareInfo*>(prep));
    ++manager_calls;
}

#endif
namespace NGlobalConsole { bool PrepareParticlePrimitives; }
namespace NParticleEngine {
#ifndef FABLE_TEST_WITH_WORLD_MANAGERS
inline CParticleEmitterManager& FABLE_FASTCALL GetParticleEmitterManager()
{
    check(NGlobalConsole::PrepareParticlePrimitives && manager_calls==1);
    return *reinterpret_cast<CParticleEmitterManager*>(particle_storage);
}
inline void CParticleEmitterManager::PreparePrimitives(const ::CEnginePrimitivePrepareInfo& info)
{
    check(this==reinterpret_cast<CParticleEmitterManager*>(particle_storage) && &info==reinterpret_cast<const CEnginePrimitivePrepareInfo*>(prep));
    ++particle_calls;
}
#endif

}
#ifndef FABLE_TEST_WITH_WORLD_HANDLES
template<> inline void std::vector<CEnginePrimitiveHandle>::resize(unsigned n)
{
    check(reinterpret_cast<void*>(this)==world+0x168 && n<=4);
    put(this,0,handles); put(this,4,handles+n); put(this,8,handles+4);
    ++resized;
}

#endif
#ifndef FABLE_TEST_WITH_WORLD_MESH
inline CPhysicsMeshObject CTCPhysicsBase::GetPhysicsMeshObject() const
{
    active = index_for(this);
    unsigned long meshObject[sizeof(CPhysicsMeshObject) / sizeof(unsigned long)] = {0};
    put(meshObject,4,meshes[active]);
    return *reinterpret_cast<const CPhysicsMeshObject*>(meshObject);
}
inline CPhysicsMeshObject::~CPhysicsMeshObject()
{
    check(*reinterpret_cast<void**>(reinterpret_cast<char*>(this)+4)==meshes[active]);
}

#endif
static void* __fastcall get_mesh_info(void* p,void*)
{
    int i=index_for(p); ++mesh_reads[i];
#ifdef FABLE_TEST_WITH_WORLD_MESH
    active=i;if(mesh_reads[i]==4)return mesh_info[i];
#endif
#ifdef FABLE_TEST_WITH_WORLD_RENDER
    if(mesh_reads[i]==2){if(hasSphere[i])++meshSpheres;else ++physicsSpheres;return hasSphere[i]?mesh_info[i]:0;}
#endif
    return (mesh_reads[i]==1 ? available[i] : scales[i]) ? mesh_info[i] : 0;
}
static void* __fastcall get_orientation(void* p,void*) { return rotations[index_for(p)]; }
#ifdef FABLE_TEST_WITH_WORLD_MANAGERS
extern bool g_LatchForceResendPrimitives;
namespace NParticleEngine {extern bool RenderingEnabled;}
static unsigned char renderThing[0x130], bulletManager[0x100];
static void* renderSlots[40];static Node particleHead;
static unsigned preparedThings, removedThings, renderedParticleFrames, clearedParticleFrames,drawQueries;
extern "C" void* worldParticleManager(){return particle_storage;}
static bool __fastcall worldDrawable(void* p,void*){check(p==renderThing);++drawQueries;return false;}
static void __fastcall worldPrepareThing(void* p,void*,const void* info){check(p==renderThing && info==prep);++preparedThings;}
static void setupWorldManagers(){
    bool listed=(step&1)!=0;
    renderSlots[27]=reinterpret_cast<void*>(&worldDrawable);renderSlots[36]=reinterpret_cast<void*>(&worldPrepareThing);put(renderThing,0,renderSlots);
    renderThing[0x91]=(step&8)!=0;put(manager,0x84,listed?renderThing:0);put(manager,0x88,listed?renderThing:0);
    manager[0x99]=(step&4)!=0;manager[0x56]=(step&16)!=0;g_LatchForceResendPrimitives=!manager[0x56];put(world,0x68,bulletManager);
    particleHead.next=particleHead.prev=&particleHead;put(particle_storage,0,&particleHead);
    NParticleEngine::RenderingEnabled=(step&2)!=0;particle_storage[0x1010]=2;*reinterpret_cast<long*>(particle_storage+0x100c)=-1;
}
static void checkWorldManagers(){
    const bool retained=(step&1)&&(step&4)&&!(step&8);
    check(manager[0x56]==0 && g_LatchForceResendPrimitives==((step&16)!=0));
    check(*reinterpret_cast<void**>(manager+0x84)==(retained?renderThing:0));check(*reinterpret_cast<void**>(manager+0x88)==(retained?renderThing:0));
    if(!retained && (step&1))++removedThings;
    check(particle_storage[0x1010]==((render&&!NParticleEngine::RenderingEnabled)?3:2));
    check(*reinterpret_cast<long*>(particle_storage+0x100c)==((render&&NParticleEngine::RenderingEnabled)?0:-1));
    if(render) {if(NParticleEngine::RenderingEnabled)++renderedParticleFrames;else ++clearedParticleFrames;}
}
#endif
static void __fastcall camera_prepare(void* self,void*,const void* info)
{
#ifdef FABLE_TEST_WITH_WORLD_MANAGERS
    check(self==camera_storage && info==prep);checkWorldManagers();
#else
    check(self==camera_storage && info==prep && manager_calls==1 && particle_calls==render);
#endif
    ++camera_calls;
}
static void __fastcall set_mask(void* self,void*,unsigned char* handle,const unsigned char* mask,unsigned flags)
{
    int i=active;
    int slot=0; for (int j=0;j<i;++j) if (scan[j]) ++slot;
    check(self==engine_storage && flags==0 && handle==handles[slot]);
    check(*reinterpret_cast<const unsigned*>(mask)==31 && *reinterpret_cast<const unsigned*>(mask+4)==0);
    float scale=scales[i] ? factor[i] : 1.0f;
#ifdef FABLE_TEST_WITH_WORLD_RENDER
    if(!hasSphere[i]){check(number(mask,0xc)==i+4.0f && number(mask,0x10)==i-7.0f && number(mask,0x14)==2*i+5.25f);}
    else
#endif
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
struct WorldFixtureDefinitionAccess:CDefinitionManager{using CDefinitionManager::GetPDefFromGlobalIndex;};
struct WorldFixtureSearchAccess:CThingSearchTools{using CThingSearchTools::PeekTypeList;};
static void checkWorldFixtures(){
#ifndef FABLE_TEST_WITH_WORLD_RENDER
    check(!reinterpret_cast<CEnvironment*>(env_storage)->IsEnvironmentRequiringWeatherMasks());
    C3DVector pos;float radius;reinterpret_cast<CTCPhysicsBase*>(physics[0])->GetBoundingInfo(pos,radius);
    check(pos.X==1.0f&&radius==5.0f);
#endif
#ifndef FABLE_TEST_WITH_WORLD_DEFS
    check(&reinterpret_cast<WorldFixtureSearchAccess*>(search)->PeekTypeList(3)==reinterpret_cast<const std::list<CClass*>*>(type_info[3]));
    *reinterpret_cast<int*>(defs[0]+4)=10;
    {CDefPointer<const CDefClassBase> def=reinterpret_cast<const WorldFixtureDefinitionAccess*>(def_manager)->GetPDefFromGlobalIndex(1);}
    check(*reinterpret_cast<int*>(defs[0]+4)==10);
#endif
#ifndef FABLE_TEST_WITH_WORLD_MANAGERS
    reinterpret_cast<CThingManager*>(manager)->PreparePrimitivesForEngine(*reinterpret_cast<CEnginePrimitivePrepareInfo*>(prep));
    NGlobalConsole::PrepareParticlePrimitives=true;
    NParticleEngine::GetParticleEmitterManager().PreparePrimitives(*reinterpret_cast<CEnginePrimitivePrepareInfo*>(prep));
#endif
#ifndef FABLE_TEST_WITH_WORLD_HANDLES
    reinterpret_cast<std::vector<CEnginePrimitiveHandle>*>(world+0x168)->resize(0);
#endif
#ifndef FABLE_TEST_WITH_WORLD_MESH
    *reinterpret_cast<unsigned*>(meshes[0]+4)=10;
    {CPhysicsMeshObject mesh=reinterpret_cast<CTCPhysicsBase*>(physics[0])->GetPhysicsMeshObject();}
#endif
}
#ifdef FABLE_TEST_WITH_WORLD_DEFS
static unsigned long worldDefEntries[4][4];static void* worldDefRows[5];
static void setupWorldDefinitions(){
    for(unsigned i=0;i<4;++i){worldDefRows[i+1]=worldDefEntries[i];put(worldDefEntries[i],0xc,defs[i]);}
    put(def_manager,0xa4,worldDefRows);
}
#endif
#ifdef FABLE_TEST_WITH_WORLD_MESH
static unsigned long meshBank[256],bankInfo[4][8],bankData[4][16];
static void* bankRows[4];
extern "C" void* worldMeshThingManager(){return manager;}
static void setupWorldMeshes(){
    put(manager,0x24,world);put(world,0x3c,meshBank);put(meshBank,0x380,bankRows);put(meshBank,0x384,bankRows+4);put(meshBank,0x388,bankRows+4);
    for(int i=0;i<4;++i){bankRows[i]=bankInfo[i];put(bankInfo[i],0xc,bankData[i]);put(bankData[i],0x24,meshes[i]);}
}
#endif
int main()
{
    put(world,0x10,def_manager); put(world,0x18,env_storage); put(world,0x20,search);
    put(world,0x34,camera_storage); put(world,0x50,manager); put(prep,0x34,engine_storage);
    put(search,8,manager); put(manager,4,type_info); put(type_info[3],0,&head);
    engine_storage[0]=engine_table; camera_storage[0]=camera_table;
    physics_table[72]=reinterpret_cast<void*>(&get_orientation);
    physics_table[93]=reinterpret_cast<void*>(&get_mesh_info);
    engine_table[23]=reinterpret_cast<void*>(&set_mask); camera_table[2]=reinterpret_cast<void*>(&camera_prepare);
#ifdef FABLE_TEST_WITH_WORLD_DEFS
    setupWorldDefinitions();
#endif
#ifdef FABLE_TEST_WITH_WORLD_MESH
    setupWorldMeshes();
#endif
    checkWorldFixtures();
#ifdef FABLE_TEST_WITH_WORLD_HANDLES
    put(world,0x168,handles);put(world,0x16c,handles);put(world,0x170,handles+4);
    unsigned handleGrows=0,handleShrinks=0;
#endif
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
#ifdef FABLE_TEST_WITH_WORLD_MESH
            *reinterpret_cast<unsigned*>(mesh_info[i])=i;
#endif
#ifdef FABLE_TEST_WITH_WORLD_RENDER
            hasSphere[i]=((step+i)&2)!=0;putfloat(physics[i],0x34,i+5.0f);
            putfloat(mesh_info[i],8,-3.0f);putfloat(mesh_info[i],12,4.5f);putfloat(mesh_info[i],16,4.0f-2*i);putfloat(mesh_info[i],20,i+5.0f);
#endif
            defs[i][0xa0]=has[i] ? 8:0; *reinterpret_cast<int*>(defs[i]+4)=100;
            *reinterpret_cast<int*>(meshes[i]+4)=100;
            for (int j=0;j<6;++j) putfloat(meshes[i],0x84+j*4,i*100.0f+j+0.25f);
            if (scan[i] && has[i] && available[i]) ++want;
        }
        env_calls=manager_calls=particle_calls=camera_calls=masks=resized=0; memset(mesh_reads,0,sizeof(mesh_reads));
#ifdef FABLE_TEST_WITH_WORLD_RENDER
        const unsigned offsets[3]={0x1c4,0x1c0,0x1c8};
        for(unsigned wi=0;wi<3;++wi)putfloat(env_storage,offsets[wi],wi==(step%3)&&weather ? 0.0002f:0.0001f);
        ++worldWeatherQueries;
#endif
#ifdef FABLE_TEST_WITH_WORLD_HANDLES
        int previousHandleCount=(static_cast<char*>(*reinterpret_cast<void**>(world+0x16c))-reinterpret_cast<char*>(handles))/8;
#endif
#ifdef FABLE_TEST_WITH_WORLD_MANAGERS
        setupWorldManagers();
#endif
        CWorld* target=reinterpret_cast<CWorld*>(world);
        target->CWorld::PreparePrimitivesForEngine(*reinterpret_cast<CEnginePrimitivePrepareInfo*>(prep));
#ifndef FABLE_TEST_WITH_WORLD_RENDER
        check(env_calls==int(!sent));
#endif
#ifdef FABLE_TEST_WITH_WORLD_HANDLES
        int scanned=0;for(int si=0;si<count;++si)if(scan[si])++scanned;
        int expectedHandles=!sent&&weather?scanned:previousHandleCount;
        check(*reinterpret_cast<void**>(world+0x168)==handles && *reinterpret_cast<void**>(world+0x16c)==handles+expectedHandles && *reinterpret_cast<void**>(world+0x170)==handles+4);
        for(int hi=0;hi<expectedHandles;++hi)check(*reinterpret_cast<void**>(handles[hi])!=0 && *reinterpret_cast<void**>(handles[hi]+4)==0);
        if(expectedHandles>previousHandleCount)++handleGrows;if(expectedHandles<previousHandleCount)++handleShrinks;
#else
        check(resized==int(!sent && weather));
#endif
        check(masks==(!sent && weather ? want : 0));
        check(world[0x164]==(sent||weather));
#ifdef FABLE_TEST_WITH_WORLD_MESH
        for(int mi=0;mi<count;++mi)check(*reinterpret_cast<int*>(meshes[mi]+4)==100);
#endif
#ifdef FABLE_TEST_WITH_WORLD_DEFS
        for(int t=0;t<count;++t)check(*reinterpret_cast<int*>(defs[t]+4)==100);
#endif
#ifdef FABLE_TEST_WITH_WORLD_MANAGERS
        check(camera_calls==1);
#else
        check(manager_calls==1 && camera_calls==1 && particle_calls==render);
#endif
    }
#ifdef FABLE_TEST_WITH_WORLD_RENDER
    check(worldWeatherQueries==512 && meshSpheres && physicsSpheres);
    printf("%u mesh spheres, %u physics spheres\n",meshSpheres,physicsSpheres);
#endif
#ifdef FABLE_TEST_WITH_WORLD_HANDLES
    check(handleGrows && handleShrinks);printf("%u handle vector growths, %u shrinks\n",handleGrows,handleShrinks);
#endif
#ifdef FABLE_TEST_WITH_WORLD_MANAGERS
    check(preparedThings==64 && removedThings==192 && drawQueries==192 && renderedParticleFrames && clearedParticleFrames);
    printf("%u render-list draws, %u removals, %u visibility checks, %u particle frames rendered, %u cleared\n",preparedThings,removedThings,drawQueries,renderedParticleFrames,clearedParticleFrames);
#endif
    printf("004a1cb0_TEST %s: 512 cases, %d checks, %d errors\n",errors ? "FAIL" : "PASS",checks,errors);
    return errors!=0;
}
