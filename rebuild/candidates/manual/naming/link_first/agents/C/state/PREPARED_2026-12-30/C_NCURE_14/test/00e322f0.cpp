// Links the row's object: the scalar deleting destructor of NScript::CV_AmbushScamScript. The destructor in the object ends the five strings at +0x80 (the last one first), gives the timer at +0x7C back to the script
// game (table entry 88) and ends the script base; then operator delete when bit 0 of the flags is set. What it calls is bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned long g_mem[0x40]; static char g_log[16]; static int g_logs = 0; static void Log(char c) { if (g_logs < 15) g_log[g_logs++] = c; g_log[g_logs] = 0; }
static void* g_table[100]; static struct { void** Table; } g_game = { g_table }; extern "C" void* g_dst; void* g_dst = &g_game;
extern "C" void __fastcall StringGone(unsigned long* self, int) { int i = (int)(self - &g_mem[2 + 0x20]); CHECK(i >= 0 && i < 5); Log((char)('0' + i)); }
static void __fastcall GiveTimer(void* self, int, unsigned long timer) { CHECK(self == &g_game && timer == 0x1234); Log('T'); }
static void __fastcall Wrong(void*, int, unsigned long) { CHECK(!"table entry"); }
extern "C" void __fastcall BaseGone(void* self, int) { CHECK(self == &g_mem[2]); Log('B'); }
void __cdecl operator delete(void* p) { CHECK(p == &g_mem[2]); Log('F'); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCV_AmbushScamScript@NScript@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_dst")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?OnPersist@CV_AmbushScamScript@NScript@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Init@CV_AmbushScamScript@NScript@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Main@CV_AmbushScamScript@NScript@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?RegisterMain@CV_AmbushScamScript@NScript@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Never")
int main()
{
    int f, i; static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0xFFFFFFFF }; for (i = 0; i < 100; ++i) g_table[i] = (void*)Wrong; g_table[88] = (void*)GiveTimer; g_mem[2 + 0x1F] = 0x1234;
    for (f = 0; f < 6; ++f) { g_logs = 0; CHECK(Row(&g_mem[2], 0, flags[f]) == &g_mem[2]); CHECK(std::strcmp(g_log, flags[f] & 1 ? "43210TBF" : "43210TB") == 0); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00e322f0_TEST PASS\n");
    return 0;
}
