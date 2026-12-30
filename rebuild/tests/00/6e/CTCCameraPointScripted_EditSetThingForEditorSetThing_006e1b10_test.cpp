// Behaviour test for 0x006E1B10 CParticleEmitter::GetCurrentPos, linked with the row's object: the last row of the transform, written into the place of the result; the emitter stays the same.
#include <stdio.h>
#include <string.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
static void FillStack() { unsigned char area[1024]; memset(area, 0x5a, sizeof area); }     // what the row reads without writing it is 0x5A
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;                      // the rest of the object needs these; the function does not call them
extern "C" bool __fastcall Initialise(void* self, void*, void*) { LOG('?', self, 0, 0); return false; }
extern "C" void* __fastcall Environment() { LOG('?', 0, 0, 0); return 0; }
extern "C" void __fastcall UpdateSystem(void* self, void*, const void*) { LOG('?', self, 0, 0); }
extern "C" void __fastcall Kill(void* self) { LOG('?', self, 0, 0); }
#pragma NAME("?Initialise@CParticleEmitter@NParticleEngine@@QAE_NPAVCIEngine@@@Z", "@Initialise@12")
#pragma NAME("?GetEnvironmentInteraction@NParticleEngine@@YIAAVCAEnvironmentInteraction@1@XZ", "@Environment@0")
#pragma NAME("?Update@CParticleSystem@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z", "@UpdateSystem@12")
#pragma NAME("?Kill@CParticleEmitter@NParticleEngine@@QAEXXZ", "@Kill@4")
extern "C" void* __fastcall GetPos(const void* self, void*, float* result);
#pragma NAME("@GetPos@12", "?GetCurrentPos@CParticleEmitter@NParticleEngine@@QBE?AVC3DVector@@XZ")

int main()
{
    static float e[0x5b], before[0x5b]; int i;                          // 0x16C bytes, every number another one
    for (i = 0; i < 0x5b; ++i) before[i] = e[i] = 1000.0f + i;
    float result[5] = { -1, 0, 0, 0, -1 };
    FillStack(); void* back = GetPos(e, 0, result + 1);
    CHECK(back == result + 1 && result[1] == e[0xd4 / 4] && result[2] == e[0xd8 / 4] && result[3] == e[0xdc / 4] && result[0] == -1 && result[4] == -1);
    CHECK(g_calls == 0 && memcmp(e, before, sizeof e) == 0);
    puts("006e1b10_TEST PASS");
    return 0;
}
