// Links the row object: CAIStateGroup_DeedReactionRoot::IsStillValid: the thing must live, be the source of a virtual deed, and no pending deed of a more urgent reaction may wait.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void* table; CBaseObject* Item; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }

struct Component { unsigned long words[8]; };
struct Entry { long kind; void* component; };
struct Thing {                                            // flags of the components at +0x20, their sorted map at +0x44
    unsigned long words[128]; Entry entries[8];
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

class CWorld; class COpinionDeed; class COpinionDeedEffectsDef; enum EOpinionDeedType { OPINION_DEED_NONE };
template<class T> class CDefPointer { public: T* Object; CDefPointer(T* object) : Object(object) {} CDefPointer(const CDefPointer& other) : Object(other.Object) {} ~CDefPointer() {} };
class CAIStateGroupBase { protected: const CWorld& PeekWorld() const; };
class CAIStateGroup_DeedReactionRoot { public: virtual bool IsStillValid() const; };
class CTCHeroOpinionDeedLog { public: CDefPointer<const COpinionDeedEffectsDef> PeekPDeedEffectsDef(EOpinionDeedType type) const; };
class CTCCreatureOpinionOfHero { public: const COpinionDeed* GetHeadPendingDeed(); };
struct Def { virtual void Other() {} virtual void Free() { ++freed; } long count; long words[18]; long priority; long freed; };
static Def g_defs[4]; static unsigned long g_world[40], g_group[12]; static long g_deed[2]; static bool g_pending; static int g_asked, g_bad; static const void *g_log, *g_opinion;
const CWorld& CAIStateGroupBase::PeekWorld() const { if ((void*)this != g_group) ++g_bad; return *(const CWorld*)g_world; }
CDefPointer<const COpinionDeedEffectsDef> CTCHeroOpinionDeedLog::PeekPDeedEffectsDef(EOpinionDeedType type) const
{
    if (this != g_log) ++g_bad; ++g_asked; if (type == 3) return CDefPointer<const COpinionDeedEffectsDef>((const COpinionDeedEffectsDef*)&g_defs[3]);
    ++g_defs[type].count; return CDefPointer<const COpinionDeedEffectsDef>((const COpinionDeedEffectsDef*)&g_defs[type]);
}
const COpinionDeed* CTCCreatureOpinionOfHero::GetHeadPendingDeed() { if (this != g_opinion) ++g_bad; return g_pending ? (const COpinionDeed*)g_deed : 0; }
#define CHECK(x) if (!(x)) { printf("0095fed0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component log, opinion, other; static Thing hero, creature, second; static unsigned long manager[0x800 / 4]; unsigned long brain[8];
    CHECK((char*)&g_defs[0].priority - (char*)&g_defs[0] == 0x50)
    hero.Init(0x51, &log, &other); creature.Init(0x4f, &opinion, &other); second.Init(0x51, &log, &other); g_log = &log; g_opinion = &opinion;
    memset(brain, 0, sizeof brain); brain[6] = (unsigned long)&creature; g_group[1] = (unsigned long)brain; g_group[6] = (unsigned long)&hero; g_group[7] = 1;
    g_world[0x74 / 4] = (unsigned long)manager; manager[0x718 / 4] = (unsigned long)&hero;
    const CAIStateGroup_DeedReactionRoot* self = (const CAIStateGroup_DeedReactionRoot*)g_group;
#define VALID self->CAIStateGroup_DeedReactionRoot::IsStillValid()
    g_defs[1].priority = 5; g_defs[2].priority = 4; g_defs[3].priority = 9; for (int i = 0; i < 4; ++i) g_defs[i].count = 1;
    CHECK(VALID && g_asked == 0)                                                // no deed waits
    g_pending = true; g_deed[0] = 1; CHECK(VALID && g_asked == 0)               // the same deed
    g_deed[0] = 2; CHECK(!VALID && g_asked == 2)                                // a more urgent one: a lower number
    g_defs[2].priority = 5; CHECK(VALID && g_asked == 4)
    g_defs[2].priority = 6; CHECK(VALID && g_asked == 6)
    CHECK(g_defs[1].count == 1 && g_defs[2].count == 1 && g_defs[1].freed == 0 && g_defs[2].freed == 0)
    g_deed[0] = 3; CHECK(VALID && g_asked == 8 && g_defs[3].count == 0 && g_defs[3].freed == 1)     // the last holder gives the def back
    g_defs[2].priority = 4; g_defs[3].count = 1; g_group[7] = 3; g_deed[0] = 2; g_defs[3].priority = 1; CHECK(VALID && g_defs[3].freed == 2 && g_defs[2].count == 1)
    g_group[7] = 1;
    ((unsigned char*)g_group)[0x24] = 1; CHECK(!VALID)                          // a virtual deed of the source: goes on to the waiting deed
    g_pending = false; CHECK(VALID)
    manager[0x718 / 4] = (unsigned long)&second; CHECK(!VALID)                  // another source
    manager[0x718 / 4] = 0; CHECK(VALID)
    manager[0x718 / 4] = (unsigned long)&second; ((unsigned char*)g_group)[0x24] = 0; CHECK(VALID)
    g_pending = true; CHECK(!VALID) hero.Drop(0x51); CHECK(VALID)               // no log: nothing to compare
    hero.Init(0x51, &log, &other); hero.Past(&log); creature.Past(&opinion); CHECK(!VALID)      // no entry of the kind: the end of the map is read
    hero.Kill(); CHECK(!VALID)
    g_group[6] = 0; CHECK(!VALID && g_bad == 0)
    printf("0095fed0_TEST PASS\n");
    return 0;
}
