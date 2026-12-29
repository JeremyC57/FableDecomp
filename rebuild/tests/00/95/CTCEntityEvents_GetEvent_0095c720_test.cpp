// Links the row object: CTCEntityEvents::GetEvent of the newest hit by a melee strike after a frame; the event it looks at is held meanwhile.
#include <stdio.h>
#include <string.h>
class CTCEntityEvents;
struct Event { virtual long s0() { return 0; } virtual long GetType() { ++asked; return type; } long frame; long type; int asked; };
struct Node { Node *next, *prev; Event* event; void* block; };

namespace NEntityEvents { class CEventHitBase; class CEventHitBy; class CIsEventCreatedAfter { public: long WorldFrame; };
class CIsHitEventHitByMelee { public: bool operator()(const CEventHitBase* event) const; }; }
template<class A, class B> class CFilter_Bind2 { public: const A* First; const B* Second; };
typedef CFilter_Bind2<NEntityEvents::CIsHitEventHitByMelee, NEntityEvents::CIsEventCreatedAfter> TFilter;
class CTCEntityEvents { public: template<class E, class F> bool GetEvent(E** out, const F& filter) const; };
struct Block { long refs; void (__fastcall* destroy)(void* object); void* object; };
static int g_hits, g_wrong, g_destroyed, g_deleted; static bool g_yes = true; static const void *g_filter, *g_deletedBlock; static Block* g_watch; static long g_held;
bool NEntityEvents::CIsHitEventHitByMelee::operator()(const CEventHitBase* event) const { ++g_hits; if (this != g_filter || ((Event*)event)->type != 1) ++g_wrong; if (g_watch) g_held = g_watch->refs; return g_yes; }
static void __fastcall DestroyEvent(void* object) { ++g_destroyed; if (object != (void*)0x01230000) ++g_wrong; }
void operator delete(void* pointer) { ++g_deleted; g_deletedBlock = pointer; }
static Event* Get(const CTCEntityEvents* list, long frame)
{
    NEntityEvents::CIsHitEventHitByMelee kind; NEntityEvents::CIsEventCreatedAfter after; after.WorldFrame = frame; TFilter filter; filter.First = &kind; filter.Second = &after; g_filter = &kind;
    const NEntityEvents::CEventHitBy* out = (const NEntityEvents::CEventHitBy*)0x77;
    bool found = list->GetEvent<const NEntityEvents::CEventHitBy, TFilter>(&out, filter);
    if (found != (out != (const void*)0x77)) ++g_wrong;
    return found ? (Event*)out : 0;
}
#define CHECK(x) if (!(x)) { printf("0095c720_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Event events[4]; Node head, nodes[4]; int i; unsigned long component[4];
    static const long types[4] = { 1, 1, 2, 1 }, frames[4] = { 10, 20, 30, 40 };
    for (i = 0; i < 4; ++i) { events[i].type = types[i]; events[i].frame = frames[i]; events[i].asked = 0; nodes[i].event = &events[i]; nodes[i].block = 0;
        nodes[i].next = i < 3 ? &nodes[i + 1] : &head; nodes[i].prev = i ? &nodes[i - 1] : &head; }
    head.next = nodes; head.prev = nodes + 3; component[3] = (unsigned long)&head; const CTCEntityEvents* list = (const CTCEntityEvents*)component;

    Block blocks[4]; for (i = 0; i < 4; ++i) { blocks[i].refs = 1; blocks[i].destroy = DestroyEvent; blocks[i].object = (void*)0x01230000; nodes[i].block = &blocks[i]; }
    CHECK(Get(list, 39) == &events[3] && g_hits == 1 && events[2].asked == 0)  // the newest first
    CHECK(Get(list, 40) == 0 && g_hits == 4 && events[2].asked == 1 && events[0].asked == 1)
    events[3].type = 3;
    g_watch = &blocks[1]; CHECK(Get(list, 19) == &events[1] && g_held == 2)    // one more holder while it is asked
    CHECK(Get(list, 20) == 0)
    g_yes = false; CHECK(Get(list, 0) == 0)
    for (i = 0; i < 4; ++i) CHECK(blocks[i].refs == 1)
    CHECK(g_deleted == 0 && g_destroyed == 0)
    blocks[2].refs = 0; Get(list, 0);                                          // the holder of the loop is the last one: event and block go
    CHECK(g_destroyed == 1 && g_deleted == 1 && g_deletedBlock == &blocks[2])
    g_yes = true; blocks[1].refs = 0; blocks[2].refs = 1; CHECK(Get(list, 0) == &events[1] && g_destroyed == 2 && g_deleted == 2 && g_deletedBlock == &blocks[1])
    nodes[1].block = 0; CHECK(Get(list, 0) == &events[1] && g_deleted == 2 && g_wrong == 0)
    head.next = head.prev = &head; CHECK(Get(list, 0) == 0 && g_wrong == 0)
    printf("0095c720_TEST PASS\n");
    return 0;
}
