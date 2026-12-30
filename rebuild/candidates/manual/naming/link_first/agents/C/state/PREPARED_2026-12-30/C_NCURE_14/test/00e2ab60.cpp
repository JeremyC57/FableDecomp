// Links the row's object: CV_AmbushScamScript::CV_AmbushScamScript(data, game). The script base first, then the game at +0x40, the data at +0x44, the class's vtable, a timer of the script game (table entry 87) at +0x7C and
// five empty strings from +0x80 on. The base and string constructors and the global are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static unsigned long g_mem[0x40]; static int g_bases = 0, g_strings = 0, g_timers = 0; static void* g_table[100]; static struct { void** Table; } g_game = { g_table };
extern "C" void* g_dst; void* g_dst = &g_game;
extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 0x40); return self; }
extern "C" void* __fastcall StringMake(unsigned long* self, int) { CHECK(self == &g_mem[2 + 0x20 + g_strings] && g_timers == 1); *self = 0x7700 + g_strings++; return self; }
static unsigned long __fastcall NewTimer(void* self, int) { ++g_timers; CHECK(self == &g_game && g_bases == 1); return 0x1234; }
static unsigned long __fastcall Wrong(void*, int) { CHECK(!"table entry"); return 0; }
extern "C" void* __fastcall Row(void* self, int, void* data, void* game);
#pragma comment(linker, "/alternatename:@Row@16=??0CV_AmbushScamScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CV_AmbushScamScript@NScript@@6B@")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_dst")
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnPersist@CV_AmbushScamScript@NScript@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Init@CV_AmbushScamScript@NScript@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Main@CV_AmbushScamScript@NScript@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?RegisterMain@CV_AmbushScamScript@NScript@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
int main()
{
    int i, data, game; for (i = 0; i < 100; ++i) g_table[i] = (void*)Wrong; g_table[87] = (void*)NewTimer; for (i = 0; i < 0x40; ++i) g_mem[i] = 0x5A5A5A5A;
    CHECK(Row(&g_mem[2], 0, &data, &game) == &g_mem[2]); CHECK(g_bases == 1 && g_strings == 5 && g_timers == 1);
    for (i = 0; i < 0x40; ++i) { int o = i * 4 - 8; CHECK(g_mem[i] == (o < 0 ? 0x5A5A5A5A : o == 0 ? (unsigned long)OwnTable : o < 0x40 ? 0x33333333 : o == 0x40 ? (unsigned long)&game : o == 0x44 ? (unsigned long)&data : o == 0x7C ? 0x1234 : o >= 0x80 && o < 0x94 ? 0x7700 + (unsigned long)(o - 0x80) / 4 : 0x5A5A5A5A)); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00e2ab60_TEST PASS\n");
    return 0;
}
