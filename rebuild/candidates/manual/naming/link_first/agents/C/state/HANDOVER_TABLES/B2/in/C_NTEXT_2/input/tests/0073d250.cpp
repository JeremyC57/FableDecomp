// Behaviour test of 0x0073D250, run on the object of the row: the first pair with a greater key, for every length up to 7 and every key between; keys without a sign
#define ROW "0073d250"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
class CTCCreatureModeManager;
template <class, class> class CKeyPairCompareLess;
template <class K, class V, class C = CKeyPairCompareLess<K, V> > class CVectorMap;
namespace std { template <class, class> struct pair; }
class CTCCreatureModeManager { public: class CRegisteredModeInfo;  friend int __cdecl ::main(); };
template<> class CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> > { public: std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> const * UpperBound(unsigned long const & a0) const;  friend int __cdecl ::main(); };
int main()
{
    g_read = g_did = 0;
    typedef CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> M; unsigned long v[8][2]; int len, i, k; for (i = 0; i < 8; ++i) { v[i][0] = 10 + 10 * i; v[i][1] = 5; }
    for (len = 0; len < 8; ++len) { long map[4] = { (long)v, (long)(v + len), (long)(v + 8), 0 }; for (k = 0; k < 95; ++k) { unsigned long key = k; int want = 0; while (want < len && v[want][0] <= key) ++want; CHECK((void*)((const M*)map)->UpperBound(key) == v + want); } }
    v[2][0] = 0x90000000; long map[4] = { (long)v, (long)(v + 3), 0, 0 }; unsigned long key = 25; CHECK((void*)((const M*)map)->UpperBound(key) == v + 2); key = 0x90000000; CHECK((void*)((const M*)map)->UpperBound(key) == v + 3);
    if (g_bad) { printf("0073d250 FAIL\n"); return 1; }
    printf("0073d250_TEST PASS\n");
    return 0;
}
