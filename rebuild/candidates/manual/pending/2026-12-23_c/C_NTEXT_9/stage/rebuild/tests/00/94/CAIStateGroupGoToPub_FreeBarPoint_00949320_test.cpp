// Links the row object: CAIStateGroup_GoToPub::FreeBarPoint gives the bar point back to the bar (component kind 0xb9) and forgets its index.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void* table; CBaseObject* Item; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }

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

class CTCTavernBar { public: void FreeSlot(long index); };
class CAIStateGroup_GoToPub { public: void Run() { FreeBarPoint(); } protected: void FreeBarPoint(); };
static int g_calls; static long g_index; static const void* g_bar;
void CTCTavernBar::FreeSlot(long index) { ++g_calls; g_index = index; g_bar = this; }
#define CHECK(x) if (!(x)) { printf("00949320_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component bar, other; static Thing thing; thing.Init(0xb9, &bar, &other);
    unsigned long group[32], before[32]; for (int i = 0; i < 32; ++i) before[i] = group[i] = 0x100 + i;
    before[8] = group[8] = (unsigned long)&thing; group[29] = 6; before[29] = 0xFFFFFFFF;
    ((CAIStateGroup_GoToPub*)group)->Run();
    CHECK(g_calls == 1 && g_index == 6 && g_bar == &bar && memcmp(group, before, sizeof group) == 0)
    thing.entries[1].kind = 0xba; thing.entries[3].kind = 0; thing.entries[3].component = &other;
    ((CAIStateGroup_GoToPub*)group)->Run();                                    // no entry of the kind: the end of the map is read
    CHECK(g_calls == 2 && g_index == -1 && g_bar == &other)
    printf("00949320_TEST PASS\n");
    return 0;
}
