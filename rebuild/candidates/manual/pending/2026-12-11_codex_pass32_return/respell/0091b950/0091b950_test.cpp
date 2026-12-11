#ifndef FABLE_TEST_LINK_SUBJECT
#include "0091b950.cpp"
#else
// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ?insert@?$list@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@QAE?AU?$_List_iterator@PAVCTCPerceiveThing@@U?$_Nonconst_traits@PAVCTCPerceiveThing@@@std@@@2@U32@ABQAVCTCPerceiveThing@@@Z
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
        List::iterator inserted=list.insert(iter,added); assert(*inserted==added);
        unsigned addedAt=at;
        iter=list.begin();for(i=0;i<=n;++i,++iter) {
            assert(iter!=list.end());
            assert(*iter==(i==addedAt?added:reinterpret_cast<T>(tokens+(i<addedAt?i:i-1))));
        }
        assert(iter==list.end());
    }
    puts("0091b950_TEST PASS");
}
