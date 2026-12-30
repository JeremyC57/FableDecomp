// Links the row's object: the scalar deleting destructor of C3DMeshMaterial. The class's own table is stored first; the counted file names at +0x2C lose one reference, are destroyed through slot 1 of their table at the last one, and the
// pointer is cleared; then the string at +0x8, the base destructor (both bound here), and operator delete when bit 0 of the flags is set. The object comes back and nothing else in it is written.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
static char g_log[8]; static int g_logs = 0; static unsigned char* g_self = 0; static const void* g_table = 0;
static void Log(char c) { if (g_logs < 7) g_log[g_logs++] = c; }
struct Shared { void* const* table; long count; long more; };
static Shared g_shared; static void __fastcall Wrong(void*, int) { CHECK(!"a wrong slot"); }
static void __fastcall SharedEnd(void* self, int) { CHECK(self == &g_shared && g_shared.count == 0 && *(void**)(g_self + 0x2C) == &g_shared); Log('F'); }
static void* const g_sharedTable[4] = { (void*)Wrong, (void*)SharedEnd, (void*)Wrong, (void*)Wrong };
extern "C" void __fastcall StringEnd(void* self, int) { CHECK(self == g_self + 8 && *(void**)(g_self + 0x2C) == 0); Log('S'); }
extern "C" void __fastcall BaseEnd(void* self, int) { CHECK(self == g_self); g_table = *(const void**)self; Log('B'); }
void __cdecl operator delete(void* p) { CHECK(p == g_self); Log('D'); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GC3DMeshMaterial@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7C3DMeshMaterial@@6B@")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseEnd@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Never")
int main()
{
    static const unsigned int flags[8] = { 0, 1, 2, 3, 4, 5, 0x100, 0x101 }; static const unsigned char fills[3] = { 0, 0x5A, 0xFF }; int i, f, count;
    for (f = 0; f < 3; ++f) for (i = 0; i < 8; ++i) for (count = 0; count < 4; ++count) {                        // count 0: no file names
        unsigned char mem[0x30 + 16], want[0x30 + 16]; std::memset(mem, fills[f], sizeof(mem)); g_self = mem + 8; *(void**)(g_self + 0x2C) = count ? &g_shared : 0;
        std::memcpy(want, mem, sizeof(mem)); *(const void**)(want + 8) = OwnTable; *(void**)(want + 8 + 0x2C) = 0;
        g_shared.table = g_sharedTable; g_shared.count = count; g_shared.more = 77; std::memset(g_log, 0, sizeof(g_log)); g_logs = 0; g_table = 0;
        char order[8]; std::strcpy(order, count == 1 ? "FSB" : "SB"); if (flags[i] & 1) std::strcat(order, "D");
        CHECK(Row(g_self, 0, flags[i]) == g_self && g_table == OwnTable && std::strcmp(g_log, order) == 0 && std::memcmp(mem, want, sizeof(mem)) == 0);
        CHECK(g_shared.count == (count ? count - 1 : 0) && g_shared.more == 77 && g_shared.table == g_sharedTable);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00abfaa0_TEST PASS\n");
    return 0;
}
