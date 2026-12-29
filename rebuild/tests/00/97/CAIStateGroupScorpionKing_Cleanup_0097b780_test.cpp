// Links the row object: CAIStateGroup_ScorpionKing::Cleanup: the fight is left; when the king is dead or without health its living traps go off.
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

class CThing; class CWorld;
class CThingCreatureBase { public: bool IsInMeleeAsAttacker() const; };
class CCombatManager { public: void DeregisterCombatant(CThingCreatureBase& creature); };
class CAIStateGroupBase { protected: CWorld& GetWorld() const; };
class CTCTrapBase { public: void ManualActivate(); };
class CAIStateGroup_ScorpionKing : public CAIStateGroupBase { public: virtual void Cleanup(); };
static int g_wrong, g_left, g_traps; static bool g_fights; static const void *g_group, *g_king; static unsigned long g_world[24]; static const void* g_fired[8];
bool CThingCreatureBase::IsInMeleeAsAttacker() const { if (this != g_king) ++g_wrong; return g_fights; }
void CCombatManager::DeregisterCombatant(CThingCreatureBase& creature) { ++g_left; if (this != (void*)0x01230000 || &creature != g_king) ++g_wrong; }
CWorld& CAIStateGroupBase::GetWorld() const { if (this != g_group) ++g_wrong; return *(CWorld*)g_world; }
void CTCTrapBase::ManualActivate() { if (g_traps < 8) g_fired[g_traps] = this; ++g_traps; }
#define CHECK(x) if (!(x)) { printf("0097b780_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static Thing king, things[4]; static Component traps[4]; Component other; unsigned long group[16], brain[8], pointers[10]; int i;
    memset(group, 0, sizeof group); group[1] = (unsigned long)brain; brain[6] = (unsigned long)&king; g_group = group; g_king = &king; g_world[19] = 0x01230000;
    for (i = 0; i < 4; ++i) { things[i].Init(0x7d, &traps[i], &other); pointers[2 * i] = 0; pointers[2 * i + 1] = (unsigned long)&things[i]; }
    group[7] = (unsigned long)pointers; group[8] = (unsigned long)(pointers + 8); float* health = (float*)&king.words[0xb4 / 4];
    #define RUN ((CAIStateGroup_ScorpionKing*)group)->CAIStateGroup_ScorpionKing::Cleanup()
    *health = 1.0f; RUN; CHECK(g_left == 0 && g_traps == 0)
    g_fights = true; RUN; CHECK(g_left == 1 && g_traps == 0)
    *health = 0.5f; things[1].Kill(); pointers[5] = 0; RUN;                    // the first and the last trap are left
    CHECK(g_left == 2 && g_traps == 2 && g_fired[0] == &traps[0] && g_fired[1] == &traps[3])
    *health = 50.0f; king.Kill(); things[3].Drop(0x7d); RUN;             // the last thing is no trap any more
    CHECK(g_left == 3 && g_traps == 3 && g_fired[2] == &traps[0])
    things[0].entries[1].kind = 0x7e; things[0].entries[3].kind = 0; things[0].entries[3].component = &traps[2]; RUN;
    CHECK(g_traps == 4 && g_fired[3] == &traps[2])                             // no entry of the kind: the end of the map is read
    brain[6] = 0; g_king = 0; g_fights = false; RUN; CHECK(g_traps == 5)       // no creature
    group[8] = group[7]; RUN; CHECK(g_traps == 5 && g_wrong == 0)
    printf("0097b780_TEST PASS\n");
    return 0;
}
