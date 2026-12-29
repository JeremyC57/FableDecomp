// Behaviour test for 0x007F5890 CTCTargetingBase::SetPScriptOverrideInterestingThing(CThing*), linked with the row's object: the pointer at +0x15 becomes the thing, unless it is the parent thing (+0x04) itself.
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

static unsigned char g_object[45], g_before[45];
static bool OnlyChanged(int from, int to, int from2, int to2)           // no byte outside the two ranges differs from before
{
    for (int i = 0; i < 45; ++i) if (g_object[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2)) return false;
    return true;
}
static void Fill() { memset(g_object, 0x5a, 45); }
static void PutPointer(int at, CBaseObject* item)                       // a live pointer inside the object
{
    static CBaseIntelligentPointer plain; plain.Item = item; memcpy(g_object + at, &plain, 8);
}
static CBaseObject* ItemAt(int at) { return ((CBaseIntelligentPointer*)(g_object + at))->Item; }
static void Start() { memcpy(g_before, g_object, 45); g_log[0] = 0; g_live = 0; }
class CThing;
class CTCTargetingBase { public: void SetPScriptOverrideInterestingThing(CThing* thing); };

int main()
{
    static CBaseObject thing, old;
    CTCTargetingBase* self = (CTCTargetingBase*)g_object;
    Fill(); PutPointer(0x15, &old); Start();
    self->SetPScriptOverrideInterestingThing((CThing*)&thing);
    CHECK(strcmp(g_log, "CSGSD") == 0 && g_live == 0);                  // one temporary, destroyed after the member took its item
    CHECK(ItemAt(0x15) == &thing);
    CHECK(OnlyChanged(0x19, 0x1d, 0, 0));                      // the member's table stays, no other byte is touched
    g_log[0] = 0;
    self->SetPScriptOverrideInterestingThing((CThing*)0);                                        // a null thing empties the member
    CHECK(strcmp(g_log, "CSGSD") == 0 && ItemAt(0x15) == 0);
    PutPointer(0x15, &old); { CBaseObject* parent = &thing; memcpy(g_object + 4, &parent, 4); } Start();
    self->SetPScriptOverrideInterestingThing((CThing*)&thing);          // the parent itself: nothing happens
    CHECK(g_log[0] == 0 && ItemAt(0x15) == &old && OnlyChanged(0, 0, 0, 0));
    puts("007f5890_TEST PASS");
    return 0;
}
