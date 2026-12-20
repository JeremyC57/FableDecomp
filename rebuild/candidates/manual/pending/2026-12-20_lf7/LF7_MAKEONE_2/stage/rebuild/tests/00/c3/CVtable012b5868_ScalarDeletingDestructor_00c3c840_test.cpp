// Behaviour test for 0x00C3C840 CCodaObjectBase's scalar deleting destructor (NF432): links the row object. MakeOne (TU-local here) builds the
// object; CodaMalloc / CodaFree are defined here over a static block and
// record their calls. `delete` through the virtual destructor must free exactly the block MakeOne got, once.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CCodaObjectBase.h"
#include <stdio.h>
// LF7 (LF7_MAKEONE_2): the row's MakeOne is file-local now (anonymous namespace; it was the external ?MakeOne@@YAPAXXZ that 204
//   rows defined strongly), so this test builds the object with its own TU-local copy of the same construction (same header and
//   opt-ins as the row); the class's vtable and deleting destructor come from the header (pick-any COMDATs).
static void* MakeOne() { return new CCodaObjectBase; }
static double g_block[4]; static int g_mallocs = 0, g_frees = 0; static void* g_freed = 0;
extern "C" void* __cdecl CodaMalloc(unsigned int) { ++g_mallocs; return g_block; }
extern "C" void __cdecl CodaFree(void* p) { ++g_frees; g_freed = p; }
int main(void)
{
    CCodaObjectBase* p = (CCodaObjectBase*)MakeOne();
    int ok = (void*)p == (void*)g_block && g_mallocs == 1;
    delete p;
    ok = ok && g_frees == 1 && g_freed == (void*)g_block;
    if (ok) { printf("00c3c840_TEST PASS\n"); return 0; }
    printf("00c3c840_TEST FAIL\n");
    return 1;
}
