#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "stlport/fable_containers.h"
class CThing;
class CBaseObject;
struct ObjectBlock { CBaseObject* object; long count; };
class CBaseIntelligentPointer {
public:
    void* vtable;
    ObjectBlock* block;
    CBaseObject* GetPItem() const;
};
#ifndef FABLE_TEST_NATIVE_PANEL
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const { return block ? block->object : 0; }
#endif
class CTCFollowed {
public:
    void GetFollowers(std::vector<CThing*>& followers);
protected:
    void CullNullFollowers();
};
struct Node { Node* next; Node* prev; CBaseIntelligentPointer handle; };
static unsigned culls;
inline void CTCFollowed::CullNullFollowers()
{
    ++culls;
    Node* head = *reinterpret_cast<Node**>(reinterpret_cast<char*>(this)+0xc);
    for (Node* n = head->next; n != head; ) {
        Node* next = n->next;
        if (!n->handle.GetPItem()) {
            n->prev->next = next;
            next->prev = n->prev;
        }
        n = next;
    }
}
class CullCheck : public CTCFollowed { public: void Check() { CullNullFollowers(); } };
int main()
{
    unsigned long followed[0x40/4] = {0}, objects[8] = {0};
    Node nodes[9] = {0};
    ObjectBlock blocks[8] = {0};
    struct Output { CThing** first; CThing** last; CThing** limit; };
    Node empty = {0};
    empty.next = empty.prev = &empty;
    followed[0xc/4] = reinterpret_cast<unsigned long>(&empty);
    reinterpret_cast<CullCheck*>(followed)->Check();
    assert(culls == 1);
    for (unsigned i = 0; i < 8192; ++i) {
        unsigned count = i%9, mask = (i/9)%256;
        Node* head = &nodes[8];
        head->next = head->prev = head;
        followed[0xc/4] = reinterpret_cast<unsigned long>(head);
        Output output = {0};
        CThing* prefix = reinterpret_cast<CThing*>(&objects[7]);
        const unsigned capacity = (i&2) ? 12 : (i&1);
        if (capacity) {
            output.first = static_cast<CThing**>(malloc(capacity*sizeof(CThing*)));
            assert(output.first);
            output.last = output.first;
            output.limit = output.first + capacity;
        }
        if (i&1) *output.last++ = prefix;
        for (unsigned j = 0; j < count; ++j) {
            nodes[j].next = head;
            nodes[j].prev = head->prev;
            head->prev->next = &nodes[j];
            head->prev = &nodes[j];
            blocks[j].object = reinterpret_cast<CBaseObject*>(&objects[(j+i)%8]);
            blocks[j].count = 1;
            nodes[j].handle.block = (mask & (1u<<j)) ? &blocks[j] : 0;
        }
        unsigned before = culls;
        reinterpret_cast<CTCFollowed*>(followed)->GetFollowers(reinterpret_cast<std::vector<CThing*>&>(output));
        assert(culls == before+1);
        unsigned k = 0;
        if (i&1) assert(output.first[k++] == prefix);
        for (unsigned j = 0; j < count; ++j) {
            if (mask & (1u<<j)) assert(output.first[k++] == reinterpret_cast<CThing*>(blocks[j].object));
            assert(blocks[j].count == 1);
        }
        assert((output.first ? output.last-output.first : 0) == k);
        free(output.first);
    }
    puts("006d5850_TEST PASS 8192 filtered follower lists, vector growth and append cases");
    return 0;
}
