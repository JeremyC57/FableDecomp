// Behaviour test of 0x004EDCC2, run on the object of the row: the elements are assigned from the last to the first, the base first and then the two values; the start of the result comes back
#define ROW "004edcc2"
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
class CPrizeScoreDef;
namespace std { struct __false_type; }
class CDefClassBase;
class CDefClassBase { public: CDefClassBase & operator=(CDefClassBase const & a0);  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1> CPrizeScoreDef * __fastcall __copy_backward_ptrs(CPrizeScoreDef * a0, CPrizeScoreDef * a1, CPrizeScoreDef * a2, std::__false_type const & a3); }
CDefClassBase & CDefClassBase::operator=(CDefClassBase const & a0) { Did('=', (long)this, (long)&a0); return *this; }
int main()
{
    static long from[3][12], to[3][12], row[4][12]; const std::__false_type& tag = *(const std::__false_type*)from; int i, k; for (i = 0; i < 3; ++i) for (k = 0; k < 12; ++k) { from[i][k] = 100 * i + k + 1; to[i][k] = -1; } memcpy(row, from, sizeof from);
#define SHIFT(first, last, result) std::__copy_backward_ptrs<CPrizeScoreDef*, CPrizeScoreDef*>((CPrizeScoreDef*)(first), (CPrizeScoreDef*)(last), (CPrizeScoreDef*)(result), tag)
    CHECK((void*)SHIFT(from, from, to + 3) == to + 3); END; CHECK((void*)SHIFT(from, from + 3, to + 3) == to); for (i = 3; i--; ) WAS '=', (long)to[i], (long)from[i]); END;
    for (i = 0; i < 3; ++i) { for (k = 0; k < 10; ++k) CHECK(to[i][k] == -1); CHECK(to[i][10] == 100 * i + 11 && to[i][11] == 100 * i + 12); }
    CHECK((void*)SHIFT(row, row + 3, row + 4) == row + 1); for (i = 3; i--; ) WAS '=', (long)row[i + 1], (long)row[i]); END; for (i = 0; i < 3; ++i) CHECK(row[i + 1][10] == 100 * i + 11 && row[i + 1][11] == 100 * i + 12);
    if (g_bad) { printf("004edcc2 FAIL\n"); return 1; }
    printf("004edcc2_TEST PASS\n");
    return 0;
}
