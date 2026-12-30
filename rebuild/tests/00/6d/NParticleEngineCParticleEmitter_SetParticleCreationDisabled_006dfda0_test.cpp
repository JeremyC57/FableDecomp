// Behaviour test for 0x006DFDA0 CParticleEmitter::SetParticleCreationDisabled, linked with the row's object: bit 6 of the flag word follows the argument, everything else of the emitter stays.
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
extern "C" void __fastcall SetDisabled(void* self, void*, int disabled);
#pragma NAME("@SetDisabled@12", "?SetParticleCreationDisabled@CParticleEmitter@NParticleEngine@@QAEX_N@Z")

int main()
{
    static unsigned char e[0x16c], want[0x16c];
    for (int bits = 0; bits < 0x10000; bits += 0x3f) for (int on = 0; on < 2; ++on) {
        g_case = bits * 2 + on; g_calls = 0; memset(e, 0x5a, sizeof e); *(unsigned short*)(e + 0x40) = (unsigned short)bits; memcpy(want, e, sizeof want);
        *(unsigned short*)(want + 0x40) = (unsigned short)((bits & ~0x40) | on << 6);
        FillStack(); SetDisabled(e, 0, 0x5a5a5a00 | on); CHECK(g_calls == 0 && memcmp(e, want, sizeof e) == 0);     // only the low byte of the argument counts
    }
    puts("006dfda0_TEST PASS");
    return 0;
}
