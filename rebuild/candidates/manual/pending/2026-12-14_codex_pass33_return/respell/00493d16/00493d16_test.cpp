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
#ifndef FABLE_TEST_WITH_MESSAGES
template list<EventPtr>::iterator list<EventPtr>::insert(iterator position, const EventPtr& value);
#endif
#ifdef FABLE_TEST_WITH_MESSAGES
template<> _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value);
#endif
#ifdef FABLE_TEST_WITH_MESSAGES
template<> list<EventPtr>::iterator list<EventPtr>::insert(iterator position, const EventPtr& value);
#endif
template<> void list<EventPtr>::push_back(const EventPtr& value);
}
typedef std::list<const CMessageEvent*> List;
typedef std::_List_node<const CMessageEvent*> Node;

int main()
{
    long values[32];
    for (unsigned i=0;i<8192;++i) {
        List list;
        unsigned count=i%33;
        for (unsigned j=0;j<count;++j) {
            const CMessageEvent* value=j%5?reinterpret_cast<const CMessageEvent*>(values+j):0;
            list.push_back(value);
            if (list.size()!=j+1) return 1;
        }
        List::iterator cur=list.begin();
        for (unsigned k=0;k<count;++k,++cur) {
            const CMessageEvent* value=k%5?reinterpret_cast<const CMessageEvent*>(values+k):0;
            if (cur==list.end() || *cur!=value) return 2;
        }
        if (cur!=list.end()) return 3;
    }
    puts("00493d16_TEST PASS 8192 append sequences");
    return 0;
}
