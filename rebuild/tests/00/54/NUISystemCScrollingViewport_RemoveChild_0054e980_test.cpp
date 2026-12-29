// Behaviour test of 0x0054E980, run on the object of the row: a child of the list leaves it and the handle lets go of what it holds; a child that is not in the list changes nothing
#define ROW "0054e980"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void __cdecl None() { printf("%s: an entry of the table that is not expected\n", ROW); fflush(stdout); exit(1); }
static long g_ret[0x100];                                                                        // the answer of an entry
template <int S> static long __fastcall V0(void* self, int) { Did('v', (long)self, S); return g_ret[S]; }
template <int S> static long __fastcall V1(void* self, int, long a) { Did('v', (long)self, S, a); return g_ret[S]; }
template <int S> static long __fastcall V2(void* self, int, long a, long b) { Did('v', (long)self, S, a, b); return g_ret[S]; }
template <int S> static long __fastcall V4(void* self, int, long a, long b, long c, long d) { Did('v', (long)self, S, a, b); Did('+', c, d); return g_ret[S]; }
template <int S> static long __fastcall V5(void* self, int, long a, long b, long c, long d, long e) { Did('v', (long)self, S, a, b); Did('+', c, d, e); return g_ret[S]; }
typedef long (__fastcall* P0)(void*, int); typedef long (__fastcall* P1)(void*, int, long); typedef long (__fastcall* P2)(void*, int, long, long); typedef long (__fastcall* P4)(void*, int, long, long, long, long); typedef long (__fastcall* P5)(void*, int, long, long, long, long, long);
#define SLOT(table, n, kind) { P##kind entry = V##kind<n>; table[n] = (void*)entry; }
static void Clear(void** table, int count) { for (int i = 0; i < count; ++i) table[i] = (void*)None; }
namespace NUISystem { class CViewport; }
namespace NUISystem { class CComponent; }
namespace NUISystem { class CViewport { public: virtual void FakeChildDying(NUISystem::CComponent * a0);  friend int __cdecl ::main(); }; }
int main()
{
    static long raw[0x80]; void* table[4]; Clear(table, 4); SLOT(table, 1, 0); SLOT(table, 3, 1); int i, k, ref;
    for (ref = 0; ref < 3; ++ref) for (k = 0; k < 5; ++k) {
        long item[3] = { (long)table, ref, 0x77 }, list[5] = { 0x10, 0x20, 0x30, 0x40, 0x55 }; for (i = 0; i < 0x80; ++i) raw[i] = 0x55555555; W(raw, 0x160) = ref ? (long)item : 0; W(raw, 0x164) = (long)list; W(raw, 0x168) = (long)(list + 4);
        ((NUISystem::CViewport*)raw)->NUISystem::CViewport::FakeChildDying((NUISystem::CComponent*)(k * 0x10 + 0x10)); if (k < 4 && ref == 1) { WAS 'v', (long)item, 3, (long)raw + 0x15c, 0); WAS 'v', (long)item, 1, 0, 0); } END;
        CHECK(W(raw, 0x160) == (k < 4 || !ref ? 0 : (long)item) && item[1] == (k < 4 && ref ? ref - 1 : ref) && W(raw, 0x164) == (long)list && W(raw, 0x168) == (long)(list + (k < 4 ? 3 : 4)) && list[4] == 0x55);
        for (i = 0; i < (k < 4 ? 3 : 4); ++i) CHECK(list[i] == 0x10 * (i < k || k == 4 ? i + 1 : i + 2)); W(raw, 0x160) = W(raw, 0x164) = W(raw, 0x168) = 0x55555555; for (i = 0; i < 0x80; ++i) CHECK(raw[i] == 0x55555555);
    }
    if (g_bad) { printf("0054e980 FAIL\n"); return 1; }
    printf("0054e980_TEST PASS\n");
    return 0;
}
