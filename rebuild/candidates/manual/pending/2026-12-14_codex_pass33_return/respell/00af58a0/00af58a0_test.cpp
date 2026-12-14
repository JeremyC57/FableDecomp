#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEAR_ALL_PASS33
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

int main(){
    require(&CParticleSystem::ClearParticle);
    Image<CEnginePrimitiveHandle> handle;
    for(int n=0;n<=16;++n)for(int start=0;start<16;++start)for(int step=1;step<16;step+=2){
        ++trial;
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
        calls=0;
#endif
        System* s=sys[0].reset();s->prepare(n);
        Collection* list=new(&s->GetParticleList()) Collection;
        for(int j=0;j<n;++j){
            int i=(start+step*j)&15;
            CParticle* p=sample[i].reset();init(p,i);
            list->push_back(p);
        }
        s->ClearAllParticles(*handle.reset());
        CHECK(s->count()==n&&list->size()==n);
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
        CHECK(calls==n);
#endif
        int pos=0;
        for(Collection::iterator k=list->begin();k!=list->end();++k){
            int i=(start+step*pos)&15;
            CHECK(*k==reinterpret_cast<CParticle*>(sample[i].data));
#ifdef FABLE_TEST_WITH_PARTICLE_CLEAR
            checkCleared(i);
#else
            CHECK(visited[pos]==*k);
#endif
            ++pos;
        }
        list->~Collection();
    }
    printf("%d cases 00af58a0_TEST PASS\n",trial);return 0;
}
