#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include "rebuild_abi.h"
namespace NUISystem {class CComponent {public: unsigned value;};}
namespace std {template<class I,class N,class T>I FABLE_FASTCALL fill_n(I,N,const T&);}
int main() {
    NUISystem::CComponent values[8];
    for(unsigned sample=0;sample<8192;++sample) {
        NUISystem::CComponent* slots[36];NUISystem::CComponent* old[36];
        for(unsigned i=0;i<36;++i)slots[i]=old[i]=values+(sample+i)%8;
        unsigned count=(sample>>1)%32;unsigned start=sample%4;
        NUISystem::CComponent* outside=sample&1 ? values+((sample>>5)%8) : 0;
        NUISystem::CComponent* const& source=(sample&8) ? slots[(sample>>4)%36] : outside;
        NUISystem::CComponent* expected=source;
        assert(std::fill_n(slots+start,count,source)==slots+start+count);
        for(unsigned i=0;i<36;++i)assert(slots[i]==(i>=start && i<start+count?expected:old[i]));
    }
    puts("0048514c_TEST PASS 8192 component pointer fills and bounds");
}
