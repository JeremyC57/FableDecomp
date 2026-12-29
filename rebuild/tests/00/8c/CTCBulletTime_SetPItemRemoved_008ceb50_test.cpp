// Behaviour test for 0x008CEB50 CTCBulletTime::SetPItemRemoved(CIntelligentPointer<CThing>), linked with the row's object: the item goes into the pointer at +0x3C, the argument is destroyed, nothing else changes.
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

class CThing;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer() {}
    CIntelligentPointer(const CIntelligentPointer& other) { Item = other.Item; }
};
class CTCBulletTime { public: void SetPItemRemoved(CIntelligentPointer<CThing> item); };
static unsigned char g_tc[0x100], g_before[0x100];
static CBaseObject g_item, g_old;
static CBaseObject* Stored() { CBaseObject* item; memcpy(&item, g_tc + 0x40, 4); return item; }
static bool OnlyItemChanged()
{
    for (int i = 0; i < 0x100; ++i) if (g_tc[i] != g_before[i] && !(i >= 0x40 && i < 0x44)) return false;
    return true;
}
static void Set(CBaseObject* item)
{
    CIntelligentPointer<CThing> pointer; pointer.Item = item; memcpy(g_tc + 0x3c, &pointer, 4);       // the class table of a live pointer
    memcpy(g_before, g_tc, sizeof g_tc); g_log[0] = 0; g_live = 1;
    ((CTCBulletTime*)g_tc)->SetPItemRemoved(pointer);                   // the copy for the call is one more live pointer; the function destroys it
}

int main()
{
    CBaseObject* old = &g_old;
    memset(g_tc, 0x5a, sizeof g_tc); memcpy(g_tc + 0x40, &old, 4);
    Set(&g_item);
    CHECK(Stored() == &g_item && OnlyItemChanged() && g_live == 0 && strcmp(g_log, "CGSDD") == 0);
    Set(0);
    CHECK(Stored() == 0 && OnlyItemChanged() && g_live == 0 && strcmp(g_log, "CGSDD") == 0);
    Set(&g_old);
    CHECK(Stored() == &g_old && OnlyItemChanged() && g_live == 0 && strcmp(g_log, "CGSDD") == 0);
    puts("008ceb50_TEST PASS");
    return 0;
}
