// Behaviour test for 0x00954690 CAIStateGroup_MazeShieldedChase::IsRunnable(), linked with the row's object: a creature with a physical shield spell (type 0x93) takes its living best enemy as the target thing (+0x14) and runs.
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
static void* g_table[1][40];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }
static CThing g_creature, g_enemy, g_old;
static void* g_targeting[2];                                             // the creature's targeting component (type 8); its slot 29 gives the enemy
static CThing* g_enemyNow;
struct STargeting { CThing* GetPBestEnemyCreatureForAttack() const { if ((void*)this != g_targeting) Word("targeting? "); return g_enemyNow; } };
static unsigned char g_group[0x60], g_before[0x60], g_brain[0x20];    // the state group: brain +0x04; the brain: creature +0x18
static bool OnlyChanged(int from, int to, int from2 = 0, int to2 = 0, int from3 = 0, int to3 = 0)
{
    for (int i = 0; i < 0x60; ++i) if (g_group[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2) && !(i >= from3 && i < to3)) return false;
    return true;
}
static void Prepare(void* creature) { memset(g_group, 0x5a, sizeof g_group); Put(g_brain, 0x18, creature); Put(g_group, 4, (void*)g_brain); }
static void Ready() { memcpy(g_before, g_group, sizeof g_group); g_words[0] = 0; g_log[0] = 0; g_live = 0; }
class CAIStateGroup_MazeShieldedChase { friend struct SCaller; public: virtual bool IsRunnable(); };
struct SCaller { static bool Call() { return ((CAIStateGroup_MazeShieldedChase*)g_group)->CAIStateGroup_MazeShieldedChase::IsRunnable(); } };
static bool Run(bool shield, CThing* enemy, bool dead)
{
    static SComponent map[3] = { { 2, 0 }, { 8, g_targeting }, { 0x93, 0 } };
    Slot(0, 29, &STargeting::GetPBestEnemyCreatureForAttack); g_targeting[0] = g_table[0]; memset(&g_creature, 0, sizeof g_creature); memset(&g_enemy, 0, sizeof g_enemy);
    Give(g_creature, 8, map, 3); if (shield) Give(g_creature, 0x93, map, 3); g_enemy.Raw[0x91] = dead ? 1 : 0xfe; g_enemyNow = enemy;
    Prepare(&g_creature); PutPointer(g_group, 0x14, &g_old); Ready();
    return SCaller::Call();
}

int main()
{
    CHECK(Run(true, &g_enemy, false) && ItemAt(g_group, 0x14) == &g_enemy && OnlyChanged(0x18, 0x1c) && g_live == 0 && g_words[0] == 0);
    CHECK(!Run(true, &g_enemy, true) && OnlyChanged(0, 0) && g_live == 0);
    CHECK(!Run(true, 0, false) && OnlyChanged(0, 0) && g_live == 0);
    CHECK(!Run(false, &g_enemy, false) && OnlyChanged(0, 0) && g_log[0] == 0);
    puts("00954690_TEST PASS");
    return 0;
}
