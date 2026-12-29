// Behaviour test for 0x00C458A0: CAmbientCube::ApplyFalloff(distances)
// All eight corners, each with its own distance; nothing else of the cube changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, const void* pair);
#pragma comment(linker, "/alternatename:@Function@12=?ApplyFalloff@CAmbientCube@@QAEXABUCFloatPair@@@Z")
static float g_pair[2]; static int g_calls;
extern "C" float __fastcall Attenuation(void* self, void*, float distance) { CHECK(self == g_pair && distance == 100.0f + g_calls); return 0.5f + g_calls++; }
#pragma comment(linker, "/alternatename:?GetAttenuation@CFloatPair@@QBEMM@Z=@Attenuation@12")
int main()
{
    static long cube[80]; for (int i = 0; i < 80; ++i) cube[i] = 0x5A5A5A5A; int k; for (k = 0; k < 8; ++k) At<float>(cube, 0x18 + 0x1c * k) = 100.0f + k; Function(cube, 0, g_pair); CHECK(g_calls == 8);
    for (k = 0; k < 8; ++k) { CHECK(At<float>(cube, 0x18 + 0x1c * k) == 0.5f + k); cube[6 + 7 * k] = 0x5A5A5A5A; } for (k = 0; k < 80; ++k) CHECK(cube[k] == 0x5A5A5A5A);
    printf(g_fails ? "00c458a0_TEST FAIL\n" : "00c458a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
