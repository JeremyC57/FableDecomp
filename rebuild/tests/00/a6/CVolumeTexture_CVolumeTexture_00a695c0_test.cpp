// Links the row's object: CVolumeTexture::CVolumeTexture(). The class's own table, no D3D texture at +0x4 and zero at +0xC; the word at +0x8 stays as it was. Nothing else is written. The base constructor is bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
static int g_bases = 0; extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 4); return self; }
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??0CVolumeTexture@@QAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CVolumeTexture@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCVolumeTexture@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Uninitialise@CVolumeTexture@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?GetNextValidDimensions@CTexture@@SI?AVC2DExtentsI@@ABV2@ABVCPixelFormat@@@Z=_Never")
int main()
{
    static const unsigned char fills[3] = { 0, 0x5A, 0xFF }; int f;
    for (f = 0; f < 3; ++f) {
        unsigned char mem[16 + 16], want[16 + 16], *e = want + 8; std::memset(mem, fills[f], sizeof(mem)); std::memcpy(want, mem, sizeof(mem)); g_bases = 0;
        *(const void**)e = OwnTable; std::memset(e + 4, 0, 4); std::memset(e + 12, 0, 4);
        CHECK(Row(mem + 8, 0) == mem + 8 && g_bases == 1 && std::memcmp(mem, want, sizeof(mem)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a695c0_TEST PASS\n");
    return 0;
}
