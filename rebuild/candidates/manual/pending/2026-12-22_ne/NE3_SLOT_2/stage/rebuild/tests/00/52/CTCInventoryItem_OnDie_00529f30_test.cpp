// Behaviour of NThingManager::CEntityRuntimePersistence::CEntityScriptInfo::~CEntityScriptInfo 0x00529F30: SaveData's block is freed when there is one,
// then the string Script is destroyed.
#include <cstdio>
static int g_freed = 0, g_baseCalled = 0;
static void* g_lastFreed = 0; static void* g_string = 0;
class CCharString { public: void* Data; ~CCharString(); };
namespace NThingManager {
class CEntityRuntimePersistence { public:
    class CEntityScriptInfo { public:
        ~CEntityScriptInfo();           // only declared: the row's object defines it (the compiler-generated body)
    };
};
}
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo CEntityScriptInfo;

static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return; g_freed++; g_lastFreed = p; }
CCharString::~CCharString() { g_baseCalled++; g_string = this; }

int main()
{
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    int dummy = 0x1234;

    // Case 1: SaveData has a block -> free + the string destructor
    void* a[6] = { 0, &dummy, &dummy, &dummy, 0, 0 };
    ((CEntityScriptInfo*)a)->~CEntityScriptInfo();
    bool c1 = (g_freed == 1) && (g_lastFreed == &dummy) && (g_baseCalled == 1) && (g_string == a);

    // Case 2: no block -> no free, still the string destructor
    void* b[6] = { 0, 0, 0, 0, 0, 0 };
    ((CEntityScriptInfo*)b)->~CEntityScriptInfo();
    bool c2 = (g_freed == 1) && (g_baseCalled == 2) && (g_string == b);

    if (c1 && c2) { printf("ONDIE_OK\n"); return 0; }
    printf("ONDIE_FAIL freed=%d base=%d\n", g_freed, g_baseCalled);
    return 1;
}
