#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
class CThingGameObject {};
namespace std {template<class Iter,class Size,class T> Iter __fastcall fill_n(Iter,Size,const T&);}
int main() {
    CThingGameObject candidates[16];
    unsigned cases=0;
    for(unsigned start=0;start<17;++start)for(unsigned n=0;n<=31;++n)for(unsigned value=0;value<17;++value){
        CThingGameObject* slots[50];for(unsigned j=0;j<50;++j)slots[j]=&candidates[j%16];
        CThingGameObject* selected=value==16?0:&candidates[value];
        if(std::fill_n(slots+start,n,selected)!=slots+start+n)return 1;
        for(unsigned j=0;j<50;++j)if(slots[j]!=(j>=start && j<start+n?selected:&candidates[j%16]))return 2;
        ++cases;
    }
    std::printf("00788c87_TEST PASS %u typed pointer fills\n",cases);return 0;
}
