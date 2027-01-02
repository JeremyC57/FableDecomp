// Behaviour test of 0x007685D0, the copy constructor of CObjectAugmentationSoundSet, run on the row's own object.
// Expected from the code of Fable.exe: Played is copied (one byte, the three behind it stay), Sound is made as a copy of the other Sound, after that Handle is copied.
// The other set stays. The place is returned.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static int g_fails; static char g_log[4000];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
struct Set { unsigned char Played, Behind[3]; void* Sound; unsigned long Handle; };
static Set g_set[3], g_other[3];
extern "C" void* __fastcall StubCopy(void* p, int, const void* other)
{
    Log(p == &g_set[1].Sound && other == &g_other[1].Sound && g_set[1].Played == g_other[1].Played && g_set[1].Handle == 0x5A5A5A5A ? "copy " : "copy-wrong "); *(void**)p = &g_log; return p;
}
extern "C" void __fastcall StubEnd(void*) { Log("destructor "); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StubCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StubEnd@4")
extern "C" void* __fastcall Function(void* self, int, const void* other);
#pragma comment(linker, "/alternatename:@Function@12=??0CObjectAugmentationSoundSet@@QAE@ABV0@@Z")
int main()
{
    static const unsigned long handles[4] = { 0, 1, 0xFFFFFFFF, 0x80000000 };
    for (int run = 0; run < 8; ++run) {
        memset(g_set, 0x5A, sizeof g_set); memset(g_other, 0xA6, sizeof g_other); g_other[1].Played = (unsigned char)(run & 1); g_other[1].Sound = &g_fails; g_other[1].Handle = handles[run >> 1]; g_log[0] = 0;
        Set before[3]; memcpy(before, g_other, sizeof before);
        setjmp(g_before); void* result = Function(&g_set[1], 0, &g_other[1]); setjmp(g_after); if (!Kept()) Log("registers ");
        if (strcmp(g_log, "copy ") || result != &g_set[1] || g_set[1].Played != (run & 1) || g_set[1].Behind[0] != 0x5A || g_set[1].Behind[1] != 0x5A || g_set[1].Behind[2] != 0x5A || g_set[1].Sound != &g_log || g_set[1].Handle != handles[run >> 1]
            || memcmp(before, g_other, sizeof before) || g_set[0].Handle != 0x5A5A5A5A || g_set[2].Played != 0x5A) { ++g_fails; printf("run %d: %s\n", run, g_log); }
    }
    printf(g_fails ? "007685d0_TEST FAIL\n" : "007685d0_TEST PASS\n"); return g_fails ? 1 : 0;
}
