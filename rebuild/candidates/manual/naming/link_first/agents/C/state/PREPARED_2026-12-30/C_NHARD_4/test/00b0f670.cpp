// Behaviour test for 0x00B0F670 std::__uninitialized_copy over the keyed update descriptors, linked with the row's object: each descriptor is built in the new place with its class table; the place behind the last is returned.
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
struct E { unsigned long Key; void* Table; unsigned long Callback, Index; };      // std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >
extern "C" void __fastcall DestroyBase(void* self) { LOG('D', self, 0, 0); }
#pragma NAME("??1CBaseClass@@UAE@XZ", "@DestroyBase@4")
static void Put(E& e, unsigned long tag) { e.Key = tag; e.Table = &e; e.Callback = tag * 16; e.Index = ~tag; }
static bool Has(const E& e, unsigned long tag) { return e.Key == tag && e.Callback == tag * 16 && e.Index == ~tag; }
static bool Old(const E& e, unsigned long tag) { return Has(e, tag) && e.Table == &e; }                       // its table is still the test's own
static bool Made(E& e, unsigned long tag)                                // built by the row: with the class table of the descriptor, whose slot 0 destroys the descriptor
{
    if (!Has(e, tag) || e.Table == 0 || e.Table == &e || *(void**)e.Table == 0) return false;
    int calls = g_calls; ((void (__fastcall*)(void*, int, unsigned int))**(void***)&e.Table)(&e.Table, 0, 0); bool ok = Is(calls, 'D', (long)&e.Table, 0, 0) && g_calls == calls + 1; g_calls = calls; return ok;
}
extern "C" E* __fastcall Copy(E* first, E* last, E* to, const char*);
#pragma NAME("@Copy@16", "??$__uninitialized_copy@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@PAU12@@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@00ABU__false_type@0@@Z")

int main()
{
    static E from[7], to[9];
    for (int n = 0; n <= 6; ++n) {
        g_case = n; g_calls = 0; int i; for (i = 0; i < 7; ++i) Put(from[i], 20 + i); for (i = 0; i < 9; ++i) Put(to[i], 40 + i);
        E* r = Copy(from, from + n, to + 1, 0);
        CHECK(r == to + 1 + n && Old(to[0], 40)); for (i = 0; i < n; ++i) CHECK(Made(to[1 + i], 20 + i)); for (i = n + 1; i < 9; ++i) CHECK(Old(to[i], 40 + i)); for (i = 0; i < 7; ++i) CHECK(Old(from[i], 20 + i));
    }
    puts("00b0f670_TEST PASS");
    return 0;
}
