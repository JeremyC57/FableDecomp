// Behaviour test for 0x006A2D40, std::swap of two pairs of a number and a CIntelligentPointer<CThing>. It links the row's object.
// Key and object change places for every pair of eight objects, empty pointers and a pair with itself too; no pointer stays behind and every object keeps its number of users.
#include <cstdio>
#include <cstring>

class CBaseObject { };
class CBaseIntelligentPointer { public:                      // the engine's four functions; here a pointer counts itself at its object
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
    void SetPItem(CBaseObject* item);
    CBaseObject* Item;
};
static CBaseObject g_object[8]; static int g_users[8], g_live;
static void Count(CBaseObject* o, int by) { if (o) g_users[o - g_object] += by; }
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { ++g_live; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Count(Item, -1); Item = 0; --g_live; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Count(item, 1); Count(Item, -1); Item = item; }

struct Entry { long Key; CBaseIntelligentPointer Pointer; };
#pragma comment(linker, "/alternatename:@Swap@8=??$swap@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@@std@@YIXAAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0@Z")
extern "C" void __fastcall Swap(Entry& a, Entry& b);
static void Set(Entry& e, long key, int object) { e.Key = key; e.Pointer.SetPItem(object < 0 ? 0 : &g_object[object]); }
#define CHECK(x) if (!(x)) { std::printf("006a2d40_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    { Entry a, b;
    for (int i = -1; i < 8; ++i) for (int j = -1; j < 8; ++j) {
        Set(a, 100 + i, i); Set(b, -200 - j, j);
        Swap(a, b);
        CHECK(a.Key == -200 - j && b.Key == 100 + i && a.Pointer.Item == (j < 0 ? 0 : &g_object[j]) && b.Pointer.Item == (i < 0 ? 0 : &g_object[i]))
        for (int k = 0; k < 8; ++k) CHECK(g_users[k] == (k == i) + (k == j))
        CHECK(g_live == 2)
        Swap(a, a);
        CHECK(a.Key == -200 - j && a.Pointer.Item == (j < 0 ? 0 : &g_object[j]) && g_live == 2)
    } }
    CHECK(g_live == 0)
    std::printf("006a2d40_TEST PASS\n");
    return 0;
}
