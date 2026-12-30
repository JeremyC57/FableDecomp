// Links the row's object: the scalar deleting destructor of CVolumeTexture. The class's own table is stored first, then Uninitialise, then the base destructor (both bound here), then operator delete when bit 0 of the flags is set; the
// object comes back and nothing else in it is written.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
static char g_log[8]; static int g_logs = 0; static unsigned char* g_self = 0; static const void* g_table = 0;
static void Log(char c) { if (g_logs < 7) g_log[g_logs++] = c; }
extern "C" void __fastcall Clean(void* self, int) { CHECK(self == g_self && *(const void**)self == OwnTable); Log('U'); }
extern "C" void __fastcall BaseEnd(void* self, int) { CHECK(self == g_self); g_table = *(const void**)self; Log('B'); }
void __cdecl operator delete(void* p) { CHECK(p == g_self); Log('D'); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCVolumeTexture@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CVolumeTexture@@6B@")
#pragma comment(linker, "/alternatename:?Uninitialise@CVolumeTexture@@QAEXXZ=@Clean@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseEnd@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?GetNextValidDimensions@CTexture@@SI?AVC2DExtentsI@@ABV2@ABVCPixelFormat@@@Z=_Never")
int main()
{
    static const unsigned int flags[8] = { 0, 1, 2, 3, 4, 5, 0x100, 0x101 }; static const unsigned char fills[3] = { 0, 0x5A, 0xFF }; int i, f;
    for (f = 0; f < 3; ++f) for (i = 0; i < 8; ++i) {
        unsigned char mem[16 + 16], want[16 + 16]; std::memset(mem, fills[f], sizeof(mem)); std::memcpy(want, mem, sizeof(mem)); *(const void**)(want + 8) = OwnTable;
        std::memset(g_log, 0, sizeof(g_log)); g_logs = 0; g_table = 0; g_self = mem + 8;
        CHECK(Row(g_self, 0, flags[i]) == g_self && g_table == OwnTable && std::strcmp(g_log, flags[i] & 1 ? "UBD" : "UB") == 0 && std::memcmp(mem, want, sizeof(mem)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a69590_TEST PASS\n");
    return 0;
}
