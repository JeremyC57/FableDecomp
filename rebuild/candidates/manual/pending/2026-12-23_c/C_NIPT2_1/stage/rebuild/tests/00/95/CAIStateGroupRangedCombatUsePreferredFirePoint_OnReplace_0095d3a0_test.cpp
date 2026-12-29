// Behaviour test for 0x0095D3A0 CAIStateGroup_RangedCombatUsePreferredFirePoint::OnReplace(), linked with the row's object: a living fire point (+0x1c) gets its occupier (type 0xAC) taken away and is forgotten; a living creature leaves its combat manager when it is in melee as an attacker, and mode 0x19 ends.
#include <stdio.h>
#include <string.h>

static char g_log[64];                                                  // the calls in their order: C constructor, S SetPItem, G GetPItem, D destructor
static int g_live = 0;
static void Log(char what) { size_t n = strlen(g_log); if (n < 60) { g_log[n] = what; g_log[n + 1] = 0; } }
class CBaseObject { public: int Id; };
#pragma pack(push, 1)
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();                                          // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                                 // 0x00A01C10
    CBaseObject* GetPItem() const;                                      // 0x00A01B50
    void SetPItem(CBaseObject* item);                                   // 0x00A01B90
    CBaseObject* Item;                                                  // +0x04 (the engine keeps a link record here, the test the item itself)
};
#pragma pack(pop)
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { Log('C'); ++g_live; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D'); --g_live; Item = (CBaseObject*)0xdddddddd; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G'); return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('S'); Item = item; }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (log %s)\n", __LINE__, #c, g_log); return 1; } } while (0)

static char g_words[512];                                               // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 500) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
class CThing {
public:
    unsigned char Raw[0xc0];                                            // type +0x10, component bits +0x20, component map +0x44, bit 0 of +0x91: dead
};
static void PutPointer(void* object, int at, void* item)                // a live intelligent pointer inside an object
{
    static CBaseIntelligentPointer plain; plain.Item = (CBaseObject*)item; memcpy((char*)object + at, &plain, 8);
}
static void* ItemAt(const void* object, int at) { return AT(void*, object, at + 4); }
struct SComponent { long Type; void* Component; };
static void Give(CThing& thing, long type, SComponent* map, int count)  // the thing has the component
{
    thing.Raw[0x20 + type / 8] |= 1 << (type & 7);
    Put(&thing, 0x44, map); Put(&thing, 0x48, map + count);
}

class CThingCreatureBase : public CThing { public: bool IsInMeleeAsAttacker() const; class CCombatManager& GetCombatManager(); };
static CThingCreatureBase g_creature; static CThing g_point; static bool g_melee; static unsigned char g_manager[4], g_occupiable[4], g_modes[4];
bool CThingCreatureBase::IsInMeleeAsAttacker() const { if (this != &g_creature) Word("creature? "); return g_melee; }                          // 0x00662410
CCombatManager& CThingCreatureBase::GetCombatManager() { if (this != &g_creature) Word("creature? "); return *(CCombatManager*)g_manager; }   // 0x00661ED0
class CCombatManager { public: void DeregisterCombatant(CThingCreatureBase& combatant); };
void CCombatManager::DeregisterCombatant(CThingCreatureBase& combatant) { Word((void*)this == g_manager && &combatant == &g_creature ? "out of combat; " : "combat? "); }   // 0x006ED9C0
class CTCSinglePersonOccupiable { public: void SetOccupier(CThingCreatureBase* creature); };
void CTCSinglePersonOccupiable::SetOccupier(CThingCreatureBase* creature) { Word((void*)this == g_occupiable && creature == 0 ? "point free; " : "point? "); }              // 0x0087C390
class CTCCreatureModeManager { public: void RemoveMode(unsigned long mode); };
void CTCCreatureModeManager::RemoveMode(unsigned long mode) { Word((void*)this == g_modes ? "mode off " : "mode? "); Number((long)mode); Word("; "); }                        // 0x0073ABA0
static unsigned char g_group[0x60], g_before[0x60], g_brain[0x20];    // the state group: brain +0x04; the brain: creature +0x18
static bool OnlyChanged(int from, int to, int from2 = 0, int to2 = 0, int from3 = 0, int to3 = 0)
{
    for (int i = 0; i < 0x60; ++i) if (g_group[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2) && !(i >= from3 && i < to3)) return false;
    return true;
}
static void Prepare(void* creature) { memset(g_group, 0x5a, sizeof g_group); Put(g_brain, 0x18, creature); Put(g_group, 4, (void*)g_brain); }
static void Ready() { memcpy(g_before, g_group, sizeof g_group); g_words[0] = 0; g_log[0] = 0; g_live = 0; }
class CAIStateGroup_RangedCombatUsePreferredFirePoint { friend struct SCaller; public: virtual void OnReplace(); };
struct SCaller { static void Call() { return ((CAIStateGroup_RangedCombatUsePreferredFirePoint*)g_group)->CAIStateGroup_RangedCombatUsePreferredFirePoint::OnReplace(); } };
static void Run(CThing* point, bool pointDead, CThing* creature, bool dead, bool melee, bool modes)
{
    static SComponent map[3] = { { 0x30, 0 }, { 0x31, g_modes }, { 0x32, 0 } }; static SComponent map2[2] = { { 0xab, 0 }, { 0xac, g_occupiable } };
    memset(&g_creature, 0, sizeof g_creature); if (modes) Give(g_creature, 0x31, map, 3); g_creature.Raw[0x91] = dead ? 1 : 0xfe;
    memset(&g_point, 0, sizeof g_point); Give(g_point, 0xac, map2, 2); g_point.Raw[0x91] = pointDead ? 1 : 0xfe; g_melee = melee;
    Prepare(creature); PutPointer(g_group, 0x1c, point); Ready();
    SCaller::Call();
}

int main()
{
    Run(&g_point, false, &g_creature, false, true, true);
    CHECK(strcmp(g_words, "point free; out of combat; mode off 25; ") == 0 && ItemAt(g_group, 0x1c) == 0 && OnlyChanged(0x20, 0x24) && g_live == 0);
    Run(&g_point, true, &g_creature, false, false, true);               // a dead point stays; no attacker in melee
    CHECK(strcmp(g_words, "mode off 25; ") == 0 && ItemAt(g_group, 0x1c) == &g_point && OnlyChanged(0, 0) && g_live == 0);
    Run(0, false, &g_creature, false, true, false); CHECK(strcmp(g_words, "out of combat; ") == 0 && OnlyChanged(0, 0));   // no point, no mode manager
    Run(&g_point, false, &g_creature, true, true, true); CHECK(strcmp(g_words, "point free; ") == 0 && ItemAt(g_group, 0x1c) == 0);   // a dead creature
    Run(&g_point, false, 0, false, true, true); CHECK(strcmp(g_words, "point free; ") == 0 && ItemAt(g_group, 0x1c) == 0);            // no creature
    puts("0095d3a0_TEST PASS");
    return 0;
}
