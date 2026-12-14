#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMessageEventManager.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
namespace std {
typedef const CMessageEvent* EventPtr;
#ifdef FABLE_TEST_WITH_MESSAGES
template<> _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value);
#endif
#ifdef FABLE_TEST_WITH_MESSAGES
template<> list<EventPtr>::iterator list<EventPtr>::insert(iterator position, const EventPtr& value);
#endif
#ifdef FABLE_TEST_WITH_MESSAGES
template<> void list<EventPtr>::push_back(const EventPtr& value);
#endif
}
typedef std::list<const CMessageEvent*> List;
typedef std::_List_node<const CMessageEvent*> Node;

#ifndef FABLE_TEST_WITH_MESSAGES
inline bool CMessageEventFilter_IsOfType::operator()(const CMessageEvent& event) const
{
    return event.Type==Type;
}
#endif
int main()
{
#ifndef FABLE_TEST_WITH_MESSAGES
    bool (CMessageEventFilter_IsOfType::*filter)(const CMessageEvent&) const=&CMessageEventFilter_IsOfType::operator();
    if (!filter) return 9;
#endif
    struct Link { Link* next; Link* prev; };
    struct Slot { Link link; unsigned long value[sizeof(CMessageEvent)/4]; };
    struct Manager { void* world; Link* head; } image;
    Slot nodes[32];
    Link end;
    image.world=0;
    image.head=&end;
    for (unsigned i=0;i<8192;++i) {
        end.next=end.prev=&end;
        unsigned n=i%33;
        List list;
        const CMessageEvent* expect[33];
        unsigned count=0;
        if (i&1) { expect[count++]=0; list.push_back(0); }
        EMessageEventType wanted=static_cast<EMessageEventType>(i%11);
        for (unsigned j=0;j<n;++j) {
            Link* curr=&nodes[j].link;
            curr->next=&end;
            curr->prev=end.prev;
            end.prev->next=curr;
            end.prev=curr;
            CMessageEvent* ev=reinterpret_cast<CMessageEvent*>(nodes[j].value);
            ev->Type=static_cast<EMessageEventType>((j*j+i/3)%11);
            if (ev->Type==wanted) expect[count++]=ev;
        }
        const CMessageEventManager& manager=*reinterpret_cast<const CMessageEventManager*>(&image);
        long result=manager.FindAllMessages(CMessageEventFilter_IsOfType(wanted),list);
        if (result!=count || list.size()!=count) return 1;
        List::iterator cursor=list.begin();
        for (unsigned k=0;k<count;++k,++cursor)
            if (cursor==list.end() || *cursor!=expect[k]) return 2;
        if (cursor!=list.end()) return 3;
    }
    puts("00493eab_TEST PASS 8192 filters, append and preserve order");
    return 0;
}
