// Behaviour test of 0x007F3DE0, NBBBMaths::CLinearSpline::~CLinearSpline, run on the row's own object.
// Expected from the code of Fable.exe: the block at +0x0C goes back first, then the block at +0x00; a null pointer is not given back. Nothing else is read or changed.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static char g_blocks[2][16]; static char g_log[20]; static bool g_on; static int g_fails;
extern "C" void __cdecl free(void* p)   // 1 = the control points, 2 = the processed points
{
    if (!g_on) return; int n = (int)strlen(g_log); if (n < 18) { g_log[n] = p == g_blocks[0] ? '1' : p == g_blocks[1] ? '2' : '?'; g_log[n + 1] = 0; }
}
void __cdecl operator delete(void*) { if (g_on) ++g_fails; }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CLinearSpline@NBBBMaths@@QAE@XZ")
int main()
{
    static const char* const want[4] = { "", "1", "2", "21" };
    for (int run = 0; run < 4; ++run) {
        unsigned long words[8], before[8]; memset(words, 0x5A, sizeof words); words[1] = run & 1 ? (unsigned long)g_blocks[0] : 0; words[4] = run & 2 ? (unsigned long)g_blocks[1] : 0; memcpy(before, words, sizeof words); g_log[0] = 0;
        char* level = (char*)_alloca(16); g_on = true; Function(&words[1]); g_on = false; if (level - (char*)_alloca(16) != 16) ++g_fails;
        if (strcmp(g_log, want[run]) || memcmp(words, before, sizeof words)) { ++g_fails; printf("run %d: %s\n", run, g_log); }
    }
    printf(g_fails ? "007f3de0_TEST FAIL\n" : "007f3de0_TEST PASS\n"); return g_fails ? 1 : 0;
}
