// Links the row's object: CEngineSubPrimitive2DSprite's constructor. The non-copyable base first (bound here), then the parent at +0xC, no next sub-primitive at +0x10 and the class's vtable.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static int g_bases = 0; extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 12); return self; }
extern "C" void* __fastcall Row(void* self, int, void* parent);
#pragma comment(linker, "/alternatename:@Row@12=??0CEngineSubPrimitive2DSprite@@QAE@PAVCEngineInternalPrimitive2DSprite@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CEngineSubPrimitive2DSprite@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CEngineSubPrimitive2DSprite@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??3CEngineSubPrimitiveBase@@SIXPAX@Z=_Never")
int main()
{
    unsigned long mem[9], *self = mem + 2; int parent, i; for (i = 0; i < 9; ++i) mem[i] = 0x5A5A5A5A;
    CHECK(Row(self, 0, &parent) == self && g_bases == 1); CHECK(self[0] == (unsigned long)OwnTable && self[1] == 0x33333333 && self[2] == 0x33333333 && self[3] == (unsigned long)&parent && self[4] == 0);
    CHECK(mem[0] == 0x5A5A5A5A && mem[1] == 0x5A5A5A5A && self[5] == 0x5A5A5A5A && self[6] == 0x5A5A5A5A);
    self[4] = 1; CHECK(Row(self, 0, 0) == self && self[3] == 0 && self[4] == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bace50_TEST PASS\n");
    return 0;
}
