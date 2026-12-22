// Behaviour of CVertexStreamFormat::~CVertexStreamFormat 0x00A5E650: the vector block is freed when there is one, then ~CBaseClass runs.
#include <stdio.h>


#define FABLE_RETAIL_CVERTEXSTREAMFORMAT_DTOR_DECL   // only declared: the row's object defines it (the compiler-generated body)
#include "engine/CVertexStreamFormat.h"

static int g_freed = 0;
static void* g_freedPtr = 0;
static int g_baseCalled = 0;

static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return; g_freed++; g_freedPtr = p; }
CBaseClass::~CBaseClass() { g_baseCalled++; }

int main()
{
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    // Case 1: vector block non-null -> free + base
    int dummy = 123;
    void* a[4] = { 0, &dummy, &dummy, &dummy };   // raw storage: no constructor, so no vtable is needed
    ((CVertexStreamFormat*)a)->CVertexStreamFormat::~CVertexStreamFormat();
    if (g_freed != 1 || g_freedPtr != &dummy || g_baseCalled != 1) {
        printf("FAIL case1\n"); return 1;
    }

    // Case 2: vector block null -> no free, base still called
    void* b[4] = { 0, 0, 0, 0 };
    ((CVertexStreamFormat*)b)->CVertexStreamFormat::~CVertexStreamFormat();
    if (g_freed != 1 || g_baseCalled != 2) {
        printf("FAIL case2\n"); return 1;
    }

    printf("ONDIE_OK\n");
    return 0;
}