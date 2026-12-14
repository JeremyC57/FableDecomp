#define FABLE_PHYSICAL_PARTICLE_SYSTEMS
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00aee560.cpp"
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
class CEnginePrimitivePrepareInfo; class CEnginePrimitiveHandle; class C3DBoundingSphere;
enum EEngineEffectWaterStage;
class CEnginePrimitiveParticleGroup { public:
 CEnginePrimitiveParticleGroup(float,const C3DBoundingSphere&,bool,bool,EEngineEffectWaterStage,bool,bool,bool);
};
namespace NParticleEngine {
class CParticleEmitter { public:void PreparePrimitives(float,const CEnginePrimitivePrepareInfo&); };
class CParticleSystem { public:void PreparePrimitives(float,const CEnginePrimitivePrepareInfo&,CEnginePrimitiveHandle&); };
}
using namespace NParticleEngine;
static unsigned flags,case_id,submitted,prepared,constructed;
struct PtrItem {void* ptr;void* info;};static PtrItem items[2];
extern "C" void __fastcall add_group(void* self,void*,void* handle,const void* data,long mask){
  ck(self==&eng&&handle==em+0x38);++submitted;
  if(case_id&2){
    ck(mask==0x42&&wd((void*)data,0)==0x20&&wd((void*)data,12)==21);ck(fl((void*)data,0x44)==-14.0f&&fl((void*)data,0x48)==31.0f);
    ck(fl((void*)data,0x14)==0.5f&&fl((void*)data,0x24)==0.25f&&fl((void*)data,0x34)==-1.0f);
    ck(fl((void*)data,0x38)==-3.0f&&fl((void*)data,0x3c)==2.0f&&fl((void*)data,0x40)==9.0f);
   } else {
#ifdef FABLE_PHYSICAL_PARTICLE_SYSTEMS
    const unsigned char* group = static_cast<const unsigned char*>(data);
    ck(mask == 2 && wd((void*)data,0) == 24 && fl((void*)data,12) == 24.5f);
    ck(group[16] == bool(case_id & 4) && group[17] == bool(case_id & 8));
    ck(wd((void*)data,20) == ((case_id & 16) ? 0u : (case_id & 32) ? 1u : 2u));
    ck(group[25] == bool(case_id & 64) && group[26] == bool(case_id & 128) && group[27] == bool(case_id & 256));
    ck(!memcmp(group + 28, em + 0x144, 16));
    ++constructed;
#else
    ck(mask == 2 && wd((void*)data,0) == 0x12345678);
#endif
  }
}
extern "C" void* __fastcall make_group(void* self,void*,float dist,const void* sphere,bool scr,bool read,int stage,bool writable,bool clip,bool dith){
  ck(sphere==em+0x144&&dist==24.5f);ck((scr!=0)==bool(case_id&4)&&(read!=0)==bool(case_id&8));
  ck(stage==((case_id&16)?0:(case_id&32)?1:2));ck((writable!=0)==bool(case_id&64)&&(clip!=0)==bool(case_id&128)&&(dith!=0)==bool(case_id&256));
  wd(self,0)=0x12345678; ++constructed;return self;
}
extern "C" void __fastcall prepare_system(void* self,void*,float dist,const void* i,void* h){ck((self==sys[0]||self==sys[1])&&i==info&&h==em+0x38&&dist==-4.25f);++prepared;}
#ifdef FABLE_PHYSICAL_PARTICLE_SYSTEMS
static void* componentSlots[20];
static void* component = componentSlots;
static unsigned char componentEntries[2][24];
static void __fastcall componentPrepare(void* receiver, void*, float distance, const void* prepareInfo,
                                       void* system, void* parameters, void* handle)
{
    ck(receiver == &component && parameters == (U8*)system + 0x24);
    prepare_system(system, 0, distance, prepareInfo, handle);
}
#endif
int main(){
  table[23]=(void*)add_group;pt(info,0x34)=&eng;
  for(case_id=0;case_id<2048;++case_id){
    memset(em,0,sizeof(em));pt(em,8)=items;pt(em,12)=items+2;pt(em,16)=items+2;
    for(int j=0;j<2;++j){items[j].ptr=sys[j];sys[j][0x50]=(case_id&(512u<<j))?32:0;}
#ifdef FABLE_PHYSICAL_PARTICLE_SYSTEMS
    componentSlots[13] = (void*)componentPrepare;
    for (int k=0; k<2; ++k) {
        pt(sys[k],12) = &componentEntries[k];
        pt(sys[k],16) = &componentEntries[k] + 1;
        pt(componentEntries[k],8) = &component;
        componentEntries[k][16] = 1;
    }
    fl(em,0x144)=3.0f; fl(em,0x148)=-2.5f; fl(em,0x14c)=0.25f; fl(em,0x150)=4.5f;
#endif
    wd(em,0x40)=((case_id&1)?1024:0)|((case_id&2)?2048:0)|((case_id&4)?8:0)|((case_id&8)?16:0)|(21u<<16);
    em[0x44]=((case_id&16)?1:0)|((case_id&32)?2:0)|((case_id&64)?4:0)|((case_id&128)?128:0);
    em[0x45]=24|((case_id&256)?1:0);fl(em,0x154)=24.5f;fl(em,0x98)=-14;fl(em,0x9c)=31;
    fl(em,0xb0)=2;fl(em,0xc0)=4;fl(em,0xd0)=-1;fl(em,0xd4)=6;fl(em,0xd8)=-8;fl(em,0xdc)=9;
    constructed=submitted=prepared=0;reinterpret_cast<CParticleEmitter*>(em)->PreparePrimitives(-4.25f,*reinterpret_cast<CEnginePrimitivePrepareInfo*>(info));
    ck(submitted==unsigned(!(case_id&1))&&constructed==unsigned(!(case_id&3)));
    ck(prepared==((case_id&1)?0:unsigned(bool(case_id&512))+unsigned(bool(case_id&1024))));
    ck((em[0x45]&24)==((case_id&1)?24:0));
  }
  printf("00aee560_TEST %s: 2048 cases, %u checks, %u errors\n",errors?"FAIL":"PASS",checks,errors);return errors!=0;
}
