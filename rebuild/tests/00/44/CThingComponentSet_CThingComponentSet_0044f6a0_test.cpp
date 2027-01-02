// Behaviour test of 0x0044F6A0, CSmallVector<CThingComponentSet::CEntry, 8>::~CSmallVector, run on the row's own object.
// Expected from the code of Fable.exe: the block goes back with delete[], a null pointer too, while the pointer and the size still stand; then both become 0. No other byte changes.
#include <malloc.h>
#include <stdio.h>
#include <string.h>
static int g_frees; static void* g_freed; static char g_object[16];
void __cdecl operator delete[](void* p) { ++g_frees; g_freed = p; if (*(void**)(g_object + 4) != p || g_object[8] == 0) g_frees = 100; }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAE@XZ")
int main()
{
    int fails = 0; static char block[8];
    for (int run = 0; run < 2; ++run) {
        memset(g_object, 0x5B, sizeof g_object); *(void**)(g_object + 4) = run ? block : 0; g_frees = 0;
        char* level = (char*)_alloca(16); Function(g_object + 4); if (level - (char*)_alloca(16) != 16) { ++fails; printf("run %d: the stack moved\n", run); }
        if (g_frees != 1 || g_freed != (run ? block : 0)) { ++fails; printf("run %d: freed %d times, %p\n", run, g_frees, g_freed); }
        for (int i = 0; i < 16; ++i) if (g_object[i] != (i >= 4 && i < 9 ? 0 : 0x5B)) { ++fails; printf("run %d: byte %d is %d\n", run, i, g_object[i]); }
    }
    printf(fails ? "FAIL\n" : "CThingComponentSet_0044f6a0_TEST PASS\n"); return fails ? 1 : 0;
}
