// Behaviour test for 0x004E9AD3 std::vector<CShopItemDef>::operator=, linked with the row's object: a longer source takes new room (_M_allocate_and_copy, _M_clear), a shorter one is copied over the front and the rest destroyed, one that fits is copied over the live elements and constructed behind them.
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
struct E;
struct STable { void (__fastcall *Destroy)(E* self, void*, int flag); };  // slot 0 of the class table
struct E { STable* Table; long Words[17]; };                              // 0x48 bytes, as CShopItemDef
static void __fastcall DestroyItem(E* self, void*, int flag) { LOG('D', self, flag, 0); }
static STable g_table = { DestroyItem };
static void Put(E& e, long tag) { e.Table = &g_table; for (int i = 0; i < 17; ++i) e.Words[i] = tag * 100 + i; }
static bool Holds(const E& e, long tag) { for (int i = 0; i < 17; ++i) if (e.Words[i] != tag * 100 + i) return false; return e.Table == &g_table; }
struct SVector { E* Start; E* Finish; E* End; };                        // the three words of STLport's vector
extern "C" void __fastcall Construct(E* place, const E& from) { LOG('K', place, &from, 0); *place = from; }
#pragma NAME("??$_Construct@VCShopItemDef@@V1@@std@@YIXPAVCShopItemDef@@ABV1@@Z", "@Construct@8")
#pragma NAME("?_Construct@std@@YIXPAVCShopItemDef@@ABV2@@Z", "@Construct@8")
extern "C" void __fastcall Clear(SVector* self) { LOG('C', self, 0, 0); }
#pragma NAME("?_M_clear@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXXZ", "@Clear@4")
extern "C" E* __fastcall CopyPtrs(E* first, E* last, E* to, const char&) { LOG('P', first, last, to); while (first != last) *to++ = *first++; return to; }
#pragma NAME("??$__copy_ptrs@PBVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PBV1@0PAV1@ABU__false_type@0@@Z", "@CopyPtrs@16")
#pragma NAME("?__copy_ptrs@std@@YIPAVCShopItemDef@@PBV2@0PAV2@ABU__false_type@1@@Z", "@CopyPtrs@16")
static E g_new[8];
extern "C" E* __fastcall AllocateAndCopy(SVector* self, void*, unsigned int n, E* first, E* last) { LOG('A', n, first, last); E* p = g_new; for (E* q = p; first != last; ) *q++ = *first++; return self ? p : 0; }
#pragma NAME("??$_M_allocate_and_copy@PBVCShopItemDef@@@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEPAVCShopItemDef@@IPBV2@0@Z", "@AllocateAndCopy@20")
#pragma NAME("?_M_allocate_and_copy@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEPAVCShopItemDef@@IPBV3@0@Z", "@AllocateAndCopy@20")
extern "C" SVector* __fastcall Assign(SVector* self, void*, const SVector& from);
#pragma NAME("@Assign@12", "??4?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEAAV01@ABV01@@Z")

static E g_a[8], g_b[8];
int main()
{
    SVector to, from;
    for (int cap = 0; cap <= 5; ++cap) for (int a = 0; a <= cap; ++a) for (int b = 0; b <= 6; ++b) {
        g_case = cap * 100 + a * 10 + b; g_calls = 0; int i;
        for (i = 0; i < 8; ++i) { Put(g_a[i], 10 + i); Put(g_b[i], 20 + i); Put(g_new[i], 30 + i); }
        to.Start = g_a; to.Finish = g_a + a; to.End = g_a + cap; from.Start = g_b; from.Finish = g_b + b; from.End = g_b + 7;
        SVector* r = Assign(&to, 0, from);
        CHECK(r == &to && from.Start == g_b && from.Finish == g_b + b && from.End == g_b + 7);
        if (b > cap) {
            CHECK(g_calls == 2 && IS(0, 'A', b, g_b, g_b + b) && IS(1, 'C', &to, 0, 0));
            CHECK(to.Start == g_new && to.Finish == g_new + b && to.End == g_new + b);
            for (i = 0; i < 8; ++i) CHECK(Holds(g_a[i], 10 + i));
            continue;
        }
        CHECK(to.Start == g_a && to.Finish == g_a + b && to.End == g_a + cap);
        if (a >= b) { CHECK(g_calls == 1 + a - b && IS(0, 'P', g_b, g_b + b, g_a)); for (i = b; i < a; ++i) CHECK(IS(1 + i - b, 'D', g_a + i, 0, 0)); }
        else { CHECK(g_calls == 1 + b - a && IS(0, 'P', g_b, g_b + a, g_a)); for (i = a; i < b; ++i) CHECK(IS(1 + i - a, 'K', g_a + i, g_b + i, 0)); }
        for (i = 0; i < 8; ++i) CHECK(Holds(g_a[i], i < b ? 20 + i : 10 + i) && Holds(g_b[i], 20 + i));
    }
    g_calls = 0; g_case = 1; to.Start = g_a; to.Finish = g_a + 3; to.End = g_a + 4;
    CHECK(Assign(&to, 0, to) == &to && g_calls == 0 && to.Finish == g_a + 3);          // to itself: nothing
    puts("004e9ad3_TEST PASS");
    return 0;
}
