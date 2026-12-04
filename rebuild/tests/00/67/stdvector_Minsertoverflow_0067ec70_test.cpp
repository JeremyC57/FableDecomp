#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"
#include <stdio.h>
namespace std { template<> void vector<CDegradableInfo>::_M_insert_overflow(CDegradableInfo*,const CDegradableInfo&,const __false_type&,unsigned int,bool); }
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
class VectorProbe : public std::vector<CDegradableInfo> {
public:
    void call(unsigned pos,unsigned n,const CDegradableInfo& value) { _M_insert_overflow(begin()+pos,value,std::__false_type(),n,pos==size()); }
};
int main() {
    for(unsigned original=1;original<=9;++original)
      for(unsigned pos=0;pos<=original;++pos)
        for(unsigned count=1;count<=12;++count) {
            VectorProbe v;
            CDegradableInfo old[9];
            for(unsigned i=0;i<original;++i){set(old[i],i+1);v.push_back(old[i]);}
            const unsigned donor=original/2;
            v.call(pos,count,v[donor]);
            if(v.size()!=original+count)return 1;
            for(unsigned i=0;i<v.size();++i) {
                unsigned index=i<pos?i:(i-pos<count?donor:i-count);
                if(!same(v[i],old[index]))return 2;
            }
        }
    puts("0067ec70_TEST PASS");
    return 0;
}
