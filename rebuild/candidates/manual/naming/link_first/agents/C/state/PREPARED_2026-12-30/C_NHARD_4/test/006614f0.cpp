// Behaviour test for 0x006614F0 GFWorld3DDistanceSmallerThan, linked with the row's object: nearer than the distance, on each axis and on all three; at the distance itself the answer is no; the points stay the same.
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
extern "C" int __fastcall Smaller(const float* pos1, const float* pos2, float compare);
#pragma NAME("@Smaller@12", "?GFWorld3DDistanceSmallerThan@@YI_NABVC3DVector@@0M@Z")

int main()
{
    static const float OFFSETS[][4] = { { 0, 0, 0, 0 }, { 3, 0, 0, 3 }, { 0, 3, 0, 3 }, { 0, 0, 3, 3 }, { 2, 3, 6, 7 }, { 6, 2, 3, 7 }, { 3, 6, 2, 7 }, { 0.25f, 0, 0, 0.25f }, { 0, 0, 0.25f, 0.25f } };
    for (int i = 0; i < 9; ++i) for (int sign = 0; sign < 8; ++sign) for (int swap = 0; swap < 2; ++swap) {
        float a[3] = { 10, -20, 30 }, b[3], keepA[3], keepB[3], d = OFFSETS[i][3]; g_case = i * 100 + sign * 10 + swap; g_calls = 0;
        for (int k = 0; k < 3; ++k) b[k] = a[k] + (sign >> k & 1 ? -OFFSETS[i][k] : OFFSETS[i][k]);
        memcpy(keepA, a, sizeof a); memcpy(keepB, b, sizeof b); const float *p = swap ? b : a, *q = swap ? a : b;
        FillStack(); CHECK((Smaller(p, q, d) & 0xff) == 0); FillStack(); CHECK((Smaller(p, q, d + 0.125f) & 0xff) == 1); FillStack(); CHECK((Smaller(p, q, d - 0.125f) & 0xff) == (d == 0 ? 1 : 0));
        CHECK(g_calls == 0 && memcmp(a, keepA, sizeof a) == 0 && memcmp(b, keepB, sizeof b) == 0);
    }
    puts("006614f0_TEST PASS");
    return 0;
}
