// Behaviour test for 0x004E9BB7 std::vector<CShopItemDef>::_M_clear, linked with the row's object: the live elements are destroyed as one range, then the room is freed; without room nothing is freed; the three words stay.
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
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall DestroyRange(E* first, E* last, const char&) { LOG('R', first, last, 0); }
#pragma NAME("??$__destroy_aux@PAVCShopItemDef@@@std@@YIXPAVCShopItemDef@@0ABU__false_type@0@@Z", "@DestroyRange@12")
#pragma NAME("?__destroy_aux@std@@YIXPAVCShopItemDef@@0ABU__false_type@1@@Z", "@DestroyRange@12")
extern "C" void __fastcall Clear(SVector* self);
#pragma NAME("@Clear@4", "?_M_clear@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXXZ")

int main()
{
    static E a[6]; SVector v;
    for (int n = 0; n <= 5; ++n) {
        g_case = n; g_calls = 0; v.Start = a; v.Finish = a + n; v.End = a + 6;
        Clear(&v);
        CHECK(g_calls == 2 && IS(0, 'R', a, a + n, 0) && IS(1, 'F', a, 0, 0) && v.Start == a && v.Finish == a + n && v.End == a + 6);
    }
    g_calls = 0; v.Start = v.Finish = v.End = 0; Clear(&v);
    CHECK(g_calls == 1 && IS(0, 'R', 0, 0, 0));
    puts("004e9bb7_TEST PASS");
    return 0;
}
