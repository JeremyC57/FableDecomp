// Behaviour test for 0x006E22F0 std::vector over the keyed update descriptors, operator=, linked with the row's object: a longer source takes new room (after the copy _M_clear of the old), a shorter one is copied over the front and the rest destroyed, one that fits is copied over the live elements and built behind them.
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
struct SVector { E* Start; E* Finish; E* End; };
extern "C" void __fastcall Clear(SVector* self) { LOG('C', self, self->Start, self->Finish); }
#pragma NAME("?_M_clear@?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@IAEXXZ", "@Clear@4")
extern "C" SVector* __fastcall Assign(SVector* self, void*, const SVector& from);
#pragma NAME("@Assign@12", "??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@QAEAAV01@ABV01@@Z")

int main()
{
    static E a[8], b[8]; SVector to, from;
    for (int cap = 0; cap <= 5; ++cap) for (int n = 0; n <= cap; ++n) for (int k = 0; k <= 6; ++k) {
        g_case = cap * 100 + n * 10 + k; g_calls = 0; int i; for (i = 0; i < 8; ++i) { Put(a[i], 10 + i); Put(b[i], 20 + i); }
        to.Start = a; to.Finish = a + n; to.End = a + cap; from.Start = b; from.Finish = b + k; from.End = b + 7;
        SVector* r = Assign(&to, 0, from); CHECK(r == &to && from.Start == b && from.Finish == b + k);
        if (k > cap) {
            CHECK(g_calls == 1 && IS(0, 'C', &to, a, a + n) && to.Start != a && to.Finish == to.Start + k && to.End == to.Start + k && _msize(to.Start) == k * sizeof(E));
            for (i = 0; i < k; ++i) CHECK(Made(to.Start[i], 20 + i)); for (i = 0; i < 8; ++i) CHECK(Old(a[i], 10 + i)); free(to.Start); continue;
        }
        CHECK(to.Start == a && to.Finish == a + k && to.End == a + cap && g_calls == (n > k ? n - k : 0));
        for (i = k; i < n; ++i) CHECK(IS(i - k, 'D', &a[i].Table, 0, 0));
        for (i = 0; i < 8; ++i) CHECK(i < k ? i < n ? Has(a[i], 20 + i) && a[i].Table == &a[i] : Made(a[i], 20 + i) : i >= n ? Old(a[i], 10 + i) : Has(a[i], 10 + i)); for (i = 0; i < 8; ++i) CHECK(Old(b[i], 20 + i));
    }
    g_calls = 0; to.Start = a; to.Finish = a + 3; to.End = a + 4; CHECK(Assign(&to, 0, to) == &to && g_calls == 0 && to.Finish == a + 3);
    puts("006e22f0_TEST PASS");
    return 0;
}
