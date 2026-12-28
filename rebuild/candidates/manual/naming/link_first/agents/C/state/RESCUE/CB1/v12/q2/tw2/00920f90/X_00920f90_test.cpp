// Behaviour test for 0x00920F90, vector<C3DVector>::_M_allocate_and_copy<C3DVector*>, linked with the row's object: a block for n vectors and a copy of the range in it; no block for 0.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
static char g_log[256]; static int g_watch = 0; static size_t g_used = 0;
static unsigned long g_pool[0x4000];
struct Triple { float X, Y, Z; };                                       // C3DVector has 12 bytes
struct Vector { Triple* first; Triple* last; Triple* end; };
static Triple g_block[8], g_old[8];
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { sprintf(g_log + strlen(g_log), "malloc %u; ", (unsigned)size); return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void* p) { if (g_watch) sprintf(g_log + strlen(g_log), "free %s; ", p == g_old ? "the old block" : "another block"); }
extern "C" Triple* __fastcall Copy(Vector* self, int, unsigned n, Triple* first, Triple* last);
#pragma comment(linker, "/alternatename:@Copy@20=??$_M_allocate_and_copy@PAVC3DVector@@@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEPAVC3DVector@@IPAV2@0@Z")
static int Try(unsigned n, int count, const char* log)
{
    static Vector v = { g_old, g_old + 1, g_old + 2 }; Vector was = v; int i;
    for (i = 0; i < 8; ++i) { g_old[i].X = 100.0f + i; g_old[i].Y = i * 0.5f; g_old[i].Z = -7.0f * i; } memset(g_block, 0x5a, sizeof g_block);
    g_log[0] = 0; g_watch = 1; Triple* r = Copy(&v, 0, n, g_old + 2, g_old + 2 + count); g_watch = 0;
    if (r != (n ? g_block : 0) || strcmp(g_log, log) != 0 || memcmp(&v, &was, sizeof v) != 0 || memcmp(g_block, g_old + 2, count * 12) != 0) return 0;
    for (i = count * 12; i < (int)sizeof g_block; ++i) if (((unsigned char*)g_block)[i] != 0x5a) return 0;
    return 1;
}

int main()
{
    if (!Try(5, 3, "malloc 60; ")) return Fail("three in a block for five", 0);
    if (!Try(1, 1, "malloc 12; ")) return Fail("one", 0);
    if (!Try(2, 0, "malloc 24; ")) return Fail("an empty range", 0);
    if (!Try(0, 0, "")) return Fail("nothing", 0);
    printf("00920f90_TEST PASS\n");
    return 0;
}
