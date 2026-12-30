// Links the row's object: C3DMeshMaterial::C3DMeshMaterial(). The class's own table, the number -1 at +0x4, the name at +0x8 made by CCharString's constructor (bound here), zero from +0xC to +0x2F. Nothing else is written. The base constructor is bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
static int g_bases = 0; extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 4); return self; }
static int g_strings = 0; extern "C" void* __fastcall StringMake(unsigned long* self, int) { ++g_strings; *self = 0x77000001; return self; }
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??0C3DMeshMaterial@@QAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7C3DMeshMaterial@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GC3DMeshMaterial@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
int main()
{
    static const unsigned char fills[3] = { 0, 0x5A, 0xFF }; int f;
    for (f = 0; f < 3; ++f) {
        unsigned char mem[52 + 16], want[52 + 16], *e = want + 8; std::memset(mem, fills[f], sizeof(mem)); std::memcpy(want, mem, sizeof(mem)); g_bases = 0;
        *(const void**)e = OwnTable; *(long*)(e + 4) = -1; *(unsigned long*)(e + 8) = 0x77000001; std::memset(e + 12, 0, 0x24);
        CHECK(Row(mem + 8, 0) == mem + 8 && g_bases == 1 && g_strings == f + 1 && std::memcmp(mem, want, sizeof(mem)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00abf7b0_TEST PASS\n");
    return 0;
}
