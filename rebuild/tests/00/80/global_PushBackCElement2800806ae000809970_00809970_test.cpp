// Links the row object: std::vector<NPlayerTargeting::CTargetPoint>::push_back: a copy at the end, a larger block when it is full.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
namespace std { template<class T> class allocator; template<class T, class A = allocator<T> > class vector { public: void push_back(const T& value); T *first, *last, *end; }; }
#define CHECK(x) if (!(x)) { printf("00809970_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    { CIntelligentPointer<CThing> pointer; }
    std::vector<CTargetPoint> list; CTargetPoint point; int i, k;
    list.first = list.last = (CTargetPoint*)malloc(2 * sizeof(CTargetPoint)); list.end = list.first + 2; CTargetPoint* block = list.first;
    memset(block, 0xCD, 2 * sizeof(CTargetPoint));
    for (i = 0; i < 2; ++i) {
        for (k = 0; k < 7; ++k) point.words[k] = 100 * i + k;
        g_made = g_destroyed = g_set = 0;
        list.push_back(point);
        CHECK(list.first == block && list.last == block + i + 1 && list.end == block + 2 && g_made == 1 && g_set == 1 && g_destroyed == 0)
    }
    for (k = 0; k < 7; ++k) point.words[k] = 200 + k;
    g_made = g_destroyed = 0;
    list.push_back(point);                                                    // full: three entries in a new block, the old two ended
    CHECK(list.last == list.first + 3 && list.end - list.first >= 3 && g_made == 3 && g_destroyed == 2)
    for (i = 0; i < 3; ++i) for (k = 1; k < 7; ++k) CHECK(list.first[i].words[k] == (unsigned long)(100 * i + k))
    printf("00809970_TEST PASS\n");
    return 0;
}
