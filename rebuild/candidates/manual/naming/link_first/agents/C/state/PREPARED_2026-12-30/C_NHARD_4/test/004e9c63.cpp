// Behaviour test for 0x004E9C63 std::vector<CShopItemDef>::_M_allocate_and_copy, linked with the row's object: room of exactly n elements, none for n = 0; every element of the range is constructed in it, the first element of the room is returned.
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
extern "C" E* __fastcall AllocateAndCopy(SVector* self, void*, unsigned int n, const E* first, const E* last);
#pragma NAME("@AllocateAndCopy@20", "??$_M_allocate_and_copy@PBVCShopItemDef@@@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEPAVCShopItemDef@@IPBV2@0@Z")

int main()
{
    static E from[8]; SVector self = { 0, 0, 0 };
    for (int n = 0; n <= 7; ++n) for (int k = 0; k <= n; ++k) {
        g_case = n * 10 + k; g_calls = 0; int i;
        for (i = 0; i < 8; ++i) Put(from[i], 20 + i);
        E* r = AllocateAndCopy(&self, 0, n, from, from + k);
        CHECK(n ? r != 0 && _msize(r) == n * 0x48 : r == 0);
        CHECK(g_calls == k && self.Start == 0 && self.Finish == 0 && self.End == 0);
        for (i = 0; i < k; ++i) CHECK(IS(i, 'K', r + i, from + i, 0) && Holds(r[i], 20 + i));
        free(r);
    }
    puts("004e9c63_TEST PASS");
    return 0;
}
