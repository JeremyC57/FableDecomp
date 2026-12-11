#ifndef FABLE_TEST_LINK_SUBJECT
#include "0091b860.cpp"
#else
// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ?clear@?$_List_base@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@QAEXXZ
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
typedef std::_List_base<T,A> Base;
typedef std::list<T> List;
struct Node { Node *Next,*Previous; T Item; };
static Node nodes[17];
static bool testing;
static unsigned count,freed;
extern "C" void __cdecl free(void* p) {
    if(!testing) return;
    assert(freed<=count);
    if(freed<count) assert(p==nodes+freed+1);
    else assert(p==nodes && nodes[0].Next==nodes && nodes[0].Previous==nodes);
    ++freed;
}
int main() {
    for(count=0;count<=16;++count) {
        for(unsigned i=0;i<=count;++i) {
            nodes[i].Next=nodes+(i+1)%(count+1); nodes[i].Previous=nodes+(i+count)%(count+1); nodes[i].Item=0;
        }
        Node* head=nodes;freed=0;testing=true;
        reinterpret_cast<Base*>(&head)->clear();
        testing=false;assert(head==nodes && !head->Item);
        assert(nodes[0].Next==nodes && nodes[0].Previous==nodes);
        assert(freed==count);
    }
    puts("0091b860_TEST PASS");
}
