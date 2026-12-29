// Links the row object: CAIStateGroup_MazeTutorialBattleRespondToLightning::FindHitEvent asks the event component (kind 0x42) for an event of type 0x1b after the last hit.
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

namespace NEntityEvents { class CIsEventOfTypeCreatedAfter { public: long Type, Frame; }; }
class CTCEntityEvents { public: template<class F> bool HasEvent(const F& filter) const; };
static int g_calls; static bool g_answer; static long g_type, g_frame; static const void* g_events;
template<class F> bool CTCEntityEvents::HasEvent(const F& filter) const { ++g_calls; g_type = filter.Type; g_frame = filter.Frame; g_events = this; return g_answer; }
template bool CTCEntityEvents::HasEvent<NEntityEvents::CIsEventOfTypeCreatedAfter>(const NEntityEvents::CIsEventOfTypeCreatedAfter&) const;
class CAIStateGroup_MazeTutorialBattleRespondToLightning { protected: bool FindHitEvent(); };
struct Run : CAIStateGroup_MazeTutorialBattleRespondToLightning { bool Go() { return FindHitEvent(); } };
#define CHECK(x) if (!(x)) { printf("00954c60_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component events, other; static Thing thing; thing.Init(0x42, &events, &other);
    unsigned long brain[8], group[10]; memset(brain, 0, sizeof brain); memset(group, 0, sizeof group);
    brain[6] = (unsigned long)&thing; group[1] = (unsigned long)brain; group[8] = 1234;
    Run* run = (Run*)group;
    g_answer = true; CHECK(run->Go() && g_calls == 1 && g_type == 0x1b && g_frame == 1234 && g_events == &events)
    g_answer = false; group[8] = 77; CHECK(!run->Go() && g_calls == 2 && g_frame == 77)
    thing.Past(&other); g_answer = true; CHECK(run->Go() && g_calls == 3 && g_events == &other)
    thing.Drop(0x42); CHECK(!run->Go() && g_calls == 3)
    printf("00954c60_TEST PASS\n");
    return 0;
}
