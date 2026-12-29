// Links the row object: CTCTavernBar::FreeSlot hands the index to the action points component (kind 0x2e) of its thing.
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

class CTCUserActionPointBase { public: void SetActionPointAsFree(long index); };
class CTCTavernBar { public: void FreeSlot(long index); };
static int g_calls; static long g_index; static const void* g_points;
void CTCUserActionPointBase::SetActionPointAsFree(long index) { ++g_calls; g_index = index; g_points = this; }
#define CHECK(x) if (!(x)) { printf("007ba4f0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component points, other; static Thing thing; thing.Init(0x2e, &points, &other);
    unsigned long bar[8]; memset(bar, 0, sizeof bar); bar[1] = (unsigned long)&thing;
    ((CTCTavernBar*)bar)->FreeSlot(5);
    CHECK(g_calls == 1 && g_index == 5 && g_points == &points)
    ((CTCTavernBar*)bar)->FreeSlot(-1);
    CHECK(g_calls == 2 && g_index == -1 && g_points == &points)
    thing.entries[1].kind = 0x2f;                                              // no entry of the kind: the end of the map is read
    thing.entries[3].kind = 0; thing.entries[3].component = &other;
    ((CTCTavernBar*)bar)->FreeSlot(7);
    CHECK(g_calls == 3 && g_index == 7 && g_points == &other)
    printf("007ba4f0_TEST PASS\n");
    return 0;
}
