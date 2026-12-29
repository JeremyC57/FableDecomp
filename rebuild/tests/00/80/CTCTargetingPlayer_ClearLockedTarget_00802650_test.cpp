// Behaviour test for 0x00802650 CTCTargetingPlayer::ClearPTargetLockedThing(), linked with the row's object: the locked thing (+0xe4) is emptied and the flag "locked onto an enemy" (+0xf4) goes off.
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

static unsigned char g_object[264], g_before[264];
static bool OnlyChanged(int from, int to, int from2, int to2)           // no byte outside the two ranges differs from before
{
    for (int i = 0; i < 264; ++i) if (g_object[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2)) return false;
    return true;
}
static void Fill() { memset(g_object, 0x5a, 264); }
static void PutPointer(int at, CBaseObject* item)                       // a live pointer inside the object
{
    static CBaseIntelligentPointer plain; plain.Item = item; memcpy(g_object + at, &plain, 8);
}
static CBaseObject* ItemAt(int at) { return ((CBaseIntelligentPointer*)(g_object + at))->Item; }
static void Start() { memcpy(g_before, g_object, 264); g_log[0] = 0; g_live = 0; }
class CTCTargetingPlayer { public: void ClearPTargetLockedThing(); };

int main()
{
    static CBaseObject old;
    Fill(); PutPointer(0xe4, &old); g_object[0xf4] = 1; Start();
    ((CTCTargetingPlayer*)g_object)->ClearPTargetLockedThing();
    CHECK(strcmp(g_log, "CSGSD") == 0 && g_live == 0);                  // one temporary with a null item, destroyed after the member took it
    CHECK(ItemAt(0xe4) == 0 && g_object[0xf4] == 0);
    CHECK(OnlyChanged(0xe8, 0xec, 0xf4, 0xf5));
    puts("00802650_TEST PASS");
    return 0;
}
