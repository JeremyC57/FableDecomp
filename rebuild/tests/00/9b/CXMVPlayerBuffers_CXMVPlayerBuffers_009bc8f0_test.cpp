// Links the row's object: CXMVPlayerBuffers::~CXMVPlayerBuffers. The class's own table is set and the base destructor is called once with the object; nothing else is written. The base destructor is bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
static int g_bases = 0; static void* g_self = 0; static const void* g_table = 0;
extern "C" void __fastcall BaseGone(void* self, int) { ++g_bases; g_self = self; g_table = *(void**)self; }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??1CXMVPlayerBuffers@@UAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CXMVPlayerBuffers@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseGone@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCXMVPlayerBuffers@@UAEPAXI@Z=_Never")
int main()
{
    unsigned char mem[0x30], want[0x30]; std::memset(mem, 0x5A, sizeof(mem)); std::memset(want, 0x5A, sizeof(want)); *(const void**)(want + 8) = OwnTable;
    Row(mem + 8, 0); CHECK(g_bases == 1 && g_self == mem + 8 && g_table == OwnTable && std::memcmp(mem, want, sizeof(mem)) == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009bc8f0_TEST PASS\n");
    return 0;
}
