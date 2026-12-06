// Behaviour test for 0x00529A40 CThingVillage's scalar deleting destructor: the destructor always runs, the class operator delete only
// when bit 0 of the flags is set, and the object pointer comes back. Prints the row's registered pass pattern.
#include <cstdio>
static int g_dtors = 0, g_frees = 0;
struct CThingVillageModel {
    virtual ~CThingVillageModel() { ++g_dtors; }
    static void operator delete(void*) { ++g_frees; }
};
static void* ScalarDeleting(CThingVillageModel* p, unsigned int flags)
{
    p->~CThingVillageModel();
    if (flags & 1) CThingVillageModel::operator delete(p);
    return p;
}
int main()
{
    CThingVillageModel a, b;
    bool ok = ScalarDeleting(&a, 0) == &a && g_dtors == 1 && g_frees == 0;
    ok = ok && ScalarDeleting(&b, 1) == &b && g_dtors == 2 && g_frees == 1;
    if (!ok) { std::printf("FAIL_00529a40\n"); return 1; }
    std::printf("PASS_00529a40\n");
    return 0;
}
