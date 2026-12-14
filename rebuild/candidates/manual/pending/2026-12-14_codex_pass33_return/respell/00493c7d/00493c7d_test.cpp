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
template _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value);
#endif
#ifdef FABLE_TEST_WITH_MESSAGES
template<> _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value);
#endif
template<> list<EventPtr>::iterator list<EventPtr>::insert(iterator position, const EventPtr& value);
}
typedef std::list<const CMessageEvent*> List;
typedef std::_List_node<const CMessageEvent*> Node;

int main()
{
    long values[32];
    for (unsigned i=0;i<8192;++i) {
        List list;
        const CMessageEvent* expect[32];
        const unsigned count=i%32;
        for (unsigned j=0;j<count;++j) {
            unsigned at=(i*17+j*7)%(j+1);
            List::iterator cursor=list.begin();
            for (unsigned k=0;k<at;++k) ++cursor;
            const CMessageEvent* value=reinterpret_cast<const CMessageEvent*>(values+j);
            List::iterator added=list.insert(cursor,value);
            if (*added!=value || ++added!=cursor) return 1;
            for (int k2=j;k2>(int)at;--k2) expect[k2]=expect[k2-1];
            expect[at]=value;
        }
        if (list.size()!=count) return 2;
        List::iterator cur=list.begin();
        for (unsigned k3=0;k3<count;++k3,++cur)
            if (cur==list.end() || *cur!=expect[k3]) return 3;
        if (cur!=list.end()) return 4;
    }
    puts("00493c7d_TEST PASS 8192 insertion sequences");
    return 0;
}
