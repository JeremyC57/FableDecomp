// Behaviour test of 0x00592D22, run on the object of the row: first, last and place are handed on with no distance, the answer comes back
#define ROW "00592d22"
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
namespace std { template <class, class> struct pair; }
namespace std { struct __false_type; }
namespace std { struct random_access_iterator_tag; }
namespace std { template <class A0, class A1> std::pair<long, long> * __fastcall __copy_ptrs(std::pair<long, long> * a0, std::pair<long, long> * a1, std::pair<long, long> * a2, std::__false_type const & a3); }
namespace std { template <class A0, class A1, class A2> std::pair<long, long> * __fastcall __copy(std::pair<long, long> * a0, std::pair<long, long> * a1, std::pair<long, long> * a2, std::random_access_iterator_tag const & a3, int * a4); }
namespace std { template<> std::pair<long, long> * __fastcall __copy<std::pair<long, long> *, std::pair<long, long> *, int>(std::pair<long, long> * a0, std::pair<long, long> * a1, std::pair<long, long> * a2, std::random_access_iterator_tag const & a3, int * a4) { Did('c', (long)a0, (long)a1, (long)a2, (long)a4); return (std::pair<long, long>*)0x99; } }
int main()
{
    typedef std::pair<long, long> E; const std::__false_type& tag = *(std::__false_type*)0; CHECK(((long)std::__copy_ptrs<E*, E*>((E*)0x10, (E*)0x20, (E*)0x30, tag) == 0x99)); WAS 'c', 0x10, 0x20, 0x30, 0); END;
    if (g_bad) { printf("00592d22 FAIL\n"); return 1; }
    printf("00592d22_TEST PASS\n");
    return 0;
}
