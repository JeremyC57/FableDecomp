// Behaviour test for CThingCreatureBase::HasQueuedActions() const (0x00661F20; agent BEH35 respell of the stand-in IsActionPointFree): true when
// the queued-action list at +0x108 (STLport list: the head node pointer) has a node after its head.
#include <cstdio>
struct SNode { SNode* next; SNode* prev; void* value; };
class CThingCreatureBase { public:
    unsigned char PadTo108[0x108]; SNode* PQueuedActions;
    bool HasQueuedActions() const { return PQueuedActions->next != PQueuedActions; } };
int main()
{
    SNode head, a; head.next = &head; head.prev = &head;
    static CThingCreatureBase c; c.PQueuedActions = &head;
    if (c.HasQueuedActions()) { std::printf("00661f20_TEST FAIL\n"); return 1; }
    head.next = &a; a.next = &head; a.prev = &head; head.prev = &a;
    if (!c.HasQueuedActions()) { std::printf("00661f20_TEST FAIL\n"); return 1; }
    std::printf("00661f20_TEST PASS\n");
    return 0;
}
