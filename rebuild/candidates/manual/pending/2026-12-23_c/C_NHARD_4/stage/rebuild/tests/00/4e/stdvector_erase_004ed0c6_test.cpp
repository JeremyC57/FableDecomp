// Behaviour test for 0x004ED0C6 std::vector<CShopItemDef>::erase, linked with the row's object: the elements behind the range are copied over it, the rest at the end is destroyed, the first place is returned.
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
extern "C" E* __fastcall CopyPtrs(E* first, E* last, E* to, const char&) { LOG('P', first, last, to); while (first != last) *to++ = *first++; return to; }
#pragma NAME("??$__copy_ptrs@PAVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PAV1@00ABU__false_type@0@@Z", "@CopyPtrs@16")
#pragma NAME("?__copy_ptrs@std@@YIPAVCShopItemDef@@PAV2@00ABU__false_type@1@@Z", "@CopyPtrs@16")
extern "C" E* __fastcall Erase(SVector* self, void*, E* first, E* last);
#pragma NAME("@Erase@16", "?erase@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEPAVCShopItemDef@@PAV3@0@Z")

int main()
{
    static E a[8]; SVector v;
    for (int n = 0; n <= 7; ++n) for (int first = 0; first <= n; ++first) for (int last = first; last <= n; ++last) {
        g_case = n * 100 + first * 10 + last; g_calls = 0; int i, gone = last - first;
        for (i = 0; i < 8; ++i) Put(a[i], 10 + i);
        v.Start = a; v.Finish = a + n; v.End = a + 8;
        E* r = Erase(&v, 0, a + first, a + last);
        CHECK(r == a + first && v.Start == a && v.Finish == a + n - gone && v.End == a + 8);
        CHECK(g_calls == 1 + gone && IS(0, 'P', a + last, a + n, a + first));
        for (i = 0; i < gone; ++i) CHECK(IS(1 + i, 'D', a + n - gone + i, 0, 0));
        for (i = 0; i < n - gone; ++i) CHECK(Holds(a[i], 10 + (i < first ? i : i + gone)));
        CHECK(n == 8 || Holds(a[n], 10 + n));
    }
    puts("004ed0c6_TEST PASS");
    return 0;
}
