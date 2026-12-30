// Behaviour test for 0x00AF59A0 NParticleEngine::CParticleSystem::Update, linked with the row's object: the parameters are taken over, every component adds its own and is marked not started, unsorted maps are sorted, then the enabled components start (once) and update; when none is alive the system empties itself and is dead.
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
struct SBase { void** Table; long ParticleSystem; unsigned char Flags; };                    // CPSCBase: bit 0 of the flags is "update started"
struct SRow { long Type; long Table; SBase* Component; long Counter; char Enabled; long InstanceName; };      // a pair of the component map, 0x18 bytes
struct SSystem { long Table, Emitter, Engine; SRow* First; SRow* Last; SRow* End; long Order; long Particles, Decals; unsigned char Parameters[0x24]; long Active[2]; unsigned char Flags; float GlobalAlpha; };
static SBase g_base[3]; static SRow g_row[3]; static int g_alive, g_starts;
static void __fastcall Unused(void*) { LOG('?', 0, 0, 0); }
static void __fastcall Start(SBase* self, void*, const void* params) { LOG('s', self, params, (self->Flags & 1)); self->Flags |= 1; }
static void __fastcall UpdateComponent(SBase* self, void*, SSystem* system, const void* params, bool& alive)
{
    LOG('u', self, system, params); int i = (int)(self - g_base); if (i + 1 == g_alive) alive = true; if (g_starts && i + 1 < 3) g_base[i + 1].Flags |= 1;
}
static void __fastcall Collect(SBase* self, void*, void* params, const unsigned long& name) { LOG('c', self, params, name); }
static void* g_table[11] = { (void*)Unused, (void*)Unused, (void*)Unused, (void*)Unused, (void*)Unused, (void*)Unused, (void*)Unused, (void*)Unused, (void*)Start, (void*)UpdateComponent, (void*)Collect };
extern "C" void* __fastcall AssignVectors(unsigned char* self, void*, const void* from) { LOG('V', self, from, 0); return self; }
extern "C" void* __fastcall AssignDescs(unsigned char* self, void*, const void* from) { LOG('D', self, from, 0); return self; }
#pragma NAME("??4?$vector@U?$pair@KVC3DVector@@@std@@V?$allocator@U?$pair@KVC3DVector@@@std@@@2@@std@@QAEAAV01@ABV01@@Z", "@AssignVectors@12")
#pragma NAME("??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@QAEAAV01@ABV01@@Z", "@AssignDescs@12")
extern "C" void __fastcall SortVectors(void* first, void* last, int compare) { LOG('S', first, last, compare & 0xff); }
extern "C" void __fastcall SortDescs(void* first, void* last, int compare) { LOG('T', first, last, compare & 0xff); }
#pragma NAME("??$sort@PAU?$pair@KVC3DVector@@@std@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z", "@SortVectors@12")
#pragma NAME("?sort@std@@YIXPAU?$pair@KVC3DVector@@@1@0V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z", "@SortVectors@12")
#pragma NAME("??$sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z", "@SortDescs@12")
#pragma NAME("?sort@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@1@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z", "@SortDescs@12")
extern "C" void __fastcall DeleteParticles(void* self) { LOG('P', self, 0, 0); }
extern "C" void __fastcall DeleteDecals(void* self) { LOG('Q', self, 0, 0); }
#pragma NAME("?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ", "@DeleteParticles@4")
#pragma NAME("?DeleteAllDecals@CParticleSystem@NParticleEngine@@QAEXXZ", "@DeleteDecals@4")
extern "C" void __fastcall Update(SSystem* self, void*, const void* params);
#pragma NAME("@Update@12", "?Update@CParticleSystem@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z")

int main()
{
    static unsigned char params[0x24];
    for (int n = 0; n <= 3; ++n) for (int mode = 0; mode < 64; ++mode) for (int alive = 0; alive <= n; ++alive) {
        g_case = n * 1000 + mode * 10 + alive; g_calls = 0; int i, k = 0; SSystem s; memset(&s, 0x5a, sizeof s); memset(params, 0x33, sizeof params); params[0x11] = (unsigned char)(mode & 1); params[0x21] = (unsigned char)(mode >> 1 & 1);
        s.First = g_row; s.Last = g_row + n; g_alive = alive; s.Flags = 1;
        for (i = 0; i < 3; ++i) { g_base[i].Table = g_table; g_base[i].Flags = 0xff; g_row[i].Type = i; g_row[i].Component = g_base + i; g_row[i].Enabled = (char)(mode >> (2 + i) & 1); g_row[i].InstanceName = 70 + i; }
        g_starts = (mode >> 5) != 0;                                    // a component that is started by the one before it is not started again
        Update(&s, 0, params);
        CHECK(s.GlobalAlpha == 1.0f && IS(k, 'V', s.Parameters + 4, params + 4, 0)); ++k; CHECK(IS(k, 'D', s.Parameters + 0x14, params + 0x14, 0)); ++k;
        for (i = 0; i < n; ++i, ++k) CHECK(IS(k, 'c', g_base + i, s.Parameters, 70 + i));
        if (mode & 1) { CHECK(IS(k, 'S', 0x5a5a5a5a, 0x5a5a5a5a, 0x5a)); ++k; } if (mode & 2) { CHECK(IS(k, 'T', 0x5a5a5a5a, 0x5a5a5a5a, 0x5a)); ++k; }
        CHECK(s.Parameters[0x11] == 0 && s.Parameters[0x21] == 0); bool lives = false, started = false;
        for (i = 0; i < n; ++i) if (g_row[i].Enabled) {
            if (!started) { CHECK(IS(k, 's', g_base + i, s.Parameters, 0)); ++k; }
            CHECK(IS(k, 'u', g_base + i, &s, s.Parameters)); ++k; if (i + 1 == alive) lives = true; started = g_starts != 0 && i + 1 < 3;
        } else if (started && i > 0) started = false;
        if (!lives) { CHECK(IS(k, 'P', &s, 0, 0)); ++k; CHECK(IS(k, 'Q', &s, 0, 0)); ++k; }
        CHECK(g_calls == k && s.Flags == (lives ? 1 : 4)); for (i = 0; i < n; ++i) CHECK((g_base[i].Flags & 0xfe) == 0xfe);
    }
    puts("00af59a0_TEST PASS");
    return 0;
}
