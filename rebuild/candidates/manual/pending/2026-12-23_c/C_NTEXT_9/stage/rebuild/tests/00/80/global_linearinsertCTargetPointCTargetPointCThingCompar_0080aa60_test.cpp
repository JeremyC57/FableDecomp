// Links the row object: std::__linear_insert over target points: before the first one the run moves up, else the unguarded insert goes on.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CThing;
class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item); CBaseObject* Item; };
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: virtual ~CIntelligentPointer() {} };
static int g_made, g_destroyed, g_get, g_set; static const void* g_gone[16]; static CBaseObject* g_goneItem; static unsigned long g_baseTable;
CBaseIntelligentPointer::CBaseIntelligentPointer() { ++g_made; Item = 0; g_baseTable = *(unsigned long*)this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_goneItem = Item; if (g_destroyed < 16) g_gone[g_destroyed] = this; ++g_destroyed; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++g_get; return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { ++g_set; Item = item; }

namespace NPlayerTargeting { class CTargetPoint { public: unsigned long words[7]; }; }
using NPlayerTargeting::CTargetPoint;

class CThingCompare_BestForTargeting2 { public: CThingCompare_BestForTargeting2() {} CThingCompare_BestForTargeting2(const CThingCompare_BestForTargeting2& other);
    bool operator()(const CTargetPoint& a, const CTargetPoint& b) const; unsigned long words[13]; };
static int g_copies, g_compares, g_inserts, g_wrong; static bool g_before; static CTargetPoint *g_first, *g_last;
CThingCompare_BestForTargeting2::CThingCompare_BestForTargeting2(const CThingCompare_BestForTargeting2& other) { ++g_copies; memcpy(words, other.words, sizeof words); }
bool CThingCompare_BestForTargeting2::operator()(const CTargetPoint& a, const CTargetPoint& b) const
{
    ++g_compares;
    if (&b != g_first || a.words[1] != 501 || a.words[6] != 506 || words[0] != 70 || words[12] != 82) ++g_wrong;
    return g_before;
}
namespace std {
template<class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C comp);
template<class I, class T, class C> void __fastcall __unguarded_linear_insert(I last, T value, C comp)
{
    ++g_inserts;
    if (value.words[0] == g_baseTable || last != g_last || comp.words[0] != 70 || comp.words[12] != 82) ++g_wrong;
    for (int k = 1; k < 7; ++k) if (value.words[k] != (unsigned long)(500 + k)) ++g_wrong;
}
template void __fastcall __unguarded_linear_insert<CTargetPoint*, CTargetPoint, CThingCompare_BestForTargeting2>(CTargetPoint*, CTargetPoint, CThingCompare_BestForTargeting2);
}
#define CHECK(x) if (!(x)) { printf("0080aa60_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    { CIntelligentPointer<CThing> pointer; }
    CTargetPoint list[5], value; CThingCompare_BestForTargeting2 comp; int i, k;
    for (i = 0; i < 5; ++i) for (k = 0; k < 7; ++k) list[i].words[k] = 100 * i + k;
    for (k = 0; k < 7; ++k) value.words[k] = 500 + k;
    for (k = 0; k < 13; ++k) comp.words[k] = 70 + k;
    g_first = list; g_last = list + 3; g_made = g_destroyed = g_copies = 0;
    std::__linear_insert(list, list + 3, value, comp);
    CHECK(g_compares == 1 && g_inserts == 1 && g_wrong == 0 && g_made == 1 && g_destroyed == 1 && g_goneItem == (CBaseObject*)501 && g_copies == 2)
    for (i = 0; i < 5; ++i) for (k = 0; k < 7; ++k) CHECK(list[i].words[k] == (unsigned long)(100 * i + k))
    g_before = true; g_goneItem = 0; g_made = g_destroyed = g_copies = 0;
    std::__linear_insert(list, list + 3, value, comp);
    CHECK(g_compares == 2 && g_inserts == 1 && g_wrong == 0 && g_made == 0 && g_destroyed == 1 && g_goneItem == (CBaseObject*)501 && g_copies == 1)
    for (i = 0; i < 5; ++i) for (k = 0; k < 7; ++k)
        CHECK(list[i].words[k] == (unsigned long)(k == 0 || i == 4 ? 100 * i + k : i == 0 ? 500 + k : 100 * (i - 1) + k))
    printf("0080aa60_TEST PASS\n");
    return 0;
}
