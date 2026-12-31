// Links the row's object: CGPUScratchBufferTextureManager::CGPUScratchBufferTextureManager(). The non-copyable base (bound here), the class's vtable, then all members to +0x3F zero and the flag at +0x40 false.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static int g_bases = 0; extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 4); return self; }
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??0CGPUScratchBufferTextureManager@@QAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CGPUScratchBufferTextureManager@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CGPUScratchBufferTextureManager@@UAE@XZ=_Never")
int main()
{
    unsigned long mem[22]; int i; for (i = 0; i < 22; ++i) mem[i] = 0x5A5A5A5A; CHECK(Row(&mem[2], 0) == &mem[2] && g_bases == 1);
    for (i = 0; i < 22; ++i) CHECK(mem[i] == (i < 2 || i > 18 ? 0x5A5A5A5A : i == 2 ? (unsigned long)OwnTable : i == 18 ? 0x5A5A5A00 : 0));
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f37520_TEST PASS\n");
    return 0;
}
