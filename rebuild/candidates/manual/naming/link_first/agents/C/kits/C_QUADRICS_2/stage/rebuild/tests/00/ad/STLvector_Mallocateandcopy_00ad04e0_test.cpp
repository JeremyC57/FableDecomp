// Behaviour test for 0x00AD04E0, vector<COptimisedVertex::CGroup>::_M_allocate_and_copy<CGroup*>, linked with the row's object: a block for n groups and a copy of the range in it; no block for 0.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
static char g_log[256]; static int g_watch = 0; static size_t g_used = 0;
static unsigned long g_pool[0x4000];
struct Group { unsigned long Bone; float Weight; };                     // COptimisedVertex::CGroup has 8 bytes
struct Vector { Group* first; Group* last; Group* end; };
static Group g_block[8], g_old[8];
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { sprintf(g_log + strlen(g_log), "malloc %u; ", (unsigned)size); return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void* p) { if (g_watch) sprintf(g_log + strlen(g_log), "free %s; ", p == g_old ? "the old block" : "another block"); }
extern "C" Group* __fastcall Copy(Vector* self, int, unsigned n, Group* first, Group* last);
#pragma comment(linker, "/alternatename:@Copy@20=??$_M_allocate_and_copy@PAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@@?$vector@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@IAEPAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@IPAV234@0@Z")
static int Try(unsigned n, int count, const char* log)
{
    static Vector v = { g_old, g_old + 1, g_old + 2 }; Vector was = v; int i;
    for (i = 0; i < 8; ++i) { g_old[i].Bone = 100 + i; g_old[i].Weight = i * 0.5f; } memset(g_block, 0x5a, sizeof g_block);
    g_log[0] = 0; g_watch = 1; Group* r = Copy(&v, 0, n, g_old + 2, g_old + 2 + count); g_watch = 0;
    if (r != (n ? g_block : 0) || strcmp(g_log, log) != 0 || memcmp(&v, &was, sizeof v) != 0 || memcmp(g_block, g_old + 2, count * 8) != 0) return 0;
    for (i = count * 8; i < (int)sizeof g_block; ++i) if (((unsigned char*)g_block)[i] != 0x5a) return 0;
    return 1;
}

int main()
{
    if (!Try(5, 3, "malloc 40; ")) return Fail("three in a block for five", 0);
    if (!Try(1, 1, "malloc 8; ")) return Fail("one", 0);
    if (!Try(2, 0, "malloc 16; ")) return Fail("an empty range", 0);
    if (!Try(0, 0, "")) return Fail("nothing", 0);
    printf("00ad04e0_TEST PASS\n");
    return 0;
}
