// Behaviour test for 0x006E11A0 CTCDParticleEmitter::SetEmitterUpdateParameters, linked with the row's object: the emitter gets the parameters; without one they are kept in the creation parameters, with their mark, only while the particle is still loading.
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
struct SPointer { void* Table; void* Data; };                           // CIntelligentPointer
struct SComponent { char Pad[0x14]; SPointer Emitter; char Pad2[0x20]; unsigned char* Params; void* Info; unsigned char Bits; char Pad3[7]; };
extern "C" void* __fastcall GetItem(void* self) { LOG('G', self, 0, 0); return ((SPointer*)self)->Data; }
extern "C" void __fastcall SetEmitterParameters(SComponent* self, void*, const void* parameters);
#pragma NAME("@SetEmitterParameters@12", "?SetEmitterUpdateParameters@CTCDParticleEmitter@@QAEXABV?$CParticleUpdateParameters@KK@NParticleEngine@@@Z")

int main()
{
    static SComponent c, before; static unsigned char params[0x4c], keep[0x4c], from[0x24]; static int emitter;
    if ((char*)&((SComponent*)0)->Params != (char*)0x3c || (char*)&((SComponent*)0)->Bits != (char*)0x44) return 2;
    for (int mode = 0; mode < 32; ++mode) {
        bool have = (mode & 1) != 0, loading = (mode & 2) != 0; g_case = mode; g_calls = 0; memset(&c, 0x5a, sizeof c); memset(params, 0x33, sizeof params); memset(from, 0x77, sizeof from);
        params[2] = 0; from[0x11] = (unsigned char)(mode >> 2 & 1); from[0x21] = (unsigned char)(mode >> 3 & 1); c.Emitter.Data = have ? &emitter : 0; c.Params = params;
        c.Bits = (unsigned char)((mode & 16 ? 0xfe : 0) | (loading ? 1 : 0)); before = c; memcpy(keep, params, sizeof keep);
        FillStack(); SetEmitterParameters(&c, 0, from); CHECK(IS(0, 'G', &c.Emitter, 0, 0) && memcmp(&c, &before, sizeof c) == 0);
        if (have) CHECK(g_calls == 3 && IS(1, 'G', &c.Emitter, 0, 0) && IS(2, 'S', &emitter, from, 0));
        else if (loading) { CHECK(g_calls == 3 && IS(1, 'V', params + 0x2c, from + 4, 0) && IS(2, 'U', params + 0x3c, from + 0x14, 0)); keep[2] = 1; keep[0x39] = from[0x11]; keep[0x49] = from[0x21]; }
        else CHECK(g_calls == 1);
        CHECK(memcmp(params, keep, sizeof keep) == 0);
    }
    puts("006e11a0_TEST PASS");
    return 0;
}
