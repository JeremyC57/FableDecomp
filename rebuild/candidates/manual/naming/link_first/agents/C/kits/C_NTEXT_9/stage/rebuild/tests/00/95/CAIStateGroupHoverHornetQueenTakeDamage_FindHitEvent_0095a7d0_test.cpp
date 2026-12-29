// Links the row object: CAIStateGroup_HoverHornetQueenTakeDamage::FindHitEvent asks the event component (kind 0x42) first for a shot, then for a melee hit, both from two frames after the last hit.
#include <stdio.h>
#include <string.h>
struct Component { unsigned long words[8]; };
struct Entry { long kind; void* component; };
struct Thing {                                            // flags of the components at +0x20, their sorted map at +0x44
    unsigned long words[128]; Entry entries[4];
    void Init(long kind, void* component, void* other)
    {
        memset(this, 0, sizeof *this);
        entries[0].kind = kind - 1; entries[0].component = other; entries[1].kind = kind; entries[1].component = component; entries[2].kind = kind + 1; entries[2].component = other;
        words[17] = (unsigned long)entries; words[18] = (unsigned long)(entries + 3); words[19] = (unsigned long)(entries + 4);
        words[8 + (kind >> 5)] |= 1UL << (kind & 31); ((unsigned char*)words)[0x91] = 0xFE;           // alive: bit 0 is clear
    }
    void Drop(long kind) { words[8 + (kind >> 5)] = ~(1UL << (kind & 31)); }    // every component of the word but this one
    void Past(void* component) { entries[1].kind += 2; entries[2].kind += 2; entries[3].kind = 0; entries[3].component = component; }     // no entry of the kind: the end of the map is read
    void Kill() { ((unsigned char*)words)[0x91] |= 1; }
};

template<class A, class B> class CFilter_Bind2 { public: const A* F1; const B* F2; };
namespace NEntityEvents { class CEventHitBy; class CIsHitEventHitByShot {}; class CIsHitEventHitByMelee {}; class CIsEventCreatedAfter { public: long Frame; }; }
using namespace NEntityEvents;
static int g_shots, g_melees, g_bad; static bool g_shot, g_melee; static long g_frame; static const void* g_events;
static void Count(const CIsHitEventHitByShot*) { ++g_shots; }
static void Count(const CIsHitEventHitByMelee*) { ++g_melees; }
static bool Answer(const CIsHitEventHitByShot*) { return g_shot; }
static bool Answer(const CIsHitEventHitByMelee*) { return g_melee; }
class CTCEntityEvents { public: template<class E, class F> bool GetEvent(E** event, const F& filter) const; };
template<class E, class F> bool CTCEntityEvents::GetEvent(E** event, const F& filter) const
{
    Count(filter.F1); g_frame = filter.F2->Frame; g_events = this; if (!event || !filter.F1) ++g_bad;
    *event = 0; return Answer(filter.F1);
}
template bool CTCEntityEvents::GetEvent(const CEventHitBy**, const CFilter_Bind2<CIsHitEventHitByShot, CIsEventCreatedAfter>&) const;
template bool CTCEntityEvents::GetEvent(const CEventHitBy**, const CFilter_Bind2<CIsHitEventHitByMelee, CIsEventCreatedAfter>&) const;
class CAIStateGroup_HoverHornetQueenTakeDamage { public: bool FindHitEvent(); };
#define CHECK(x) if (!(x)) { printf("0095a7d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component events, other; static Thing thing; thing.Init(0x42, &events, &other);
    unsigned long brain[8], group[12]; memset(brain, 0, sizeof brain); memset(group, 0, sizeof group);
    brain[6] = (unsigned long)&thing; group[1] = (unsigned long)brain; group[9] = 500; ((unsigned char*)group)[0x1c] = 9; ((unsigned char*)group)[0x1d] = 9; ((unsigned char*)group)[0x1e] = 9;
    unsigned char& range = ((unsigned char*)group)[0x1d];
    CAIStateGroup_HoverHornetQueenTakeDamage* self = (CAIStateGroup_HoverHornetQueenTakeDamage*)group;
    CHECK(!self->FindHitEvent() && range == 0 && g_shots == 1 && g_melees == 1 && g_frame == 502 && g_events == &events)
    g_shot = true; group[9] = 600; CHECK(self->FindHitEvent() && range == 1 && g_shots == 2 && g_melees == 1 && g_frame == 602)
    g_shot = false; g_melee = true; group[9] = 700; CHECK(self->FindHitEvent() && range == 0 && g_shots == 3 && g_melees == 2 && g_frame == 702)
    thing.Past(&other); CHECK(self->FindHitEvent() && g_events == &other && g_shots == 4 && g_melees == 3)
    thing.Drop(0x42); range = 1; CHECK(!self->FindHitEvent() && range == 0 && g_shots == 4 && g_melees == 3)
    CHECK(g_bad == 0 && ((unsigned char*)group)[0x1c] == 9 && ((unsigned char*)group)[0x1e] == 9)
    printf("0095a7d0_TEST PASS\n");
    return 0;
}
