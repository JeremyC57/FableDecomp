// Behaviour test for 0x006E2570 CParticleUpdateParameters<unsigned long, unsigned long>::operator=, linked with the row's object: both vectors are assigned, in their order, both Dirty bytes are copied, nothing else is written, the result is the object.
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
extern "C" void* __fastcall GetItem(void* self);
extern "C" void __fastcall SetParameters(void* self, void*, const void* p) { LOG('S', self, p, 0); }
extern "C" void* __fastcall AssignVectors(void* self, void*, const void* from) { LOG('V', self, from, 0); return self; }
extern "C" void* __fastcall AssignUpdates(void* self, void*, const void* from) { LOG('U', self, from, 0); return self; }
#pragma NAME("?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ", "@GetItem@4")
#pragma NAME("?SetUpdateParameters@CParticleEmitter@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z", "@SetParameters@12")
#pragma NAME("??4?$vector@U?$pair@KVC3DVector@@@std@@V?$allocator@U?$pair@KVC3DVector@@@std@@@2@@std@@QAEAAV01@ABV01@@Z", "@AssignVectors@12")
#pragma NAME("??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@QAEAAV01@ABV01@@Z", "@AssignUpdates@12")
extern "C" void* __fastcall GetItem(void* self) { LOG('?', self, 0, 0); return 0; }
extern "C" void* __fastcall Assign(void* self, void*, const void* from);
#pragma NAME("@Assign@12", "??4?$CParticleUpdateParameters@KK@NParticleEngine@@QAEAAV01@ABV01@@Z")

int main()
{
    static unsigned char to[0x24], from[0x24], want[0x24], same[0x24];
    for (int mode = 0; mode < 16; ++mode) {
        g_case = mode; g_calls = 0; memset(to, 0x5a, sizeof to); memset(from, 0x33, sizeof from); to[0x11] = (unsigned char)(mode & 1); to[0x21] = (unsigned char)(mode >> 1 & 1);
        from[0x11] = (unsigned char)(mode >> 2 & 1); from[0x21] = (unsigned char)(mode >> 3 & 1); memcpy(want, to, sizeof want); want[0x11] = from[0x11]; want[0x21] = from[0x21]; memcpy(same, from, sizeof same);
        FillStack(); void* result = Assign(to, 0, from);
        CHECK(result == to && g_calls == 2 && IS(0, 'V', to + 4, from + 4, 0) && IS(1, 'U', to + 0x14, from + 0x14, 0) && memcmp(to, want, sizeof want) == 0 && memcmp(from, same, sizeof same) == 0);
    }
    puts("006e2570_TEST PASS");
    return 0;
}
