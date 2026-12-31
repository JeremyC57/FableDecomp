// Links the row's object: CEngineSceneGridCell::CEngineSceneGridCell(parent). The parent kept, no primitives, two empty handles at +0x24, the counts at +0x34 to +0x40 zero, the flag byte +0x44 with bits 1 and 2
// set and 0, 3, 4 cleared, and a preload frame from the scene's random numbers (the next one modulo the range, 0 without a range). The base constructor, GFROR13 and the two data are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Primitive { void* const* Table; long Refs; };
struct Handle { const void* Table; Primitive* Item; };
extern "C" void* const HandleTable[];                                                  // the handle's vtable in the row's object
extern "C" unsigned long g_seed, g_range; unsigned long g_seed, g_range; static int g_bases = 0, g_turns = 0; static unsigned long g_turned = 0;
extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 4); return self; }
extern "C" long __fastcall Turn(unsigned long value) { ++g_turns; g_turned = value; return (long)((value >> 13) | (value << 19)); }
extern "C" void* __fastcall Row(void* self, int, void* parent);
#pragma comment(linker, "/alternatename:@Row@12=??0CEngineSceneGridCell@@AAE@PAV0@@Z")
#pragma comment(linker, "/alternatename:_HandleTable=??_7CEnginePrimitiveHandle@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
#pragma comment(linker, "/alternatename:?g_randomSeed_0143b950@@3UCRandomSeed@@A=_g_seed")
#pragma comment(linker, "/alternatename:?g_preloadFrameRange_0139ac68@@3KA=_g_range")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
int main()
{
    static const unsigned long ranges[4] = { 0, 1, 7, 200 }, seeds[4] = { 0, 1, 0x87654321, 0xFFFFFFFF }; static const unsigned char fills[3] = { 0, 0x5A, 0xFF }; int r, s, f; char parent;
    for (r = 0; r < 4; ++r) for (s = 0; s < 4; ++s) for (f = 0; f < 3; ++f) {
        unsigned char mem[0x60], want[0x60], *self = mem + 8, *e = want + 8; std::memset(mem, fills[f], sizeof(mem)); std::memcpy(want, mem, sizeof(mem));
        unsigned long mixed = seeds[s] * 0x24A1 + 0x24DF, next = (mixed >> 13) | (mixed << 19); g_seed = seeds[s]; g_range = ranges[r]; g_bases = g_turns = 0;
        *(void**)e = &parent; *(void**)(e + 4) = 0; *(const void**)(e + 0x24) = *(const void**)(e + 0x2C) = HandleTable; *(void**)(e + 0x28) = *(void**)(e + 0x30) = 0; std::memset(e + 0x34, 0, 16);
        e[0x44] = (unsigned char)((e[0x44] & 0xE0) | 6); e[0x45] = 0; e[0x46] = (unsigned char)(ranges[r] ? next % ranges[r] : 0);
        CHECK(Row(self, 0, &parent) == self); CHECK(std::memcmp(mem, want, sizeof(mem)) == 0); CHECK(g_bases == 2 && g_turns == 1 && g_turned == mixed && g_seed == next && g_range == ranges[r]);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b935c0_TEST PASS\n");
    return 0;
}
