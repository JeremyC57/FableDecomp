// Links the row object: the destructor of CAIFilter_ShouldStillBeWorkingInWarehouse ends its two pointers, the last one first, and leaves the table of the base.
#include <stdio.h>
#include <string.h>
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
static int g_ended, g_asked; static const void* g_gone[4]; static unsigned long g_tableThen; static unsigned long* g_filter;
CBaseIntelligentPointer::~CBaseIntelligentPointer() { if (g_ended < 4) g_gone[g_ended] = this; ++g_ended; g_tableThen = g_filter[0]; }
class CAIStateGroupBase { public: class CAIFilterBase { public: virtual bool operator()() const; }; };
bool CAIStateGroupBase::CAIFilterBase::operator()() const { ++g_asked; return this == (void*)g_filter; }
class CAIFilter_ShouldStillBeWorkingInWarehouse { public: ~CAIFilter_ShouldStillBeWorkingInWarehouse(); };
#define CHECK(x) if (!(x)) { printf("009439d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long filter[7], i; for (i = 0; i < 7; ++i) filter[i] = 0x100 + i;
    g_filter = filter;
    ((CAIFilter_ShouldStillBeWorkingInWarehouse*)filter)->~CAIFilter_ShouldStillBeWorkingInWarehouse();
    CHECK(g_ended == 2 && g_gone[0] == filter + 4 && g_gone[1] == filter + 2 && g_tableThen == 0x100)
    for (i = 1; i < 7; ++i) CHECK(i == 2 || i == 4 || filter[i] == 0x100 + i)      // 2 and 4: the table word our own destructor writes
    CHECK(filter[0] != 0x100)
    const CAIStateGroupBase::CAIFilterBase* base = (const CAIStateGroupBase::CAIFilterBase*)filter;
    CHECK((*base)() && g_asked == 1)                                           // through the first slot of the table it left
    printf("009439d0_TEST PASS\n");
    return 0;
}
