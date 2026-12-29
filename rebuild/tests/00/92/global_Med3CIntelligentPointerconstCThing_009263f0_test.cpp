// Links the row object: std::__median over CIntelligentPointer<const CThing>: every order of three things gives the middle one; the comparator takes copies.
#include <stdio.h>
#include <string.h>
class CThing { public: int key; };
class CBaseObject;
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item);
    CBaseObject* Item;
};
static int g_made, g_gone, g_compared;
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { ++g_made; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_gone; Item = 0; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Item = item; }
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer() {}
    CIntelligentPointer(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); }
};
typedef CIntelligentPointer<const CThing> TThingPointer;
typedef bool (__fastcall* TThingCompare)(TThingPointer, TThingPointer);
static void* g_table; static int g_foreign;                                   // the copies must carry the table of the instance
static bool __fastcall Less(TThingPointer a, TThingPointer b)
{
    ++g_compared; if (*(void**)&a != g_table || *(void**)&b != g_table) ++g_foreign;
    return ((const CThing*)a.GetPItem())->key < ((const CThing*)b.GetPItem())->key;
}
namespace std { template<class T, class C> const T& __fastcall __median(const T&, const T&, const T&, C); }
#define CHECK(x) if (!(x)) { printf("009263f0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static const int order[7][5] = { {0,1,2, 1,2}, {0,2,1, 2,3}, {1,0,2, 0,2}, {1,2,0, 0,3}, {2,0,1, 2,3}, {2,1,0, 1,3}, {1,1,1, 0,0} };
    TThingPointer plain; g_table = *(void**)&plain;
    CThing things[3] = { { 1 }, { 2 }, { 3 } };
    for (int i = 0; i < 6; ++i) {
        TThingPointer p[3];
        for (int j = 0; j < 3; ++j) p[j].SetPItem((CBaseObject*)&things[order[i][j]]);
        g_made = g_gone = g_compared = 0;
        const TThingPointer& middle = std::__median(p[0], p[1], p[2], (TThingCompare)Less);
        CHECK(middle.GetPItem() == (CBaseObject*)&things[1] && &middle >= p && &middle < p + 3)
        CHECK(g_compared >= 2 && g_compared <= 3 && g_made == 2 * g_compared && g_gone == g_made)
    }
    TThingPointer same[3];
    for (int k = 0; k < 3; ++k) same[k].SetPItem((CBaseObject*)&things[0]);
    CHECK(&std::__median(same[0], same[1], same[2], (TThingCompare)Less) == &same[1] && g_foreign == 0)
    printf("009263f0_TEST PASS\n");
    return 0;
}
