// Behaviour test for 0x005298C0 CThingGameObject's scalar deleting destructor: the destructor always runs, the class operator delete only
// when bit 0 of the flags is set, and the object pointer comes back. Prints the row's registered pass pattern.
#include <cstdio>
static int g_dtors = 0, g_frees = 0;
struct CThingGameObjectModel {
    virtual ~CThingGameObjectModel() { ++g_dtors; }
    static void operator delete(void*) { ++g_frees; }
};
static void* ScalarDeleting(CThingGameObjectModel* p, unsigned int flags)
{
    p->~CThingGameObjectModel();
    if (flags & 1) CThingGameObjectModel::operator delete(p);
    return p;
}
int main()
{
    CThingGameObjectModel a, b;
    bool ok = ScalarDeleting(&a, 0) == &a && g_dtors == 1 && g_frees == 0;
    ok = ok && ScalarDeleting(&b, 1) == &b && g_dtors == 2 && g_frees == 1;
    if (!ok) { std::printf("VECDELDTOR_FAIL\n"); return 1; }
    std::printf("VECDELDTOR_OK\n");
    return 0;
}
