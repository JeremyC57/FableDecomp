#include <stdio.h>
#include <stdlib.h>
// Behaviour test for ??_GCThingObject@@UAEPAXI@Z (0x00704280, agent BEH27): the implicit destructor (PDef release, then the base
// destructor) and CThing::operator delete only when bit 0 of the flags is set; returns this.
static int g_released = 0, g_bases = 0, g_frees = 0, g_order = 0, g_baseOrder = 0, g_releaseOrder = 0;
struct CDefPointerModel { int* p; ~CDefPointerModel() { if (p) { ++g_released; g_releaseOrder = ++g_order; p = 0; } } };
class CThingGameObject { public:
    virtual ~CThingGameObject() { ++g_bases; g_baseOrder = ++g_order; }
    static void* operator new(size_t size) { return malloc(size); }
    static void operator delete(void* p) { ++g_frees; free(p); }
};
class CThingObject : public CThingGameObject { public:
    CDefPointerModel PDef; long DieOffTimer; bool DiesOff;
};
static int g_def = 0;
int main()
{
    CThingObject* p = new CThingObject; p->PDef.p = &g_def;
    CThingGameObject* b = p;
    delete b;
    { CThingObject local; local.PDef.p = &g_def; }
    int ok = g_released == 2 && g_bases == 2 && g_frees == 1 && g_releaseOrder < g_baseOrder;
    if (ok) printf("VDD_PARITY_OK\n"); else printf("VDD_FAIL r=%d b=%d f=%d\n", g_released, g_bases, g_frees);
    return ok ? 0 : 1;
}
