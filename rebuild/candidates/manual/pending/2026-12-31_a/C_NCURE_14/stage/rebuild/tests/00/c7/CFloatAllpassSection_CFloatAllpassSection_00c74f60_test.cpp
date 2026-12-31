// Links the row's object: CFloatAllpassSection::CFloatAllpassSection(). Its vtable and no buffer, length 0; the index at +0xC stays as it is.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??0CFloatAllpassSection@@QAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CFloatAllpassSection@@6B@")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
int main()
{
    unsigned long mem[8]; int i; for (i = 0; i < 8; ++i) mem[i] = 0x5A5A5A5A;
    CHECK(Row(mem + 2, 0) == mem + 2); for (i = 0; i < 8; ++i) CHECK(mem[i] == (i == 2 ? (unsigned long)OwnTable : i > 2 && i <= 2 + 2 ? 0 : 0x5A5A5A5A));
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c74f60_TEST PASS\n");
    return 0;
}
