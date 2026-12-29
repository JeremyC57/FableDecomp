// Behaviour test for 0x00965320 CAIStateGroup_RecoverStealableItem::IsRunnable(), linked with the row's object: without a pending clean-up and when the scratchpad (type 0xAA) wants stolen items back: the state is reset, a target point and an item outside its range are looked for; runs when both are alive.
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

static CThing g_creature, g_point, g_item, g_old; static C3DVector g_pos; static unsigned char g_pad[0x70], g_location[0x10];
const C3DVector& CThing::GetPos() const { if (this != &g_point) Word("position? "); return g_pos; }
static unsigned char g_group[0x60], g_before[0x60], g_brain[0x20];    // the state group: brain +0x04; the brain: creature +0x18
static bool OnlyChanged(int from, int to, int from2 = 0, int to2 = 0, int from3 = 0, int to3 = 0)
{
    for (int i = 0; i < 0x60; ++i) if (g_group[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2) && !(i >= from3 && i < to3)) return false;
    return true;
}
static void Prepare(void* creature) { memset(g_group, 0x5a, sizeof g_group); Put(g_brain, 0x18, creature); Put(g_group, 4, (void*)g_brain); }
static void Ready() { memcpy(g_before, g_group, sizeof g_group); g_words[0] = 0; g_log[0] = 0; g_live = 0; }
class CAIStateGroup_RecoverStealableItem { friend struct SCaller; public: virtual bool IsRunnable();
private:
    const CThing* FindPTargetPoint() const;                             // 0x009652C0
    CThing* FindPStealableItemOutsideTargetPointRange(const C3DVector& position, float range) const;   // 0x00965210
 };
struct SCaller { static bool Call() { return ((CAIStateGroup_RecoverStealableItem*)g_group)->CAIStateGroup_RecoverStealableItem::IsRunnable(); } };
static const CThing* g_pointNow; static CThing* g_itemNow;
static bool Reset() { return ItemAt(g_group, 0x14) == 0 && AT(long, g_group, 0x30) == -1 && g_group[0x2c] == 0 && g_group[0x34] == 0 && AT(long, g_group, 0x38) == -1; }
const CThing* CAIStateGroup_RecoverStealableItem::FindPTargetPoint() const { Word((void*)this == g_group && Reset() ? "point; " : "point? "); return g_pointNow; }
CThing* CAIStateGroup_RecoverStealableItem::FindPStealableItemOutsideTargetPointRange(const C3DVector& position, float range) const
{
    Word((void*)this == g_group && &position == &g_pos && range == 12.5f ? "item; " : "item? "); return g_itemNow;
}
static bool Run(const CThing* point, bool pointDead, CThing* item, bool itemDead, bool cleanup, bool wanted)
{
    static SComponent map[3] = { { 8, 0 }, { 0xaa, g_pad }, { 0xab, 0 } }; static SComponent map2[2] = { { 0xb2, g_location }, { 0xb3, 0 } };
    memset(&g_creature, 0, sizeof g_creature); Give(g_creature, 0xaa, map, 3); memset(g_pad, 0, sizeof g_pad); g_pad[0x69] = wanted;
    memset(&g_point, 0, sizeof g_point); Give(g_point, 0xb2, map2, 2); g_point.Raw[0x91] = pointDead ? 1 : 0xfe; Put(g_location, 0xc, 12.5f);
    memset(&g_item, 0, sizeof g_item); g_item.Raw[0x91] = itemDead ? 1 : 0xfe; g_pointNow = point; g_itemNow = item;
    Prepare(&g_creature); PutPointer(g_group, 0x14, &g_old); PutPointer(g_group, 0x1c, &g_old); g_group[0x3c] = cleanup; Ready();
    return SCaller::Call();
}
static bool Kept() { for (int i = 0; i < 0x60; ++i) if (!((i >= 0x18 && i < 0x1c) || (i >= 0x20 && i < 0x24) || i == 0x2c || (i >= 0x30 && i < 0x35) || (i >= 0x38 && i < 0x3c)) && g_group[i] != g_before[i]) return false; return g_live == 0; }

int main()
{
    CHECK(Run(&g_point, false, &g_item, false, false, true) && strcmp(g_words, "point; item; ") == 0);
    CHECK(ItemAt(g_group, 0x14) == &g_item && ItemAt(g_group, 0x1c) == &g_point && Kept());
    CHECK(AT(long, g_group, 0x30) == -1 && g_group[0x2c] == 0 && g_group[0x34] == 0 && AT(long, g_group, 0x38) == -1);
    CHECK(!Run(&g_point, false, &g_item, true, false, true) && ItemAt(g_group, 0x14) == &g_item && Kept());                  // a dead item
    CHECK(!Run(&g_point, false, 0, false, false, true) && Reset() && Kept());                                                // no item
    CHECK(!Run(&g_point, true, &g_item, false, false, true) && strcmp(g_words, "point; ") == 0 && ItemAt(g_group, 0x1c) == &g_point && Reset() && Kept());   // a dead point
    CHECK(!Run(0, false, &g_item, false, false, true) && strcmp(g_words, "point; ") == 0 && ItemAt(g_group, 0x1c) == 0 && Reset() && Kept());
    CHECK(!Run(&g_point, false, &g_item, false, true, true) && g_words[0] == 0 && OnlyChanged(0, 0));                        // a clean-up is pending
    CHECK(!Run(&g_point, false, &g_item, false, false, false) && g_words[0] == 0 && OnlyChanged(0, 0));                      // not wanted
    puts("00965320_TEST PASS");
    return 0;
}
