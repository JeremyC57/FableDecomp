// Behaviour test of 0x00579044, run on the object of the row: the elements of 12 bytes go over one by one, the end comes back
#define ROW "00579044"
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
namespace std { struct __false_type; }
class CTCInventoryExperience { public: struct ExperienceSpendInfo;  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1> CTCInventoryExperience::ExperienceSpendInfo * __fastcall __copy_ptrs(CTCInventoryExperience::ExperienceSpendInfo * a0, CTCInventoryExperience::ExperienceSpendInfo * a1, CTCInventoryExperience::ExperienceSpendInfo * a2, std::__false_type const & a3); }
int main()
{
    typedef CTCInventoryExperience::ExperienceSpendInfo E; const std::__false_type& tag = *(std::__false_type*)0; long from[3][3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } }, to[3][3]; memset(to, 0, sizeof to);
    CHECK(((void*)std::__copy_ptrs<E*, E*>((E*)from, (E*)from, (E*)to, tag) == to && to[0][0] == 0)); CHECK(((void*)std::__copy_ptrs<E*, E*>((E*)from, (E*)(from + 2), (E*)to, tag) == to + 2)); CHECK(!memcmp(from, to, 24) && to[2][0] == 0);
    CHECK(((void*)std::__copy_ptrs<E*, E*>((E*)(from + 1), (E*)(from + 3), (E*)from, tag) == from + 2 && from[0][0] == 4 && from[1][2] == 9));
    if (g_bad) { printf("00579044 FAIL\n"); return 1; }
    printf("00579044_TEST PASS\n");
    return 0;
}
