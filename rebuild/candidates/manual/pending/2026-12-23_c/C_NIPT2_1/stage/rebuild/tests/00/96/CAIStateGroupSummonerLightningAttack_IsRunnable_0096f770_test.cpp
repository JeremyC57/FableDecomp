// Behaviour test for 0x0096F770 CAIStateGroup_SummonerLightningAttack::IsRunnable(), linked with the row's object (which holds a copy of CTCEntityEvents::GetEvent 0x00970190; the test gives it a real list of events): for a living best enemy in a free line of sight: beyond the range of the definition always; nearer only after the next frame (+0x20), by the chance for random use or, for an enemy that was hit by the creature, by the boast chance; else the next frame is set.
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
class C3DVector { public: float X, Y, Z; };
class CThing {
public:
    const C3DVector& GetPos() const;                                    // 0x004C73D0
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
static void* g_table[2][40];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }
static CThing g_creature, g_enemy, g_old; static C3DVector g_at = { 1.0f, 2.0f, 3.0f }, g_enemyAt;
const C3DVector& CThing::GetPos() const { if (this != &g_creature && this != &g_enemy) Word("position? "); return this == &g_creature ? g_at : g_enemyAt; }
static void* g_targeting[2];                                             // the creature's targeting component (type 8); its slot 29 gives the enemy
static CThing* g_enemyNow;
struct STargeting { CThing* GetPBestEnemyCreatureForAttack() const { if ((void*)this != g_targeting) Word("targeting? "); return g_enemyNow; } };
static unsigned long g_seed; static unsigned long g_random;
long __fastcall GFROR13(unsigned long value) { if (value != 5UL * 0x24a1 + 0x24df) Word("random? "); return (long)g_random; }         // 0x00497890; what comes out is chosen by the test
static unsigned char g_group[0x60], g_before[0x60], g_brain[0x20];    // the state group: brain +0x04; the brain: creature +0x18
static bool OnlyChanged(int from, int to, int from2 = 0, int to2 = 0, int from3 = 0, int to3 = 0)
{
    for (int i = 0; i < 0x60; ++i) if (g_group[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2) && !(i >= from3 && i < to3)) return false;
    return true;
}
static void Prepare(void* creature) { memset(g_group, 0x5a, sizeof g_group); Put(g_brain, 0x18, creature); Put(g_group, 4, (void*)g_brain); }
static void Ready() { memcpy(g_before, g_group, sizeof g_group); g_words[0] = 0; g_log[0] = 0; g_live = 0; }
class CWorld;
class CAIStateGroupBase { protected: CWorld& GetWorld() const; };
static void* g_world[24];
CWorld& CAIStateGroupBase::GetWorld() const { if ((void*)this != g_group) Word("group? "); return *(CWorld*)g_world; }        // 0x008FCFC0
class CWorld { public: unsigned long* GetWorldSeed() const; static long __fastcall GetFrame(); };
unsigned long* CWorld::GetWorldSeed() const { if ((void*)this != g_world) Word("world? "); return &g_seed; }                              // 0x0049D810
long CWorld::GetFrame() { return 500; }                                                                                                   // 0x0049D870
class CMainGameComponent { protected: static long ConstantFPS; };
long CMainGameComponent::ConstantFPS = 30;
static void* g_camera[2]; static unsigned char g_cameraManager[0x80]; static bool g_hasCamera, g_free;
struct SCamera { bool GetCameraManager(const void** manager) { if ((void*)this != g_camera) Word("camera? "); *manager = g_cameraManager; return g_hasCamera; } };
namespace NCameraModes { class CTools { public: enum ELOSTest { TEST_FORCE = 0x7fffffff };
    bool IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, float& distance, const CThing** hitThing, ELOSTest test, bool flag) const; }; }
bool NCameraModes::CTools::IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, float& distance, const CThing** hitThing, ELOSTest test, bool flag) const   // 0x00877C40
{
    Word((void*)this == g_cameraManager + 0x78 && test == 3 && !flag && from.X == 1.0f && from.Y == 2.0f && from.Z == 5.0f && to.X == g_enemyAt.X && to.Y == g_enemyAt.Y && to.Z == g_enemyAt.Z + 2.0f ? "line; " : "line? ");
    hitPos.X = hitPos.Y = hitPos.Z = hitNormal.X = hitNormal.Y = hitNormal.Z = distance = 9.0f; *hitThing = 0; return g_free;
}
namespace NEntityEvents { class CEventHitBase { public: CThing* GetPHitBy() const; bool IsKnockDown() const; }; }
struct SEvent { virtual ~SEvent() {} virtual long GetType() const { return Type; } long Type; CThing* HitBy; bool KnockDown; };                // an event of the test; GetType is slot 1
CThing* NEntityEvents::CEventHitBase::GetPHitBy() const { return ((const SEvent*)this)->HitBy; }                                            // 0x00810FC0
bool NEntityEvents::CEventHitBase::IsKnockDown() const { return ((const SEvent*)this)->KnockDown; }                                         // 0x00810F00
struct SCount { long Count; void (__fastcall* Delete)(void*); void* Data; };
static void __fastcall DeleteEvent(void*) { Word("deleted? "); }
struct SNode { SNode* Next; SNode* Prev; SEvent* Event; SCount* Count; };                                                                     // STLport list node with a CCountedPointer<CEventBase>
static SEvent g_event[4]; static SCount g_count[4]; static SNode g_node[4], g_end; static void* g_events[4];                                 // the component CTCEntityEvents: its list +0x0c
static void Events(long type, CThing* by, bool knockDown)                 // the newest event but one is the one given, the others never fit
{
    static const long types[4] = { 0x1d, 1, 0, 1 };
    for (int i = 0; i < 4; ++i) {
        g_event[i].Type = types[i]; g_event[i].HitBy = i == 3 ? &g_old : &g_creature; g_event[i].KnockDown = i != 1;
        g_count[i].Count = 1; g_count[i].Delete = DeleteEvent; g_count[i].Data = &g_event[i];
        g_node[i].Event = &g_event[i]; g_node[i].Count = &g_count[i]; g_node[i].Next = i == 3 ? &g_end : &g_node[i + 1]; g_node[i].Prev = i ? &g_node[i - 1] : &g_end;
    }
    g_end.Next = &g_node[0]; g_end.Prev = &g_node[3]; g_events[3] = &g_end;
    g_event[2].Type = type; g_event[2].HitBy = by; g_event[2].KnockDown = knockDown;
}
static bool Counted() { for (int i = 0; i < 4; ++i) if (g_count[i].Count != 1) return false; return true; }                                  // every event is let go again
class CAIStateGroup_SummonerLightningAttack { friend struct SCaller; public: virtual bool IsRunnable(); };
struct SCaller { static bool Call() { return ((CAIStateGroup_SummonerLightningAttack*)g_group)->CAIStateGroup_SummonerLightningAttack::IsRunnable(); } };
static unsigned char g_def[0x40];                                         // range +0x28, chances +0x2c and +0x30, seconds +0x34
static bool Run(float away, long nextFrame, unsigned long random)       // the enemy is `away` along x and far above
{
    static SComponent map[3] = { { 2, 0 }, { 8, g_targeting }, { 9, 0 } }; static SComponent map2[2] = { { 0x42, g_events }, { 0x43, 0 } };
    Slot(0, 29, &STargeting::GetPBestEnemyCreatureForAttack); g_targeting[0] = g_table[0]; Slot(1, 10, &SCamera::GetCameraManager); g_camera[0] = g_table[1]; g_world[0x34 / 4] = g_camera;
    memset(&g_creature, 0, sizeof g_creature); Give(g_creature, 8, map, 3); memset(&g_enemy, 0, sizeof g_enemy); Give(g_enemy, 0x42, map2, 2); g_enemy.Raw[0x91] = 0xfe; g_enemyNow = &g_enemy;
    g_enemyAt.X = 1.0f + away; g_enemyAt.Y = 2.0f; g_enemyAt.Z = 100.0f; g_seed = 5; g_random = random;
    Put(g_def, 0x28, 10.0f); Put(g_def, 0x2c, 20.0f); Put(g_def, 0x30, 60.0f); Put(g_def, 0x34, 1.5f);
    Prepare(&g_creature); PutPointer(g_group, 0x14, &g_old); Put(g_group, 0x1c, (void*)g_def); Put(g_group, 0x20, nextFrame); Ready();
    return SCaller::Call();
}
static bool Taken() { return ItemAt(g_group, 0x14) == &g_enemy && OnlyChanged(0x18, 0x1c) && g_live == 0; }
static bool Waits() { return AT(long, g_group, 0x20) == 545 && OnlyChanged(0x20, 0x24) && g_live == 0; }   // 1.5 seconds later

int main()
{
    g_hasCamera = g_free = true; Events(1, &g_creature, true);
    CHECK(Run(10.5f, 900, 0) && Taken() && strcmp(g_words, "line; ") == 0 && g_seed == 5);                                    // beyond the range: at once
    CHECK(Run(-10.5f, 900, 0) && Taken());
    CHECK(!Run(10.0f, 500, 0) && OnlyChanged(0, 0) && g_seed == 5);                                                           // within it: not before the next frame
    CHECK(Run(10.0f, 499, 4199) && Taken() && strcmp(g_words, "line; ") == 0 && g_seed == 4199);                              // 19.9 percent: random use
    CHECK(Run(10.0f, 499, 4201) && Taken() && strcmp(g_words, "line; ") == 0);                                         // 20.1 percent: boast
    CHECK(Run(10.0f, 499, 4599) && Taken());
    CHECK(!Run(10.0f, 499, 4601) && Waits() && strcmp(g_words, "line; ") == 0);                                               // 60.1 percent
    CHECK(Counted());
    Events(1, &g_old, true); CHECK(!Run(10.0f, 499, 4201) && Waits() && strcmp(g_words, "line; ") == 0 && Counted());         // nothing to boast of: hit by another
    Events(1, &g_creature, false); CHECK(!Run(10.0f, 499, 4201) && Waits() && Counted());                                     // hit, but not knocked down
    Events(0x1d, &g_creature, true); CHECK(!Run(10.0f, 499, 4201) && Waits() && Counted());                                   // an event of another type
    Events(1, &g_creature, true);
    g_free = false; CHECK(!Run(10.5f, 499, 0) && OnlyChanged(0, 0) && strcmp(g_words, "line; ") == 0);                        // something is in the way
    g_hasCamera = false; CHECK(Run(10.5f, 499, 0) && Taken() && g_words[0] == 0);                                             // without cameras no line is asked for
    g_hasCamera = g_free = true;
    Run(10.0f, 900, 0); g_enemyAt.X = 50.0f; g_enemy.Raw[0x91] = 1; Ready(); CHECK(!SCaller::Call() && OnlyChanged(0, 0) && g_words[0] == 0);          // a dead enemy
    Run(10.0f, 900, 0); g_enemyNow = 0; Ready(); CHECK(!SCaller::Call() && OnlyChanged(0, 0) && g_words[0] == 0);
    Run(10.0f, 900, 0); g_enemyAt.X = 50.0f; g_creature.Raw[0x21] = 0; Ready(); CHECK(!SCaller::Call() && OnlyChanged(0, 0) && g_words[0] == 0);       // no targeting component
    puts("0096f770_TEST PASS");
    return 0;
}
