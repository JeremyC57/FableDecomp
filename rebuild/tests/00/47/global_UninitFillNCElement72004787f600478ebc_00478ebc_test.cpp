// Behaviour test of 0x00478EBC, run on the object of the row: a copy of the value for each of the places, none for the place 0, and the end comes back
#define ROW "00478ebc"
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
class CAbilityTrackLevelDef;
class CAbilityTrackLevelDef { public: CAbilityTrackLevelDef(CAbilityTrackLevelDef const & a0);  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> CAbilityTrackLevelDef * __fastcall uninitialized_fill_n(CAbilityTrackLevelDef * a0, unsigned int a1, CAbilityTrackLevelDef const & a2); }
CAbilityTrackLevelDef::CAbilityTrackLevelDef(CAbilityTrackLevelDef const & a0) { Did('c', (long)this, (long)&a0); }
int main()
{
    static long m[3][18]; long value[18]; CAbilityTrackLevelDef* first = (CAbilityTrackLevelDef*)m; const CAbilityTrackLevelDef& x = *(CAbilityTrackLevelDef*)value;
#define FILL std::uninitialized_fill_n<CAbilityTrackLevelDef*, unsigned int, CAbilityTrackLevelDef>
    CHECK((void*)FILL(first, 0, x) == m); END; CHECK((void*)FILL(first, 3, x) == m + 3); for (int i = 0; i < 3; ++i) WAS 'c', (long)m[i], (long)value); END; CHECK((long)FILL(0, 1, x) == 0x48); END;
    if (g_bad) { printf("00478ebc FAIL\n"); return 1; }
    printf("00478ebc_TEST PASS\n");
    return 0;
}
