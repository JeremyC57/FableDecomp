#ifndef FABLE_TEST_LINK_SUBJECT
#include "0091b9c0.cpp"
#else
// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ?push_back@?$list@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@QAEXABQAVCTCPerceiveThing@@@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

class CTCPerceiveThing;
typedef CTCPerceiveThing* T;
typedef std::allocator<T> A;
#endif
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef std::list<T> List;
int main() {
    unsigned long tokens[13];
    for(unsigned n=0;n<=12;++n) for(unsigned at=0;at<=n;++at) {
        List list;for(unsigned i=0;i<n;++i) list.push_back(reinterpret_cast<T>(tokens+i));
        List::iterator iter=list.begin();for(i=0;i<at;++i) ++iter;
        T added=(at%2)?reinterpret_cast<T>(tokens+12):0;
        list.push_back(added);
        unsigned addedAt=n;
        iter=list.begin();for(i=0;i<=n;++i,++iter) {
            assert(iter!=list.end());
            assert(*iter==(i==addedAt?added:reinterpret_cast<T>(tokens+(i<addedAt?i:i-1))));
        }
        assert(iter==list.end());
    }
    puts("0091b9c0_TEST PASS");
}
