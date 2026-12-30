// Behaviour test for 0x004ED437 std::uninitialized_fill_n<CShopItemDef*>, linked with the row's object: n copies of the value are constructed one behind the other; the place behind the last is returned.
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
extern "C" E* __fastcall Fill(E* first, unsigned int n, const E& value);
#pragma NAME("@Fill@12", "??$uninitialized_fill_n@PAVCShopItemDef@@IV1@@std@@YIPAVCShopItemDef@@PAV1@IABV1@@Z")

int main()
{
    static E to[9]; E value; Put(value, 77);
    for (int n = 0; n <= 7; ++n) {
        g_case = n; g_calls = 0; int i;
        for (i = 0; i < 9; ++i) Put(to[i], 10 + i);
        E* r = Fill(to + 1, n, value);
        CHECK(r == to + 1 + n && g_calls == n);
        for (i = 0; i < n; ++i) CHECK(IS(i, 'K', to + 1 + i, &value, 0));
        for (i = 0; i < 9; ++i) CHECK(Holds(to[i], i >= 1 && i <= n ? 77 : 10 + i));
    }
    puts("004ed437_TEST PASS");
    return 0;
}
