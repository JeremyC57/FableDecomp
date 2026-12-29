// Links the row object: CTCEntityEvents::HasEvent with the filter type and frame: the newest event first, the frame must be later.
#include <stdio.h>
#include <string.h>
class CTCEntityEvents;
struct Event { virtual long s0() { return 0; } virtual long GetType() { ++asked; return type; } long frame; long type; int asked; };
struct Node { Node *next, *prev; Event* event; void* block; };

namespace NEntityEvents { class CIsEventOfTypeCreatedAfter { public: long Type, WorldFrame; }; }
class CTCEntityEvents { public: template<class F> bool HasEvent(const F& filter) const; };
static bool Has(const CTCEntityEvents* list, long type, long frame) { NEntityEvents::CIsEventOfTypeCreatedAfter filter; filter.Type = type; filter.WorldFrame = frame; return list->HasEvent(filter); }
#define CHECK(x) if (!(x)) { printf("00956650_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Event events[4]; Node head, nodes[4]; int i; unsigned long component[4];
    static const long types[4] = { 7, 8, 7, 9 }, frames[4] = { 10, 20, 30, 40 };
    for (i = 0; i < 4; ++i) { events[i].type = types[i]; events[i].frame = frames[i]; events[i].asked = 0; nodes[i].event = &events[i]; nodes[i].block = 0;
        nodes[i].next = i < 3 ? &nodes[i + 1] : &head; nodes[i].prev = i ? &nodes[i - 1] : &head; }
    head.next = nodes; head.prev = nodes + 3; component[3] = (unsigned long)&head; const CTCEntityEvents* list = (const CTCEntityEvents*)component;

    CHECK(Has(list, 9, 39) && events[3].asked == 1 && events[2].asked == 0 && events[0].asked == 0)      // the newest first
    CHECK(!Has(list, 9, 40) && events[3].asked == 2 && events[0].asked == 1)
    CHECK(Has(list, 7, 29) && events[1].asked == 1 && events[0].asked == 1)
    CHECK(Has(list, 7, 9) && !Has(list, 7, 30) && Has(list, 8, 0) && !Has(list, 8, 20) && !Has(list, 5, -1))
    nodes[0].next = &head; nodes[0].prev = &head; head.next = head.prev = &nodes[0];
    CHECK(Has(list, 7, 9) && !Has(list, 7, 10) && !Has(list, 9, 0))
    head.next = head.prev = &head;
    CHECK(!Has(list, 7, 0))
    printf("00956650_TEST PASS\n");
    return 0;
}
