#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00b0c910.cpp"
#endif
static unsigned checks,errors;
static void ck(bool ok){++checks;if(!ok)++errors;}
typedef unsigned char U8;
static U8 em[0x180],info[116],sys[2][128],obj[0xb0];
static void* table[24];
static void* eng=table;
static float& fl(void* p,int n){return *reinterpret_cast<float*>((U8*)p+n);}
static unsigned& wd(void* p,int n){return *reinterpret_cast<unsigned*>((U8*)p+n);}
static void*& pt(void* p,int n){return *reinterpret_cast<void**>((U8*)p+n);}
class CEnginePrimitivePrepareInfo;class CEnginePrimitiveHandle;class CIEngine;class CBaseObject;
class CBaseIntelligentPointer {public:CBaseObject* GetPItem() const;};
namespace NParticleEngine {
class CParticleSystem;
template<class T,class U> class CParticleUpdateParameters;
class CParticleEmitter {public:bool Initialise(CIEngine*);void StartFrame(float,const CEnginePrimitivePrepareInfo&);void PreparePrimitives(float,const CEnginePrimitivePrepareInfo&);};
class CPSCUpdateNormal {public:virtual void PreparePrimitives(float,const CEnginePrimitivePrepareInfo&,CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,CEnginePrimitiveHandle&);};
}
using namespace NParticleEngine;
static void run_update(void* subject,void*,float time,const void* info,void* system,const void* params,void* handle) {
 reinterpret_cast<CPSCUpdateNormal*>(subject)->CPSCUpdateNormal::PreparePrimitives(time,*reinterpret_cast<const CEnginePrimitivePrepareInfo*>(info),*reinterpret_cast<CParticleSystem*>(system),*reinterpret_cast<const CParticleUpdateParameters<unsigned long,unsigned long>*>(params),*reinterpret_cast<CEnginePrimitiveHandle*>(handle));
}
struct Node{Node* next;Node* prev;void** vtable;void* emitter;};static Node head;static void* vptrs[1];
static unsigned passid,get_calls,kills,initialised,started,prepared,count;
static U8 emit[4][0x50];static int from[4],to[4];
extern "C" void* __fastcall get_item(void* self,void*){++get_calls;return pt(self,4);}
extern "C" void* __fastcall dtor_item(void* self,void*,unsigned flag){ck(flag==0);++kills;return self;}
extern "C" bool __fastcall init_item(void* self,void*,void* engine){ck(engine==&eng);++initialised;return true;}
extern "C" void __fastcall start_item(void* self,void*,float time,const void* i){ck(time==-2.5f&&i==info);++started;}
extern "C" void __fastcall prep_item(void* self,void*,float time,const void* i){ck(time==-2.5f&&i==info);ck(started==prepared+1);if(prepared<4)to[prepared]=((U8*)self-&emit[0][0])/sizeof(emit[0]);++prepared;}
// Check that the linked fixture interfaces have members of the expected C++ types.
template<class Method> static bool HasFixtureMember(Method value) { return value != 0; }
int main(){
#ifdef FABLE_TEST_LINK_SUBJECT
    if (!(HasFixtureMember(&CBaseIntelligentPointer::GetPItem) && HasFixtureMember(&CParticleEmitter::Initialise) && HasFixtureMember(&CParticleEmitter::StartFrame))) return 1;
#endif

 vptrs[0]=(void*)dtor_item;pt(info,0x34)=&eng;
 for(passid=0;passid<1024;++passid){
   count=passid%5;unsigned dead=0,unready=0,expected_count=0;get_calls=kills=initialised=started=prepared=0;
   head.next=head.prev=&head;pt(obj,0x9c)=&head;
   for(unsigned j=0;j<count;++j){
      unsigned state=(passid>>(2*j))&3;wd(emit[j],0x40)=((state&1)?32:0)|((state&2)?256:0);
      Node* node=(Node*)malloc(sizeof(Node));node->next=&head;node->prev=head.prev;node->vtable=vptrs;node->emitter=emit[j];head.prev->next=node;head.prev=node;
      if(state&1)++dead;else{from[expected_count++]=j;if(!(state&2))++unready;}
   }
   run_update(obj,0,-2.5f,info,sys[0],sys[1],em);
   ck(kills==dead&&initialised==unready&&started==expected_count&&prepared==expected_count);
   ck(get_calls==dead+4*expected_count+unready);
   Node* n=head.next;for(unsigned j=0;j<expected_count;++j){ck(n!=&head&&n->emitter==emit[from[j]]&&to[j]==from[j]);Node* next=n->next;free(n);n=next;}
   ck(n==&head);
 }
 printf("00b0c910_TEST %s: 1024 cases, %u checks, %u errors\n",errors?"FAIL":"PASS",checks,errors);return errors!=0;
}

inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {return static_cast<CBaseObject*>(get_item(const_cast<CBaseIntelligentPointer*>(this),0));}
inline bool CParticleEmitter::Initialise(CIEngine* engine){return init_item(this,0,engine);}
inline void CParticleEmitter::StartFrame(float time,const CEnginePrimitivePrepareInfo& i){start_item(this,0,time,&i);}
void CParticleEmitter::PreparePrimitives(float time,const CEnginePrimitivePrepareInfo& i){prep_item(this,0,time,&i);}
