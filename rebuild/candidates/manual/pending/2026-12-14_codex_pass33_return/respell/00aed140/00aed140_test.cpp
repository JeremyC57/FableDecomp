#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEAR_ALL_PASS33
#define FABLE_RETAIL_CPARTICLEEMITTER_CLEAR_ALL_PASS33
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
class CIEngine;
#include "engine/CEnginePrimitiveHandle.h"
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

struct Emitter : CParticleEmitter {
    void mark(bool b){ClearedParticles=b;}
    bool marked()const{return ClearedParticles!=0;}
    CEnginePrimitiveHandle* handle(){return &PrimitiveGroupHandle;}
};
static Image<Emitter> emitter;
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
static int calls;
static CParticleSystem* visited[16];
static CEnginePrimitiveHandle* expected;
inline void CParticleSystem::ClearAllParticles(CEnginePrimitiveHandle& handle){
    CHECK(&handle==expected&&calls<16);visited[calls++]=this;
}
#endif
struct Cell {CParticleSystem* system;void* info;};
int main(){
    require(&CParticleSystem::ClearAllParticles);
    Cell cells[16];
    for(int n=0;n<=16;++n)for(int shift=0;shift<16;++shift)
     for(int step=1;step<16;step+=2)for(int mark=0;mark<2;++mark){
        ++trial;
        Emitter* e=emitter.reset();e->mark(mark!=0);
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
        expected=e->handle();calls=0;
#endif
        for(int j=0;j<n;++j){
            int i=(shift+step*j)&15;
            System* s=sys[i].reset();s->prepare(1);
            Collection* list=new(&s->GetParticleList()) Collection;
            CParticle* p=sample[i].reset();init(p,i);list->push_back(p);
            cells[j].system=s;cells[j].info=0;
        }
        emitter.put<Cell*>(8,cells);emitter.put(12,cells+n);emitter.put(16,cells+n);
        e->ClearAllParticles(0);CHECK(e->marked());
        e->ClearAllParticles(0);CHECK(e->marked());
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
        CHECK(calls==(mark?0:n));
#endif
        for(int j=0;j<n;++j){
            int i=(shift+step*j)&15;
#ifdef FABLE_TEST_WITH_PARTICLE_CLEAR
            if(!mark)checkCleared(i);
            else CHECK(sample[i].get<void*>(0x88)!=sample[i].get<void*>(0x84));
#else
            if(!mark)CHECK(visited[j]==cells[j].system);
#endif
            cells[j].system->GetParticleList().~Collection();
        }
    }
    printf("%d cases 00aed140_TEST PASS\n",trial);return 0;
}
