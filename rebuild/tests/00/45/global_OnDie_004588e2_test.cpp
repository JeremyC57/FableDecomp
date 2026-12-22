#include "rebuild_abi.h"
#include <cstdio>

// The row's object defines DestroyCCombatSequenceDef, whose only content is a qualified call of the destructor under test. The class itself is only named
// here, so no copy of the destructor comes from this file.
class CCombatSequenceDef;
void DestroyCCombatSequenceDef(CCombatSequenceDef* def);

static int g_freed = 0;
static int g_based = 0;
static void* g_freed_ptr = 0;
static void* g_base_this = 0;

static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return; g_freed++; g_freed_ptr = p; }
class CParentDefClassBase {
public:
    virtual ~CParentDefClassBase();
};
CParentDefClassBase::~CParentDefClassBase()
{
    g_based++; g_base_this = this;
}

int main()
{
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    static int buf[0x40];
    CCombatSequenceDef* a = (CCombatSequenceDef*)buf;
    void** storage = (void**)((char*)a + 0x54);                          // start pointer of the member vector

    // the member vector holds storage: it is freed, then the base destructor runs on the same object
    *storage = (void*)0x1234;
    DestroyCCombatSequenceDef(a);
    int c1 = (g_freed == 1 && g_freed_ptr == (void*)0x1234 && g_based == 1 && g_base_this == (void*)a);

    // no storage: no free, the base destructor still runs
    *storage = 0; g_freed = 0; g_based = 0;
    DestroyCCombatSequenceDef(a);
    int c2 = (g_freed == 0 && g_based == 1);

    if (c1 && c2)
        printf("OK_004588e2\n");
    else
        printf("FAIL_004588e2 c1=%d c2=%d\n", c1, c2);
    return 0;
}
