// Behaviour test for 0x00AF0610 NParticleEngine::CParticleEmitter::SetUpdateParameters, linked with the row's object: both vectors by their operator=, then the mark of unsorted elements of each map; nothing else.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
extern "C" void* __fastcall AssignVectors(void* self, void*, const void* from) { LOG('V', self, from, 0); return self; }
extern "C" void* __fastcall AssignDescs(void* self, void*, const void* from) { LOG('D', self, from, 0); return self; }
#pragma NAME("??4?$vector@U?$pair@KVC3DVector@@@std@@V?$allocator@U?$pair@KVC3DVector@@@std@@@2@@std@@QAEAAV01@ABV01@@Z", "@AssignVectors@12")
#pragma NAME("??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@QAEAAV01@ABV01@@Z", "@AssignDescs@12")
extern "C" void __fastcall Assign(void* self, void*, const void* from);
#pragma NAME("@Assign@12", "?SetUpdateParameters@CParticleEmitter@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z")

int main()
{
    static unsigned char self[0x50], from[0x24], before[0x50];
    for (int marks = 0; marks < 4; ++marks) {
        g_case = marks; g_calls = 0; memset(self, 0x5a, sizeof self); memset(from, 0x33, sizeof from); from[0x11] = (unsigned char)(marks & 1); from[0x21] = (unsigned char)(marks >> 1); memcpy(before, self, sizeof self);
        Assign(self, 0, from);
        CHECK(g_calls == 2 && IS(0, 'V', self + 20 + 4, from + 4, 0) && IS(1, 'D', self + 20 + 0x14, from + 0x14, 0));
        before[20 + 0x11] = from[0x11]; before[20 + 0x21] = from[0x21]; CHECK(memcmp(self, before, sizeof self) == 0);
    }
    puts("00af0610_TEST PASS");
    return 0;
}
