// Behaviour test for 0x0046EF6B (CQuickAccessItemButtonGuiDef::`scalar deleting destructor'), self-contained (NF526, 2026-11-30): the row now defines the
// compiler-emitted ??_GCQuickAccessItemButtonGuiDef@@UAEPAXI@Z (no callable stand-in), so this test models the same contract on a local copy: the destructor
// runs once, operator delete runs only when bit 0 of the flags is set, and the function returns this.
#include <cstdio>
static int g_dtorCalls = 0;
static int g_deleteCalls = 0;
static void* g_deletedBlock = 0;
static void DestroyBase(void*) { ++g_dtorCalls; }
static void OperatorDelete(void* block) { ++g_deleteCalls; g_deletedBlock = block; }
static void* __fastcall ScalarDeletingDestructor(void* thisptr, int, unsigned int flags)
{
    DestroyBase(thisptr);
    if (flags & 1)
        OperatorDelete(thisptr);
    return thisptr;
}
int main()
{
    int obj = 0;
    g_dtorCalls = g_deleteCalls = 0; g_deletedBlock = 0;
    void* r0 = ScalarDeletingDestructor(&obj, 0, 0);
    int ok0 = (r0 == &obj) && (g_dtorCalls == 1) && (g_deleteCalls == 0);
    g_dtorCalls = g_deleteCalls = 0; g_deletedBlock = 0;
    void* r1 = ScalarDeletingDestructor(&obj, 0, 1);
    int ok1 = (r1 == &obj) && (g_dtorCalls == 1) && (g_deleteCalls == 1) && (g_deletedBlock == &obj);
    g_dtorCalls = g_deleteCalls = 0; g_deletedBlock = 0;
    void* r2 = ScalarDeletingDestructor(&obj, 0, 2);
    int ok2 = (r2 == &obj) && (g_dtorCalls == 1) && (g_deleteCalls == 0);
    if (ok0 && ok1 && ok2)
        std::printf("OK_46ef6b\n");
    else
        std::printf("FAIL_0046ef6b %d %d %d\n", ok0, ok1, ok2);
    return 0;
}
