#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace std {template<class T>class allocator;template<class T,class A=allocator<T> >class list{public:void* head;};}
class CMessageEvent{public:char bytes[0x58];};
class CMessageEventFilter_IsOfType{public:long type;bool operator()(const CMessageEvent&)const;};
class CMessageEventFilter_OccuredBetween{public:long lo,hi;bool operator()(const CMessageEvent&)const;};
#ifndef FABLE_TEST_WITH_MESSAGE_FILTERS
inline bool CMessageEventFilter_IsOfType::operator()(const CMessageEvent& e)const{return *reinterpret_cast<const long*>(e.bytes+8)==type;}
inline bool CMessageEventFilter_OccuredBetween::operator()(const CMessageEvent& e)const{long time=*reinterpret_cast<const long*>(e.bytes+0x34);return lo<time&&time<=hi;}
#endif
template<class A,class B>class CFilter_Bind2{public:const A& first;const B& second;CFilter_Bind2(const A& a,const B& b):first(a),second(b){}};
class CMessageEventManager{public:void* world,*messages;template<class F>const long FindAllMessages(const F&,std::list<const CMessageEvent*>&)const;};
struct EventNode{EventNode *next,*prev;CMessageEvent event;};
struct ResultNode{ResultNode *next,*prev;const CMessageEvent* event;};
int main(){
    EventNode events[15];CMessageEventManager manager;manager.world=0;manager.messages=events;
    CMessageEventFilter_IsOfType type;CMessageEventFilter_OccuredBetween window;CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_OccuredBetween> filter(type,window);
    unsigned cases=0,matches=0;
    for(unsigned seed=0;seed<16384;++seed){unsigned count=seed%15;type.type=(seed>>1)%4;window.lo=(seed>>4)%15;window.hi=window.lo+(seed>>6)%6;
        ResultNode head,old;head.next=head.prev=&head;old.event=0;
        if(seed&1){head.next=head.prev=&old;old.next=old.prev=&head;}
        std::list<const CMessageEvent*> output;output.head=&head;const CMessageEvent* expected[15];unsigned n=0;
        for(unsigned i=0;i<=count;++i){
            events[i].next=events+(i==count?0:i+1);events[i].prev=events+(i?i-1:count);
            long kind=(i+(seed>>2))%4,time=(i*7+(seed>>3))%19;
            memcpy(events[i].event.bytes+8,&kind,4);memcpy(events[i].event.bytes+0x34,&time,4);
            if(i&&kind==type.type&&window.lo<time&&time<=window.hi)expected[n++]=&events[i].event;
        }
        const CMessageEvent& first=events[0].event;
        assert(type(first)==(*reinterpret_cast<const long*>(first.bytes+8)==type.type));
        long stamp=*reinterpret_cast<const long*>(first.bytes+0x34);assert(window(first)==(window.lo<stamp&&stamp<=window.hi));
        assert(manager.FindAllMessages(filter,output)==long(n+(seed&1)));ResultNode* prev=&head;
        if(seed&1){assert(head.next==&old);prev=&old;}
        ResultNode* node=prev->next;
        for(unsigned i=0;i<n;++i){assert(node!=&head&&node->prev==prev&&node->event==expected[i]);prev=node;node=node->next;}
        assert(node==&head&&head.prev==prev);node=(seed&1)?old.next:head.next;
        while(node!=&head){ResultNode* next=node->next;free(node);node=next;}
        matches+=n;++cases;
    }
    printf("006178f0_TEST PASS %u message scans, %u accepted events\n",cases,matches);return 0;
}
