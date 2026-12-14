#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
#define FABLE_RETAIL_STLP_VECTOR_C
#else
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#endif
#define FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_LONG_CLEAR_OWNER_PASS32
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"
#include "engine/CIEngine.h"

using namespace NParticleEngine;
static int trial;
#define CHECK(c) do {if(!(c)){printf("trial %d line %d\n",trial,__LINE__);exit(2);}}while(0)
template<class T> struct Image {
    union { unsigned long alignment; unsigned char data[sizeof(T)]; };
    T* reset(){memset(data,0,sizeof(data));return reinterpret_cast<T*>(data);}
    template<class U> void put(unsigned pos,U v){CHECK(pos+sizeof(U)<=sizeof(T));memcpy(data+pos,&v,sizeof(v));}
    template<class U> U get(unsigned pos){U v;CHECK(pos+sizeof(U)<=sizeof(T));memcpy(&v,data+pos,sizeof(v));return v;}
};
typedef std::list<CParticle*> Collection;
struct System : CParticleSystem {
    void prepare(int n,CIEngine* e=0){PEngine=e;NoActiveParticles=n;}
    long count(){return NoActiveParticles;}
};
static Image<System> sys[16];
static Image<CParticle> sample[16];
static Image<CArray<long> > ids[16];
static void init(CParticle* p,int i) {
    CArray<long>* group=ids[i].reset();
    sample[i].put(0x84,group);sample[i].put(0x88,group+1);sample[i].put(0x8c,group+1);
}
static void checkCleared(int i){
    CHECK(sample[i].get<void*>(0x84)==sample[i].get<void*>(0x88));
    CHECK(sample[i].get<void*>(0x90)==sample[i].get<void*>(0x94));
}
template<class T> static void require(T p){CHECK(p!=0);}

#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
#endif

static unsigned long children[32];
static int calls,notifications,deletions;
static void FABLE_FASTCALL child(CIEngine*,void*,CEnginePrimitiveHandle& h,unsigned long id){
    CHECK(calls<32&&!h.IsNull());children[calls++]=id;
}
struct Primitive{void** slots;long references;};
static void FABLE_FASTCALL notify(Primitive* p,void*,CEnginePrimitiveHandle& h){
    CHECK(p->references==1&&!h.IsNull());++notifications;
}
static void FABLE_FASTCALL dispose(Primitive* p,void*){CHECK(!p->references);++deletions;}
static Image<CEnginePrimitiveHandle> handles[4];
static Image<CArray<long> > groups[4];
static long values[4][6];
static void run(int n,int mask,int missing,int width,int engine,int extra){
    ++trial;calls=notifications=deletions=0;
    void* vtable[31]={0};vtable[30]=reinterpret_cast<void*>(&child);void** engineTable=vtable;
    void* services[4]={0,reinterpret_cast<void*>(&dispose),0,reinterpret_cast<void*>(&notify)};
    System* s=sys[0].reset();
    s->prepare(1,engine?reinterpret_cast<CIEngine*>(&engineTable):0);
    Collection list;
    CParticle* p=sample[0].reset();list.push_back(p);
    Primitive primitives[4];
    int active=0,nonempty=0;
    for(int i=0;i<n;++i) {
        CEnginePrimitiveHandle* h=new(handles[i].reset()) CEnginePrimitiveHandle;
        primitives[i].slots=services;primitives[i].references=1+extra;
        if(mask&(1<<i)){
            handles[i].put(4,primitives+i);
            ++nonempty;
            if(active==i) ++active;
        }
        groups[i].reset();
        long* row=values[i];
        for(int j=0;j<width;++j) row[j]=(j==missing)?-1:100*i+j;
        groups[i].put(0,row);groups[i].put(4,row+width);groups[i].put(8,row+width);
    }
    unsigned char* g=reinterpret_cast<unsigned char*>(groups);
    unsigned char* h=reinterpret_cast<unsigned char*>(handles);
    sample[0].put(0x84,g);sample[0].put(0x88,g+n*12);sample[0].put(0x8c,g+n*12);
    sample[0].put(0x90,h);sample[0].put(0x94,h+n*8);sample[0].put(0x98,h+n*8);
    Collection::iterator it=list.begin();
    s->ClearParticle(it);
    CHECK(*it==p&&list.size()==1);checkCleared(0);
    int expected=0;
    if(engine) for(int k=0;k<active;++k)
        for(int j=0;j<width&&j!=missing;++j)CHECK(children[expected++]==100*k+j);
    CHECK(calls==expected);
    CHECK(deletions==(extra?0:nonempty)&&notifications==deletions);
    for(int k=0;k<n;++k) CHECK(primitives[k].references==extra+!(mask&(1<<k)));
    s->ClearParticle(it);CHECK(calls==expected);checkCleared(0);
}
int main(){
    std::vector<long> source,copy;
    copy=source;CHECK(copy.size()==0);
    CBaseClass probe;
    for(int n=0;n<=4;++n)for(int mask=0;mask<(1<<n);++mask)
     for(int m=-1;m<6;++m)for(int w=0;w<=6;++w)
      for(int e=0;e<2;++e)for(int r=0;r<2;++r)run(n,mask,m,w,e,r);
    printf("%d cases 00af5090_TEST PASS\n",trial);return 0;
}
