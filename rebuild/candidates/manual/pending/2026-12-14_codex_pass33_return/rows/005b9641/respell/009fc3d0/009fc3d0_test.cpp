#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
class CResourceList;
class CResource {
public:
    void* table;
    unsigned refs;
    CResourceList* list;
    CResource* prev;
    CResource* next;
    unsigned size;
    unsigned frame;
};
class CResourceList {
public:
    void* table;
    CResource head;
    unsigned count, total, limit, frame, stats, delay, unloaded;
};
class CResourceBank {
public:
    void* table;
    CResourceList live, loading;
    void AddToLoadingQueue(CResource&);
};
int main()
{
    assert(sizeof(CResourceBank)==0x7c && sizeof(CResource)==0x1c);
    for (unsigned sample=0; sample<8192; ++sample) {
        CResourceBank bank = {0};
        CResource resources[8] = {0};
        CResourceList& queue = bank.loading;
        queue.head.prev = queue.head.next = &queue.head;
        queue.limit = sample + 731;
        bank.live.total = sample + 17;
        unsigned bytes = 0;
        for (unsigned n=0; n<=sample%8; ++n) {
            CResource& item = resources[n];
            item.refs = n+1;
            item.size = (sample*n+sample) % 731;
            bytes += item.size;
            queue.frame = sample+n;
            bank.AddToLoadingQueue(item);
            assert(item.refs==n+1 && item.list==&queue && item.frame==sample+n);
            assert(item.prev==(n ? &resources[n-1] : &queue.head) && item.next==&queue.head);
            assert(item.prev->next==&item && queue.head.prev==&item);
            assert(queue.head.next==resources && queue.count==n+1 && queue.total==bytes);
            assert(queue.limit==sample+731 && bank.live.total==sample+17 && bank.live.count==0);
        }
    }
    puts("009fc3d0_TEST PASS 8192 empty and populated loading queues");
    return 0;
}
