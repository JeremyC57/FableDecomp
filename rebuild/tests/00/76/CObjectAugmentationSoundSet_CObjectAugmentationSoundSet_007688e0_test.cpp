// Behaviour test of 0x007688E0, std::__default_constructed_aux<CObjectAugmentationSoundSet>, run on the row's own object.
// Expected from the code of Fable.exe: Played is false (one byte, the three behind it stay), Sound is made from the empty text with the length -1, after that Handle is 0xFFFFFFFF.
// The place is returned. The pointer and the tag are not read.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static int g_fails; static char g_log[4000];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
struct Set { unsigned char Played, Behind[3]; void* Sound; unsigned long Handle; };
static Set g_set[3];
extern "C" void* __fastcall StubText(void* p, int, const char* text, long length)
{
    Log(p == &g_set[1].Sound && text && !*text && length == -1 && g_set[1].Played == 0 && g_set[1].Handle == 0x5A5A5A5A ? "text " : "text-wrong "); *(void**)p = &g_log; return p;
}
extern "C" void __fastcall StubEnd(void*) { Log("destructor "); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StubText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StubEnd@4")
extern "C" void* __fastcall Function(void* result, void*, void* tag);
#pragma comment(linker, "/alternatename:@Function@12=??$__default_constructed_aux@VCObjectAugmentationSoundSet@@@std@@YI?AVCObjectAugmentationSoundSet@@PAV1@ABU__false_type@0@@Z")
int main()
{
    for (unsigned long junk = 0; junk < 3; ++junk) {
        memset(g_set, 0x5A, sizeof g_set); g_log[0] = 0;
        setjmp(g_before); void* result = Function(&g_set[1], (void*)junk, (void*)~junk); setjmp(g_after); if (!Kept()) Log("registers ");
        if (strcmp(g_log, "text ") || result != &g_set[1] || g_set[1].Played != 0 || g_set[1].Behind[0] != 0x5A || g_set[1].Behind[1] != 0x5A || g_set[1].Behind[2] != 0x5A || g_set[1].Sound != &g_log || g_set[1].Handle != 0xFFFFFFFF
            || g_set[0].Handle != 0x5A5A5A5A || g_set[2].Played != 0x5A) { ++g_fails; printf("run %lu: %s\n", junk, g_log); }
    }
    printf(g_fails ? "007688e0_TEST FAIL\n" : "007688e0_TEST PASS\n"); return g_fails ? 1 : 0;
}
