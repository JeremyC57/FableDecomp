#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"


#include <stdio.h>
namespace std {
template<> CDegradableInfo* FABLE_FASTCALL __copy_backward(CDegradableInfo*,CDegradableInfo*,CDegradableInfo*,const random_access_iterator_tag&,int*);
}
CDegradableInfo::CDegradableInfo() {}
static void set(CDegradableInfo& v,unsigned i) {
    v.HealthPercentage=(float)i/4;
    v.EngineGraphic.BankIndex=i+17;
    v.EngineGraphic.AnimStep=-(float)i/2;
    v.EngineGraphic.RenderSizeX=(float)i*3;
    v.EngineGraphic.AdditiveAlpha=bool(i&2);
    v.EngineGraphic.Type=(unsigned char)i;
    v.SmashParticleEmitter=long(9*i)-87;
    v.BlocksNavigation=bool(i&1);
}
static bool same(const CDegradableInfo& a,const CDegradableInfo& b) {
    return a.HealthPercentage==b.HealthPercentage && a.EngineGraphic.BankIndex==b.EngineGraphic.BankIndex &&
        a.EngineGraphic.AnimStep==b.EngineGraphic.AnimStep && a.EngineGraphic.RenderSizeX==b.EngineGraphic.RenderSizeX &&
        a.EngineGraphic.AdditiveAlpha==b.EngineGraphic.AdditiveAlpha && a.EngineGraphic.Type==b.EngineGraphic.Type &&
        a.SmashParticleEmitter==b.SmashParticleEmitter && a.BlocksNavigation==b.BlocksNavigation;
}
int main() {
    CDegradableInfo items[16],destination[18],sentinel;
    set(sentinel,156);
    for(unsigned i=0;i<16;++i)set(items[i],i+1);
    for(unsigned n=0;n<=16;++n) {
        for (unsigned j=0;j<18;++j)destination[j]=sentinel;
        if(std::__copy_backward(items,items+n,destination+n+1,std::random_access_iterator_tag(),static_cast<int*>(0))!=destination+1)return 1;
        if(!same(destination[0],sentinel)||!same(destination[n+1],sentinel))return 2;
        for(unsigned j=0;j<n;++j)if(!same(destination[j+1],items[j]))return 3;
    }
    puts("0067e5f0_TEST PASS");
    return 0;
}
