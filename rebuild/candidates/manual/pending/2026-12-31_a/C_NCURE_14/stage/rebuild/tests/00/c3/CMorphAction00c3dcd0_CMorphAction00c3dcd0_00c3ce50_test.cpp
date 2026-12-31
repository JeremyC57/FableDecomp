// Links the row's object: CCodaListener::CCodaListener(). The base constructor (bound here), then the class's vtable and the update flags 0x80000000 at +0x48.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static int g_bases = 0; extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 0x4C); return self; }
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??0CCodaListener@@QAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CCodaListener@@6B@")
#pragma comment(linker, "/alternatename:??0CCodaObject@@QAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:_CodaFree=_Never")
#pragma comment(linker, "/alternatename:_CodaMalloc=_Never")
#pragma comment(linker, "/alternatename:??1CCodaListener@@UAE@XZ=_Never")
int main()
{
    unsigned long mem[24]; int i; for (i = 0; i < 24; ++i) mem[i] = 0x5A5A5A5A; CHECK(Row(&mem[2], 0) == &mem[2] && g_bases == 1);
    for (i = 0; i < 24; ++i) CHECK(mem[i] == (i < 2 || i > 20 ? 0x5A5A5A5A : i == 2 ? (unsigned long)OwnTable : i == 20 ? 0x80000000 : 0x33333333));
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c3ce50_TEST PASS\n");
    return 0;
}
