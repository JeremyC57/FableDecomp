#ifndef FABLE_TEST_LINK_SUBJECT
#include "0091b8d0.cpp"
#else
// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ?_M_create_node@?$list@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@IAEPAU?$_List_node@PAVCTCPerceiveThing@@@2@ABQAVCTCPerceiveThing@@@Z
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
class Probe: public std::list<T> { public: using std::list<T>::_M_create_node; };
int main() {
    Probe list; unsigned long tokens[9];
    for(unsigned i=0;i!=10;++i) {
        T p=i?reinterpret_cast<T>(tokens+i-1):0;
        std::_List_node<T>* node=list._M_create_node(p);
        assert(node && node->_M_data==p && list.begin()==list.end());
        free(node);
    }
    puts("0091b8d0_TEST PASS");
}
