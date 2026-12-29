// Behaviour test for 0x0097B900 CAIStateGroup_ScorpionKing::IsRunnable(), linked with the row's object: looks up the arena centre (+0x14); a best enemy the creature is aware of becomes the enemy (+0x30), the creature's health is noted (+0x3c) and both go to the world's combat manager; an enemy it is not aware of empties the pointer.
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
class CCharString {
public:
    CCharString(const char* text, long length);                         // 0x0099EBF0
    CCharString(const CCharString& other);                              // 0x0099EC30
    ~CCharString();                                                     // 0x0099EAE0
    const char* Text;
};
static int g_strings = 0;                                               // live strings
CCharString::CCharString(const char* text, long length) : Text(text) { if (length != -1) Word("length?"); ++g_strings; }
CCharString::CCharString(const CCharString& other) : Text(other.Text) { ++g_strings; }
CCharString::~CCharString() { --g_strings; }
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
class CThing {
public:
    unsigned char Raw[0xc0];                                            // component bits +0x20, component map +0x44, +0x91: dead 1, in the world 4 and 8, marked 0x20, health +0xb4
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
class CThingCreatureBase : public CThing { }; class CThingAICreature : public CThingCreatureBase { };
static CThingAICreature g_creature; static CThing g_enemy, g_old;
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
class CThingFilter_HasScriptName { public: bool operator()(const CThing& thing) const; CCharString Name; };
class CClass; namespace std { template <class T> class allocator; template <class T, class A> class list; }
typedef std::list<CClass*, std::allocator<CClass*> > TClasses;
class CThingSearchTools { protected: const TClasses& PeekClassList() const; };
struct SNode { SNode* Next; SNode* Previous; CThing* Thing; };          // a list node
static SNode g_nodes[6]; static SNode* g_list = g_nodes; static CThing g_things[5]; static CThing* g_named; static unsigned char g_tools[4];
const TClasses& CThingSearchTools::PeekClassList() const { if ((void*)this != g_tools) Word("tools? "); return *(const TClasses*)&g_list; }   // 0x0049C770
bool CThingFilter_HasScriptName::operator()(const CThing& thing) const  // 0x006A7E30; the first four things may not be asked: dead, not in the world, or marked
{
    if (strcmp(Name.Text, "ScorpionArenaCentre") != 0 || g_strings != 2) Word("name? ");
    if (&thing != &g_things[4]) Word("asked wrong; ");
    return &thing == g_named;
}
static void Things(bool named)
{
    static const unsigned char flags[5] = { 0x0d, 0x08, 0x04, 0x2c, 0x0c };
    for (int i = 0; i < 6; ++i) { g_nodes[i].Next = &g_nodes[(i + 1) % 6]; g_nodes[i].Previous = &g_nodes[(i + 5) % 6]; g_nodes[i].Thing = i ? &g_things[i - 1] : 0; if (i) g_things[i - 1].Raw[0x91] = flags[i - 1]; }
    g_named = named ? &g_things[4] : 0; g_strings = 0;
}
class CWorld;
class CAIStateGroupBase { protected: const CThingSearchTools& PeekThingSearchTools() const; CWorld& GetWorld() const; };
const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const { if ((void*)this != g_group) Word("group? "); return *(const CThingSearchTools*)g_tools; }   // 0x008FD000
static void* g_world[24];
CWorld& CAIStateGroupBase::GetWorld() const { if ((void*)this != g_group) Word("group? "); return *(CWorld*)g_world; }        // 0x008FCFC0
class CAIStateGroup_ScorpionKing { friend struct SCaller; protected: virtual bool IsRunnable(); };
struct SCaller { static bool Call() { return ((CAIStateGroup_ScorpionKing*)g_group)->CAIStateGroup_ScorpionKing::IsRunnable(); } };
static bool g_aware; static unsigned char g_combat[4];
namespace NCreatureAI { bool __fastcall IsAwareOfThing(const CThingAICreature* creature, const CThing* thing, bool flag); }
bool __fastcall NCreatureAI::IsAwareOfThing(const CThingAICreature* creature, const CThing* thing, bool flag) { Word(creature == &g_creature && thing == &g_enemy && !flag ? "aware; " : "aware? "); return g_aware; }   // 0x008645E0
class CCombatManager { public: void RegisterCombatant(CThingCreatureBase& a, CThingCreatureBase& b, bool flag); };
void CCombatManager::RegisterCombatant(CThingCreatureBase& a, CThingCreatureBase& b, bool flag) { Word((void*)this == g_combat && &a == &g_creature && (CThing*)&b == &g_enemy && flag ? "combat; " : "combat? "); }   // 0x006EDC50
static bool Run(CThing* enemy, bool aware, bool named)
{
    static SComponent map[3] = { { 2, 0 }, { 8, g_targeting }, { 9, 0 } };
    Slot(0, 29, &STargeting::GetPBestEnemyCreatureForAttack); g_targeting[0] = g_table[0]; g_world[0x4c / 4] = g_combat; g_enemyNow = enemy; g_aware = aware;
    memset(&g_creature, 0, sizeof g_creature); Give(g_creature, 8, map, 3); Put(&g_creature, 0xb4, 62.5f); Things(named);
    Prepare(&g_creature); PutPointer(g_group, 0x14, &g_old); PutPointer(g_group, 0x30, &g_old); Ready();
    return SCaller::Call();
}
#define CLEAN (g_live == 0 && g_strings == 0)

int main()
{
    CHECK(Run(&g_enemy, true, true) && strcmp(g_words, "aware; combat; ") == 0 && CLEAN);
    CHECK(ItemAt(g_group, 0x14) == &g_things[4] && ItemAt(g_group, 0x30) == &g_enemy && AT(float, g_group, 0x3c) == 62.5f && OnlyChanged(0x18, 0x1c, 0x34, 0x38, 0x3c, 0x40));
    CHECK(!Run(&g_enemy, false, false) && strcmp(g_words, "aware; ") == 0 && CLEAN);                                           // not aware; no centre in the world
    CHECK(ItemAt(g_group, 0x14) == 0 && ItemAt(g_group, 0x30) == 0 && OnlyChanged(0x18, 0x1c, 0x34, 0x38));
    CHECK(!Run(0, true, true) && g_words[0] == 0 && ItemAt(g_group, 0x14) == &g_things[4] && ItemAt(g_group, 0x30) == &g_old && OnlyChanged(0x18, 0x1c) && CLEAN);   // no enemy
    puts("0097b900_TEST PASS");
    return 0;
}
