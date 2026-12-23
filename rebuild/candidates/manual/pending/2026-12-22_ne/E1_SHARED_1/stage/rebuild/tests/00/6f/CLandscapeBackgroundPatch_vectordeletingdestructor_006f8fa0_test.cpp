// Behaviour test for 0x006F8FA0, on the row's own code: the deleting destructor destroys the string at this, frees this when bit 0 of flags is set, returns this.
#include "../src/compiled/00/6f/CLandscapeBackgroundPatch_vectordeletingdestructor_006f8fa0.cpp"
#include <cstdio>
#include <cstdlib>
static int g_destroyed = 0, g_freed = 0;
static void* g_destroyedAt = 0;
static void* g_freedAt = 0;
static void* g_watched = 0;
CCharString::~CCharString() { ++g_destroyed; g_destroyedAt = this; }
void __cdecl operator delete(void* p) { if (p == g_watched) { ++g_freed; g_freedAt = p; if (g_destroyed != 3) g_freed = 99; } else std::free(p); }
static void* Call(void* object, unsigned int flags) { return ScalarDeletingDestructor_006f8fa0(object, 0, flags); }
int main()
{
    long storage[2] = { 1, 2 };
    g_watched = storage;
    if (Call(storage, 0) != storage || g_destroyed != 1 || g_destroyedAt != storage || g_freed != 0) { std::printf("006f8fa0 FAIL flags 0\n"); return 1; }
    g_destroyedAt = 0;
    if (Call(storage, 2) != storage || g_destroyed != 2 || g_destroyedAt != storage || g_freed != 0) { std::printf("006f8fa0 FAIL flags 2\n"); return 1; }
    if (Call(storage, 3) != storage || g_destroyed != 3 || g_freed != 1 || g_freedAt != storage) { std::printf("006f8fa0 FAIL flags 3\n"); return 1; }
    if (storage[0] != 1 || storage[1] != 2) { std::printf("006f8fa0 FAIL storage\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_006f8fa0_TEST PASS\n");
    return 0;
}
