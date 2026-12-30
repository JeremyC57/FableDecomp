// Behaviour test for 0x004ED353 std::vector<CShopItemDef>::_M_insert_overflow, linked with the row's object: new room for size + max(size, fill), the elements before the place, fill copies of the value, the elements behind it (not with atEnd), then _M_clear of the old ones.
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
static E* g_cleared;
extern "C" void __fastcall Clear(SVector* self) { LOG('C', self, 0, 0); g_cleared = self->Start; }
#pragma NAME("?_M_clear@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXXZ", "@Clear@4")
extern "C" void __fastcall InsertOverflow(SVector* self, void*, E* place, const E& value, const char*, unsigned int fill, int atEnd);
#pragma NAME("@InsertOverflow@28", "?_M_insert_overflow@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXPAVCShopItemDef@@ABV3@ABU__false_type@2@I_N@Z")

int main()
{
    static E old[8]; E value; SVector v; Put(value, 77);
    for (int n = 0; n <= 5; ++n) for (int at = 0; at <= n; ++at) for (int fill = 1; fill <= 7; ++fill) for (int end = 0; end < 2; ++end) {
        g_case = n * 1000 + at * 100 + fill * 10 + end; g_calls = 0; int i;
        for (i = 0; i < 8; ++i) Put(old[i], 10 + i);
        v.Start = old; v.Finish = old + n; v.End = old + n;
        InsertOverflow(&v, 0, old + at, value, 0, fill, end);
        int size = at + fill + (end ? 0 : n - at), room = n + (n > fill ? n : fill);
        CHECK(v.Start != old && v.Finish == v.Start + size && v.End == v.Start + room && _msize(v.Start) == room * 0x48);
        CHECK(g_calls == size + 1 && IS(size, 'C', &v, 0, 0) && g_cleared == old);      // the old elements go last, with the vector still on them
        for (i = 0; i < size; ++i) { const E* from = i < at ? old + i : i < at + fill ? &value : old + i - fill; CHECK(IS(i, 'K', v.Start + i, from, 0) && Holds(v.Start[i], from == &value ? 77 : 10 + (from - old))); }
        free(v.Start);
    }
    puts("004ed353_TEST PASS");
    return 0;
}
