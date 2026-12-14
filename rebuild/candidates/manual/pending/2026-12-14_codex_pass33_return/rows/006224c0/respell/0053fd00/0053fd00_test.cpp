#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#define FABLE_RETAIL_CACTION_INLINE_CTOR
#include "engine/NUISystem_CAction.h"
#include <cassert>
#include <cstdio>
using namespace NUISystem;
static unsigned destroyed,destructionMask;
class ObservedParam : public CActionParam {
public:
    ObservedParam(unsigned bit,EActionParamType t):CActionParam(t),mask(bit){}
    virtual ~ObservedParam(){++destroyed;assert(!(destructionMask&mask));destructionMask|=mask;}
    unsigned mask;
};
int main(){
    for(unsigned s=0;s<8192;++s) {
        unsigned n=(s/7)%8,owned=0,count=0;ObservedParam* borrowed[8];unsigned retained=0;
        destroyed=0;destructionMask=0;
        {
            CAction action;
            for(unsigned i=0;i<n;++i){
                bool shared=(s&(1u<<i))!=0;unsigned bit=1u<<i;
                ObservedParam* p=new ObservedParam(bit,shared?UI_ACTION_PARAM_TYPE_COMPONENT:UI_ACTION_PARAM_TYPE_NONE);
                if(shared)borrowed[retained++]=p;else{owned|=bit;++count;}
                action.UIActionParams.push_back(p);
            }
            for(unsigned j=0;j<(s/47)%6;++j)action.ThingActionParams.push_back(j);
        }
        assert(destroyed==count && destructionMask==owned);
        for(unsigned i=0;i<retained;++i)delete borrowed[i];
        assert(destroyed==n && destructionMask==((1u<<n)-1));
    }
    puts("0053fd00_TEST PASS 8192 mixed action ownership and list lifetimes");
}
