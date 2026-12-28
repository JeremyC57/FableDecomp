// Behaviour test for 0x00AED050: CParticleEmitter::GetApproximateTotalSplineLength() -- the sum over the enabled particle systems
// None, one, and up to five systems, every combination of enabled ones.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" float __fastcall Function(void* emitter);
#pragma comment(linker, "/alternatename:@Function@4=?GetApproximateTotalSplineLength@CParticleEmitter@NParticleEngine@@QAEMXZ")
static char g_emitter[0x40], g_systems[5][0x60]; static float g_lengths[] = { 1.5f, 2.25f, 1000.0f, 0.1f, 3e-3f }; static int g_asked;
extern "C" float __fastcall Length(void* system) { int i = (int)((char*)system - g_systems[0]) / 0x60; CHECK(system == g_systems[i]); g_asked |= 1 << i; return g_lengths[i]; }
#pragma comment(linker, "/alternatename:?GetApproximateTotalSplineLength@CParticleSystem@NParticleEngine@@QAEMXZ=@Length@4")
int main()
{
    void* systems[5][2]; for (int count = 0; count < 6; ++count) for (int k = 0; k < 1 << count; ++k) {
        float sum = 0.0f; for (int i = 0; i < count; ++i) { systems[i][0] = g_systems[i]; systems[i][1] = 0; g_systems[i][0x50] = (char)(k >> i & 1 ? 0xFF : 0xFD); if (k >> i & 1) sum = g_lengths[i] + sum; }
        At<void*>(g_emitter, 8) = systems; At<void*>(g_emitter, 0xC) = systems + count; g_asked = 0; CHECK(Function(g_emitter) == sum && g_asked == k);
    }
    printf(g_fails ? "00aed050_TEST FAIL\n" : "CParticleEmitter_00aed050_TEST PASS\n");
    return g_fails ? 1 : 0;
}
