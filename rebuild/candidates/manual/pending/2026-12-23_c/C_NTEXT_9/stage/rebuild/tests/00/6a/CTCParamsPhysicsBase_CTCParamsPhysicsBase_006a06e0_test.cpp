// Links the row object: CTCParamsPhysicsBase keeps the position at +0x04 and the two axes at +0x10; its table destroys through CBaseClassNonCopyable.
#include <stdio.h>
#include <string.h>
#include <new>
class C3DVector; class CRightHandedSet;
class __declspec(novtable) CBaseClassNonCopyable { protected: CBaseClassNonCopyable(); virtual ~CBaseClassNonCopyable(); };
static int g_made, g_gone, g_freed; static const void *g_madeAt, *g_goneAt;
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_made; g_madeAt = this; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_gone; g_goneAt = this; }
void operator delete(void*) { ++g_freed; }
class CTCParamsPhysicsBase { public: CTCParamsPhysicsBase(const C3DVector& position, const CRightHandedSet& rhs); };
class CCaller { public: void* Call(unsigned int flags) { return (this->*(*(TSlot**)this)[0])(flags); } typedef void* (CCaller::*TSlot)(unsigned int); };
#define CHECK(x) if (!(x)) { printf("006a06e0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long params[12], position[3] = { 0x3f800000, 0x7fc12345, 3 }, axes[6] = { 4, 5, 6, 7, 8, 0xffc00001 };
    for (int i = 0; i < 12; ++i) params[i] = 0xCDCDCDCD;
    new (params) CTCParamsPhysicsBase(*(const C3DVector*)position, *(const CRightHandedSet*)axes);
    CHECK(g_made == 1 && g_madeAt == params && params[0] != 0xCDCDCDCD)
    CHECK(memcmp(params + 1, position, 12) == 0 && memcmp(params + 4, axes, 24) == 0 && params[10] == 0xCDCDCDCD && params[11] == 0xCDCDCDCD)
    CHECK(((CCaller*)params)->Call(0) == params && g_gone == 1 && g_goneAt == params && g_freed == 0)
    CHECK(((CCaller*)params)->Call(1) == params && g_gone == 2 && g_freed == 1)
    printf("006a06e0_TEST PASS\n");
    return 0;
}
