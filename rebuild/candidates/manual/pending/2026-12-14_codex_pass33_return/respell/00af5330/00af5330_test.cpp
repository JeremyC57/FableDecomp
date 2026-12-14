#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DTOR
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
static int calls;
static CParticle* visited[16];
inline void CParticleSystem::ClearParticle(ParticleIterator& it){
    CHECK(calls<16);visited[calls++]=*it;
}
#endif

static int disposed;
static void* FABLE_FASTCALL destroy(CParticle* p,void*,unsigned flags){
    CHECK(flags==1&&disposed<0);
    for(int i=0;i<16;++i) if(p==reinterpret_cast<CParticle*>(sample[i].data)){
        disposed=i;
#ifdef FABLE_TEST_WITH_PARTICLE_CLEAR
        checkCleared(i);
#else
        CHECK(calls==1&&visited[0]==p);
#endif
    }
    return p;
}
int main(){
    require(&CParticleSystem::ClearParticle);
    void* vt[2]={reinterpret_cast<void*>(&destroy),0};
    for(int n=1;n<=16;++n)for(int at=0;at<n;++at)for(int bias=0;bias<16;++bias){
        ++trial;disposed=-1;
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
        calls=0;
#endif
        System* s=sys[0].reset();s->prepare(n+bias);
        Collection* list=new(&s->GetParticleList()) Collection;
        Collection::iterator it;
        for(int j=0;j<n;++j){
            CParticle* p=sample[j].reset();
            sample[j].put<void**>(0,vt);init(p,j);
            list->push_back(p);
            if(j==at){it=list->end();--it;}
        }
        Collection::iterator after=it;++after;
        CHECK(s->DeleteParticle(it)==after);
        CHECK(disposed==at&&s->count()==n+bias-1&&list->size()==n-1);
        int pos=0;
        for(Collection::iterator k=list->begin();k!=list->end();++k){
            if(pos==at)++pos;
            CHECK(*k==reinterpret_cast<CParticle*>(sample[pos++].data));
        }
        list->~Collection();
    }
    printf("%d cases 00af5330_TEST PASS\n",trial);return 0;
}
