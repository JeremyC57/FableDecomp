// Links the row object: the copy constructor of NPlayerTargeting::CTargetPoint: a new pointer to the same thing, the other five words copied.
#include <stdio.h>
#include <string.h>
#include <new>
class CBaseObject;
class CThing;
class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item); CBaseObject* Item; };
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: virtual ~CIntelligentPointer() {} };
static int g_made, g_destroyed, g_get, g_set; static const void* g_gone[16]; static CBaseObject* g_goneItem; static unsigned long g_baseTable;
CBaseIntelligentPointer::CBaseIntelligentPointer() { ++g_made; Item = 0; g_baseTable = *(unsigned long*)this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_goneItem = Item; if (g_destroyed < 16) g_gone[g_destroyed] = this; ++g_destroyed; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++g_get; return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { ++g_set; Item = item; }

namespace NPlayerTargeting { class CTargetPoint { public: CTargetPoint(const CTargetPoint& other); unsigned long words[7]; }; }
#define CHECK(x) if (!(x)) { printf("00806ae0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long source[7] = { 0x11111111, 0x01230000, 2, 0x3f800000, 0x40000000, 0x40400000, 9 }, place[9], before[7];
    memset(place, 0xCD, sizeof place); memcpy(before, source, sizeof before);
    { CIntelligentPointer<CThing> pointer; g_made = g_destroyed = 0; }
    g_destroyed = g_get = g_set = 0;
    void* made = new (place) NPlayerTargeting::CTargetPoint(*(const NPlayerTargeting::CTargetPoint*)source);
    CHECK(made == place && g_made == 1 && g_get == 1 && g_set == 1 && g_destroyed == 0)
    CHECK(place[0] != g_baseTable && place[0] != 0x11111111 && place[0] != 0xCDCDCDCD && memcmp(place + 1, source + 1, 24) == 0)
    CHECK(place[7] == 0xCDCDCDCD && place[8] == 0xCDCDCDCD && memcmp(source, before, sizeof before) == 0)
    printf("00806ae0_TEST PASS\n");
    return 0;
}
