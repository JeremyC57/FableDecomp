// Links the row's object: CVolumeTexture::CVolumeTexture(const CVolumeTexture&). After the base constructor (bound here) the class's own table and the three members of the other texture; a D3D texture gets one more
// user (AddRef, entry 1 of its table).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
static int g_bases = 0; extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 4); return self; }
struct Texture { void* const* Table; int Adds; };
static int __stdcall Wrong(Texture*) { CHECK(!"table entry"); return 0; }
static unsigned long __stdcall AddRef(Texture* self) { ++self->Adds; return 1; }
static void* const g_table[3] = { (void*)Wrong, (void*)AddRef, (void*)Wrong };
extern "C" void* __fastcall Row(void* self, int, const void* other);
#pragma comment(linker, "/alternatename:@Row@12=??0CVolumeTexture@@QAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CVolumeTexture@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCVolumeTexture@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Uninitialise@CVolumeTexture@@QAEXXZ=_Never")
int main()
{
    int with;
    for (with = 0; with < 2; ++with) {
        Texture d3d = { g_table, 0 }; unsigned long mem[8], want[8], other[4] = { 0x11, 0, 0x2222, 0x3333 }, was[4]; std::memset(mem, 0x5A, sizeof(mem)); std::memset(want, 0x5A, sizeof(want)); g_bases = 0;
        other[1] = with ? (unsigned long)&d3d : 0; std::memcpy(was, other, sizeof(was)); want[2] = (unsigned long)OwnTable; want[3] = other[1]; want[4] = 0x2222; want[5] = 0x3333;
        CHECK(Row(mem + 2, 0, other) == mem + 2 && std::memcmp(mem, want, sizeof(mem)) == 0 && std::memcmp(was, other, sizeof(was)) == 0 && g_bases == 1 && d3d.Adds == with);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a67dd0_TEST PASS\n");
    return 0;
}
