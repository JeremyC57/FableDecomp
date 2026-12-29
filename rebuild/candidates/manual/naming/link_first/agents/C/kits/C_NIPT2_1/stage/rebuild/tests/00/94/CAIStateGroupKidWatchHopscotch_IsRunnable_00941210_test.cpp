// Behaviour test for 0x00941210 CAIStateGroup_KidWatchHopscotch::IsRunnable(), linked with the row's object (which holds a copy of CThingSearchTools::GetPBestThing 0x00941450; the test gives it a real list of things): the activations per minute switch the fatigue off below 2.5 and on above 3; not fatigued, the nearest hopscotch board is taken (+0x14), its centre (mesh centre plus position) and radius are noted, and it runs.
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
    unsigned char Raw[0xc0];                                            // component bits +0x20, component map +0x44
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
static void* g_table[1][100];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }
class CThingPhysical : public CThing { public: const C3DVector& PeekPos() const; }; class CThingObject : public CThing { };
static CThingPhysical g_creature; static CThingObject g_board, g_far, g_other[4]; static CThing g_old; static C3DVector g_at = { 1.0f, 2.0f, 3.0f }, g_boardAt = { 10.0f, 20.0f, 30.0f };
const C3DVector& CThing::GetPos() const { static C3DVector farAt = { -10.0f, 20.0f, 31.0f }; if (this == &g_far) return farAt; if (this != &g_board) Word("position? "); return g_boardAt; }
const C3DVector& CThingPhysical::PeekPos() const { if (this != &g_creature) Word("creature? "); return g_at; }                             // 0x006A4D00
static unsigned char g_tools[4]; static bool g_found;
struct SNode { SNode* Next; SNode* Prev; CThing* Thing; }; static SNode g_node[6], g_end, *g_list = &g_end;                                  // the list of all things
class CClass; namespace std { template <class T> class allocator; template <class T, class A> class list; }
class CThingSearchTools { protected: const std::list<CClass*, std::allocator<CClass*> >& PeekClassList() const; };
const std::list<CClass*, std::allocator<CClass*> >& CThingSearchTools::PeekClassList() const { Word((void*)this == g_tools ? "nearest; " : "nearest? "); return *(std::list<CClass*, std::allocator<CClass*> >*)&g_list; }   // 0x0049C770
struct SObject { unsigned long GetProperties() const { return (const CThing*)this == &g_other[0] ? 0x7fff : 0x8000; } };                    // slot 48 of the class table
static long g_frame; class CWorld { public: static long __fastcall GetFrame(); };
long CWorld::GetFrame() { return g_frame; }                                                                                               // 0x0049D870
static void* g_physics[2]; static float g_mesh[7] = { 0, 9.0f, 0.5f, 0.25f, -1.0f, 8.0f, 6.5f };                                             // the mesh: centre +0x08, circle radius +0x18
struct SPhysics { const float* GetPhysicsMeshInfo() const { if ((void*)this != g_physics) Word("physics? "); return g_mesh; } };
static unsigned char g_group[0x60], g_before[0x60], g_brain[0x20];    // the state group: brain +0x04; the brain: creature +0x18
static bool OnlyChanged(int from, int to, int from2 = 0, int to2 = 0, int from3 = 0, int to3 = 0)
{
    for (int i = 0; i < 0x60; ++i) if (g_group[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2) && !(i >= from3 && i < to3)) return false;
    return true;
}
static void Prepare(void* creature) { memset(g_group, 0x5a, sizeof g_group); Put(g_brain, 0x18, creature); Put(g_group, 4, (void*)g_brain); }
static void Ready() { memcpy(g_before, g_group, sizeof g_group); g_words[0] = 0; g_log[0] = 0; g_live = 0; }
class CAIStateGroupBase { protected: const CThingSearchTools& PeekThingSearchTools() const; };
const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const { Word((void*)this == g_group ? "" : "group? "); return *(const CThingSearchTools*)g_tools; }   // 0x008FD000
class CAIStateGroup_KidWatchHopscotch { friend struct SCaller; protected: virtual bool IsRunnable(); };
struct SCaller { static bool Call() { return ((CAIStateGroup_KidWatchHopscotch*)g_group)->CAIStateGroup_KidWatchHopscotch::IsRunnable(); } };
static bool Run(bool fatigued, long perMinute, long frame, bool found)      // two activations in frame - 100 frames
{
    static SComponent map[3] = { { 1, 0 }, { 2, g_physics }, { 3, 0 } };
    Slot(0, 93, &SPhysics::GetPhysicsMeshInfo); g_physics[0] = g_table[0]; Slot(0, 48, &SObject::GetProperties);
    CThingObject* things[6] = { &g_other[0], &g_other[1], &g_far, &g_board, &g_other[2], &g_other[3] }; g_end.Next = g_end.Prev = &g_end;
    for (int i = 0; i < 6; ++i) {
        memset(things[i], 0, sizeof *things[i]); if (things[i] == &g_board) Give(g_board, 2, map, 3);
        Put(things[i], 0, (void*)g_table[0]); Put(things[i], 0x6c, 0x807L); things[i]->Raw[0x91] = 0x4c; things[i]->Raw[0x25] = 0x20;             // in the scans and alive; component type 45
        if (found || (things[i] != &g_board && things[i] != &g_far)) { SNode* n = &g_node[i]; n->Thing = things[i]; n->Next = &g_end; n->Prev = g_end.Prev; n->Prev->Next = n; g_end.Prev = n; }
    }
    g_other[1].Raw[0x25] = 0; g_other[2].Raw[0x91] = 0x4d; g_other[3].Raw[0x91] = 0x44;                                        // no hopscotch board: no action points; dead; not in the scans
    Prepare(&g_creature); PutPointer(g_group, 0x14, &g_old); Put(g_group, 0x2c, 100L); Put(g_group, 0x34, perMinute); g_group[0x38] = fatigued; Put(g_group, 0x3c, 2L); Put(g_group, 0x40, 77.0f);
    g_frame = frame; g_found = found; Ready();
    return SCaller::Call();
}
static float Often() { return AT(float, g_group, 0x40); }

int main()
{
    CHECK(Run(false, 125, 200, true) && strcmp(g_words, "nearest; ") == 0 && g_live == 0 && Often() == 2.5f && g_group[0x38] == 0);
    CHECK(ItemAt(g_group, 0x14) == &g_board && AT(float, g_group, 0x1c) == 10.5f && AT(float, g_group, 0x20) == 20.25f && AT(float, g_group, 0x24) == 29.0f && AT(float, g_group, 0x28) == 6.5f);
    CHECK(OnlyChanged(0x18, 0x2c, 0x40, 0x44));
    CHECK(Run(false, 150, 200, true) && Often() == 3.0f && g_group[0x38] == 0);                                               // exactly three: not fatigued yet
    CHECK(!Run(false, 151, 200, true) && Often() > 3.0f && g_group[0x38] == 1 && g_words[0] == 0);                            // more: fatigued
    CHECK(!Run(true, 125, 200, true) && Often() == 2.5f && g_group[0x38] == 1 && g_words[0] == 0);                            // exactly two and a half: still fatigued
    CHECK(Run(true, 124, 200, true) && Often() < 2.5f && g_group[0x38] == 0);                                                 // less: rested
    CHECK(!Run(true, 1, 100, true) && Often() == 77.0f && OnlyChanged(0, 0));                                                 // the frame of the creation: nothing is counted
    CHECK(Run(false, 1000, 100, true) && Often() == 77.0f && g_group[0x38] == 0);
    CHECK(!Run(false, 125, 200, false) && strcmp(g_words, "nearest; ") == 0 && ItemAt(g_group, 0x14) == &g_old && OnlyChanged(0x40, 0x44) && g_live == 0);   // no board
    puts("00941210_TEST PASS");
    return 0;
}
