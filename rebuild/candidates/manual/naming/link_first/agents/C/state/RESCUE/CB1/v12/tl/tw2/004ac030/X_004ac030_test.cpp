// Behaviour test for 0x004AC030, the constructor of list<CThing*> from an allocator, linked with the row's object: one header node of 12 bytes
// that points to itself both ways. malloc is the test's own, so the number and the size of the allocations are seen.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long g_block[16], g_before[16];
static unsigned long g_pool[0x4000];
static size_t g_used = 0, g_size = 0;
static int g_watch = 0, g_steps = 0, g_frees = 0;

extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { ++g_steps; g_size = size; return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;               // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void*) { if (g_watch) ++g_frees; }
static int Fail(const char* what) { printf("FAIL %s\n", what); return 1; }

extern "C" void* __fastcall Construct(void* self, int, const void* allocator);
#pragma comment(linker, "/alternatename:@Construct@12=??0?$list@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@QAE@ABV?$allocator@PAVCThing@@@1@@Z")

int main()
{
    unsigned long list[3] = { 0x11111111, 0x22222222, 0x33333333 };
    char allocator = 0x7e;
    memset(g_block, 0x5a, sizeof g_block); memcpy(g_before, g_block, sizeof g_block);
    g_watch = 1;
    void* result = Construct(list, 0, &allocator);
    g_watch = 0;
    if (result != list) return Fail("result");
    if (g_steps != 1 || g_frees != 0) return Fail("number of allocations");
    if (g_size != 12) return Fail("size of the node");
    if (list[0] != (unsigned long)g_block) return Fail("header");
    if (g_block[0] != (unsigned long)g_block || g_block[1] != (unsigned long)g_block) return Fail("links of the empty list");
    if (memcmp(g_block + 2, g_before + 2, sizeof g_block - 8) != 0) return Fail("write behind the links");   // the value of the header stays as it is
    if (list[1] != 0x22222222 || list[2] != 0x33333333 || allocator != 0x7e) return Fail("write outside the list");
    puts("LIST_SENTINEL_CTOR_004ac030_PASS");
    return 0;
}
