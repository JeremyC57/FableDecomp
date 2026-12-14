#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMessageEventManager.h"
namespace std {
typedef const CMessageEvent* EventPtr;
template<> _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value);
}
typedef std::list<const CMessageEvent*> List;
typedef std::_List_node<const CMessageEvent*> Node;

struct Access : List {
    Node* make(const CMessageEvent* e) { return _M_create_node(e); }
};
int main()
{
    Access list;
    long values[128];
    for (unsigned i=0;i<8192;++i) {
        const CMessageEvent* e=i%7?reinterpret_cast<const CMessageEvent*>(&values[i%128]):0;
        Node* n=list.make(e);
        if (!n || n->_M_data!=e || !list.empty()) return 1;
        free(n);
    }
    puts("00493a40_TEST PASS 8192 copied message pointers");
    return 0;
}
