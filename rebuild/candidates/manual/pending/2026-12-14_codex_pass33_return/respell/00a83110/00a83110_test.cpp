#define FABLE_RETAIL_NAV_REGION_COPY_DECL_PASS33
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"
#include <stdio.h>
#include <assert.h>
#include <new>
struct Links { Links* next; Links* prev; };
struct RawRegion { unsigned long id; Links* connections; long search; };
static void checkCopy(int length) {
    struct Count { unsigned long refs; void* destructor; void* data; };
    struct ConnectionEntry { Links links; void* data; Count* counter; };
    Count counts[3];
    RawRegion source, output;
    Links head;
    head.next=head.prev=&head; source.id=0xfedc29ab; source.search=-41;source.connections=&head;
    ConnectionEntry inputs[6];
    for(int j=0;j<3;++j) {counts[j].refs=1;counts[j].data=&counts[j];counts[j].destructor=0;}
    for(int i=0;i<length;++i) {
        ConnectionEntry& e=inputs[i];e.data=&counts[i%3];e.counter=&counts[i%3];
        e.links.prev=head.prev;e.links.next=&head;head.prev->next=&e.links;head.prev=&e.links;
    }
    CNavRegion* copy=new (&output) CNavRegion(*reinterpret_cast<const CNavRegion*>(&source));
    assert(static_cast<void*>(copy)==&output);
    assert(output.id==source.id && output.search==source.search && output.connections!=source.connections);
    Links* cur=output.connections->next;
    for(int i=0;i<length;++i) {
        ConnectionEntry* e=(ConnectionEntry*)cur;
        assert(cur!=&inputs[i].links && cur!=output.connections && e->data==inputs[i].data && e->counter==inputs[i].counter);
        assert(cur->next->prev==cur);cur=cur->next;
    }
    assert(cur==output.connections);
    for(int j=0;j<3;++j) assert(counts[j].refs==1+(length+2-j)/3);
    copy->Connections.clear();
    assert(output.connections->next==output.connections && output.connections->prev==output.connections);
    for(int j=0;j<3;++j) assert(counts[j].refs==1);
    copy->~CNavRegion();
}


int main()
{
    for (int i=0;i<8190;++i) checkCopy(i%7);
    puts("00a83110_TEST PASS (8190 counted connection copies)");
    return 0;
}
