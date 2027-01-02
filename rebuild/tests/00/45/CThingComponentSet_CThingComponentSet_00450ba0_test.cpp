// Behaviour test of 0x00450BA0, CThingComponentSet::~CThingComponentSet, run on the row's own object.
// Expected from the code of Fable.exe: the entries are given back with delete[], the pointer and the size byte become 0. No other byte changes.
#include <stdio.h>
#include <string.h>
static int g_frees; static void* g_freed; static char g_object[16];
void __cdecl operator delete[](void* p) { ++g_frees; g_freed = p; if (*(void**)(g_object + 4) != p || g_object[8] == 0) g_frees = 100; }   // both are cleared only afterwards
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CThingComponentSet@@QAE@XZ")
int main()
{
    int fails = 0; static char entries[8];
    for (int run = 0; run < 2; ++run) {   // delete[] gets a null pointer too
        memset(g_object, 0x5B, sizeof g_object); *(void**)(g_object + 4) = run ? entries : 0; g_frees = 0; Function(g_object + 4);
        if (g_frees != 1 || g_freed != (run ? entries : 0)) { ++fails; printf("run %d: freed %d times, %p\n", run, g_frees, g_freed); }
        for (int i = 0; i < 16; ++i) if (g_object[i] != (i >= 4 && i < 9 ? 0 : 0x5B)) { ++fails; printf("run %d: byte %d is %d\n", run, i, g_object[i]); }
    }
    printf(fails ? "FAIL\n" : "00450ba0_TEST PASS\n"); return fails ? 1 : 0;
}
