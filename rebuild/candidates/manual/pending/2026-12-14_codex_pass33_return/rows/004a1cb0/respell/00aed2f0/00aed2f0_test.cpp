#define FABLE_PHYSICAL_PARTICLE_SYSTEMS
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00aed2f0.cpp"
#endif
static unsigned checks,errors;
static void check_line(bool ok,unsigned line){++checks;if(!ok){if(errors<12)printf("line %u\n",line);++errors;}}
#define ck(result) check_line((result),__LINE__)
typedef unsigned char U8;
static U8 em[0x180],info[116],sys[2][128],obj[0xb0];
static void* table[24];
static void* eng=table;
static float& fl(void* p,int n){return *reinterpret_cast<float*>((U8*)p+n);}
static unsigned& wd(void* p,int n){return *reinterpret_cast<unsigned*>((U8*)p+n);}
static void*& pt(void* p,int n){return *reinterpret_cast<void**>((U8*)p+n);}
#include "engine/C3DVector.h"
class CEnginePrimitivePrepareInfo;
class C3DBoundingSphere { public: void AddToBounds(const C3DVector&,float); };
namespace NParticleEngine {
template<class A,class B> class CParticleUpdateParameters;
class CParticleEmitter {
public:
    bool IsVisible(float,const CEnginePrimitivePrepareInfo&);
    C3DVector GetCurrentPos() const;
};
class CParticleSystem { public: bool GetBoundingSphereWorldSpace(C3DBoundingSphere&,float,const CParticleUpdateParameters<unsigned long,unsigned long>&); };
}
using namespace NParticleEngine;
static unsigned case_id,queries,systems,sphereadds;
static bool sphere_answer;
extern "C" bool __fastcall sphere_test(void* self,void*,const void* s){ck(self==&eng);ck(fl((void*)s,12)>0);++queries;return sphere_answer;}
extern "C" bool __fastcall system_sphere(void* self,void*,void* sphere,float dist,const void* params){ck(self==sys[0]&&dist==7.25f&&params==em+0x14);++systems;fl(sphere,0)=1;fl(sphere,4)=2;fl(sphere,8)=3;fl(sphere,12)=4;return (case_id&2048)==0;}
extern "C" void __fastcall sphere_add(void* self,void*,const void* centre,float radius){ck(self==em+0x144);if(systems){ck((case_id&2048)?(radius==0.1f&&fl((void*)centre,0)==13.5f):(radius==4&&fl((void*)centre,0)==1));memcpy(self,centre,12);fl(self,12)=radius;}++sphereadds;}
inline void C3DBoundingSphere::AddToBounds(const C3DVector& centre,float radius) { sphere_add(this,0,&centre,radius); }
struct PtrItem {void* data;void* info;};static PtrItem entry;
#ifdef FABLE_PHYSICAL_PARTICLE_SYSTEMS
static void* componentSlots[20];
static void* component = componentSlots;
static unsigned char componentEntry[24];
static bool __fastcall componentBounds(void* receiver, void*, void* sphere, float time,
                                       void* system, const void* parameters)
{
    ck(receiver == &component && system == sys[0] && parameters == sys[0]+0x24);
    ck(fl(sphere,12)==0.0f);
    return system_sphere(system, 0, sphere, time, em + 0x14);
}
#endif
// Check that the linked fixture interfaces have members of the expected C++ types.
template<class Method> static bool HasFixtureMember(Method value) { return value != 0; }
int main(){
#ifdef FABLE_TEST_LINK_SUBJECT
    if (!(HasFixtureMember(&C3DBoundingSphere::AddToBounds))) return 1;
#endif

 table[21]=(void*)sphere_test;pt(info,0x34)=&eng;entry.data=sys[0];
 for(case_id=0;case_id<4096;++case_id){
   memset(em,0,sizeof(em));memset(sys,0,sizeof(sys));queries=systems=sphereadds=0;
#ifdef FABLE_PHYSICAL_PARTICLE_SYSTEMS
   componentSlots[19] = (void*)componentBounds;
   pt(sys[0],12) = &componentEntry;
   pt(sys[0],16) = &componentEntry + 1;
   pt(componentEntry,8) = &component;
   componentEntry[16] = 1;
#endif
   bool sleep=(case_id&1)!=0,two=(case_id&2)!=0,cached=(case_id&4)!=0,present=(case_id&8)!=0;
   bool dead=(case_id&16)!=0,enabled=(case_id&32)!=0,positive=(case_id&64)!=0;sphere_answer=(case_id&128)!=0;
   wd(em,0x40)=(sleep?1024:0)|(two?2048:0);em[0x44]=8;em[0x45]=cached?6:0;
   pt(em,8)=&entry;pt(em,12)=&entry+unsigned(present);pt(em,16)=&entry+1;fl(em,0x150)=2;
   float dist=(case_id&256)?50.0f:((case_id&512)?-1.0f:((case_id&1024)?6.0f:3.0f));fl(em,0x154)=dist;fl(em,0x15c)=10;fl(em,0x160)=7;fl(em,0x164)=0;fl(em,0x168)=4;
   sys[0][0x50]=(dead?4:0)|(enabled?2:0);fl(sys[0],0x54)=positive?1.0f:0.0f;fl(sys[0],0x58)=-4.0f;
   fl(em,0xd4)=13.5f;bool value=reinterpret_cast<CParticleEmitter*>(em)->IsVisible(7.25f,*reinterpret_cast<const CEnginePrimitivePrepareInfo*>(info));float alpha=two?0.0f:(dist<0||dist>10?0:dist<4?dist/4:1);
   bool inside=!sleep&&!two&&alpha>0;bool active=present&&enabled&&!dead&&positive;bool built=inside&&!cached;
   ck(value==(!sleep&&(two||(inside&&sphere_answer&&(cached||active)))));ck(value==bool(em[0x44]&8));
   ck(queries==unsigned(inside&&(cached||active)));ck(systems==unsigned(built&&active));ck(sphereadds==unsigned(built&&present));
   if(present&&(two&&!sleep||inside)){ck(fl(sys[0],0x58)==alpha);}
 }
 printf("00aed2f0_TEST %s: 4096 cases, %u checks, %u errors\n",errors?"FAIL":"PASS",checks,errors);return errors!=0;
}
