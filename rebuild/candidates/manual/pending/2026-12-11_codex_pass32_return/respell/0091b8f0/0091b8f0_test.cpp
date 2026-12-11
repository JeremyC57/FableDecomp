#ifndef FABLE_TEST_LINK_SUBJECT
#include "0091b8f0.cpp"
#else
// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ??0?$_List_base@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@QAE@ABV?$allocator@PAVCTCPerceiveThing@@@1@@Z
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
typedef std::_List_base<T,A> Subject;
int main() {
    A allocator;
    for(unsigned repeat=0;repeat<64;++repeat) {
        unsigned long memory[3]={0xcafe1234,0x1234cafe,0x76543210};
        Subject* object=new (memory+1) Subject(allocator);
        unsigned long* head=reinterpret_cast<unsigned long*>(memory[1]);
        assert(memory[0]==0xcafe1234 && memory[2]==0x76543210);
        assert(head && head[0]==memory[1] && head[1]==memory[1]);
        object->~Subject();
    }
    puts("0091b8f0_TEST PASS");
}
