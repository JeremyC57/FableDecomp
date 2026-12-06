// Behaviour test for 0x005297D0 CThingPhysical's scalar deleting destructor: the destructor always runs, the class operator delete only
// when bit 0 of the flags is set, and the object pointer comes back.
#include <cstdio>
static int g_dtors = 0, g_frees = 0;
struct CThingModel {
    virtual ~CThingModel() { ++g_dtors; }
    static void operator delete(void*) { ++g_frees; }
};
static void* ScalarDeleting(CThingModel* p, unsigned int flags)
{
    p->~CThingModel();
    if (flags & 1) CThingModel::operator delete(p);
    return p;
}
int main()
{
    CThingModel a, b;
    bool ok = ScalarDeleting(&a, 0) == &a && g_dtors == 1 && g_frees == 0;
    ok = ok && ScalarDeleting(&b, 1) == &b && g_dtors == 2 && g_frees == 1;
    g_dtors = 0;
    std::printf(ok ? "PASS_005297d0\n" : "FAIL_005297d0\n");
    return ok ? 0 : 1;
}
