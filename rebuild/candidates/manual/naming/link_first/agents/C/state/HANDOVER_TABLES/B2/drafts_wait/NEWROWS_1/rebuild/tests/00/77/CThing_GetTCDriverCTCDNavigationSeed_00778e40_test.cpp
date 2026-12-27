// Behaviour test for 0x00778E40: CThing::GetTCDriver<CTCDNavigationSeed>(CTCDNavigationSeed** result) -- the driver of the thing, when it is a navigation seed
// It links the row's own object. Expected from the code of Fable.exe: with bit 88 of the components set the pointer at +5C goes to the result and the answer is true; without
// it the answer is false and the result stays.
#include <stdio.h>
#include <string.h>
static int g_fails; 
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* thing, void* edx, void** result);
#pragma comment(linker, "/alternatename:@Function@12=??$GetTCDriver@VCTCDNavigationSeed@@@CThing@@QAE_NPAPAVCTCDNavigationSeed@@@Z")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only the other function of the file uses
#pragma comment(linker, "/alternatename:?PCurrentThingManager@CThing@@0PAVCThingManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?Create@CThing@@SIPAV1@JJJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Construct@CTCDNavigationSeed@@AAEXABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DoActivationSequence@CThing@@QAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=_Unused")
int main()
{
    static char thing[0x80], before[0x80], driver[4], other[4];
    for (int full = 0; full < 2; ++full) for (int bit = 0; bit < 288; ++bit) {          // one bit set, or one bit clear
        memset(thing, 0xAB, sizeof thing); for (int w = 0; w < 9; ++w) At<unsigned long>(thing, 0x20 + w * 4) = full ? ~0ul : 0ul;
        At<unsigned long>(thing, 0x20 + bit / 32 * 4) ^= 1ul << (bit % 32); At<void*>(thing, 0x5C) = driver; memcpy(before, thing, sizeof thing);
        void* result = other; bool want = (bit == 88) != (full != 0);
        CHECK(Function(thing, 0, &result) == want); CHECK(result == (want ? driver : other)); CHECK(!memcmp(before, thing, sizeof thing));
    }
    printf(g_fails ? "00778e40_TEST FAIL\n" : "00778e40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
