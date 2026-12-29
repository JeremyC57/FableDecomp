// Behaviour test of 0x005798A3, run on the object of the row: the elements behind the range move down, the ones left over at the end are ended, the place comes back
#define ROW "005798a3"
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
class CTCInventoryExperience;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CTCInventoryExperience { public: struct ExperienceSpendInfo;  friend int __cdecl ::main(); };
namespace std { template<> class vector<CTCInventoryExperience::ExperienceSpendInfo, std::allocator<CTCInventoryExperience::ExperienceSpendInfo> > { public: CTCInventoryExperience::ExperienceSpendInfo * erase(CTCInventoryExperience::ExperienceSpendInfo * a0, CTCInventoryExperience::ExperienceSpendInfo * a1);  friend int __cdecl ::main(); }; }
int main()
{
    typedef CTCInventoryExperience::ExperienceSpendInfo E; typedef std::vector<E> V; long m[6][3]; int first, last, i, k;
    for (first = 0; first <= 5; ++first) for (last = first; last <= 5; ++last) {
        for (i = 0; i < 6; ++i) for (k = 0; k < 3; ++k) m[i][k] = 0x01010101 * (i * 16 + k + 1); long v[3] = { (long)m[0], (long)m[5], (long)(m + 6) }; int gone = last - first;
        CHECK((void*)((V*)v)->erase((E*)m[first], (E*)m[last]) == m[first]); for (i = first; i + gone < 5; ++i) {  } for (i = 5 - gone; i < 5; ++i) {  } END;
        CHECK(v[0] == (long)m[0] && v[1] == (long)m[5 - gone] && v[2] == (long)(m + 6)); for (i = 0; i < 5 - gone; ++i) for (k = 0; k < 3; ++k) CHECK(m[i][k] == 0x01010101 * ((i < first ? i : i + gone) * 16 + k + 1));
    }
    if (g_bad) { printf("005798a3 FAIL\n"); return 1; }
    printf("005798a3_TEST PASS\n");
    return 0;
}
