#include <cstdio>
#include <cassert>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "0048514c.cpp"
#endif
namespace NUISystem { class CComponent; }
typedef NUISystem::CComponent* ComponentPtr;
extern "C" ComponentPtr* __fastcall fillRange(ComponentPtr*, unsigned, ComponentPtr const&);
#pragma comment(linker,"/alternatename:@fillRange@12=??$fill_n@PAPAVCComponent@NUISystem@@IPAV12@@std@@YIPAPAVCComponent@NUISystem@@PAPAV12@IABQAV12@@Z")

int main() {
    unsigned cases=0;
    int payload[18];
    for (unsigned length=0; length<=16; ++length)
        for (unsigned offset=0; offset+length<=16; ++offset)
            for (unsigned source=0; source<=17; ++source) {
                ComponentPtr values[18], original[18];
                for(unsigned i=0; i<18; ++i) {
                    payload[i]=int(i*17);
                    values[i]=original[i]=i==17 ? 0 : reinterpret_cast<ComponentPtr>(payload+i);
                }
                ComponentPtr* end=fillRange(values+offset,length,values[source]);
                assert(end==values+offset+length);
                for(unsigned j=0; j<18; ++j) {
                    ComponentPtr expected=(j>=offset && j<offset+length) ? original[source] : original[j];
                    assert(values[j]==expected && payload[j]==int(j*17));
                }
                ++cases;
            }
    std::printf("%u component range and alias cases\n0048514c_TEST PASS\n",cases);
}
