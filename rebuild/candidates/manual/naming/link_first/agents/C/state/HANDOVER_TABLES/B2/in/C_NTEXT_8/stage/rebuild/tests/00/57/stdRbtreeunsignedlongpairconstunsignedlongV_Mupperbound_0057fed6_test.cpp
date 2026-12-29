// Behaviour test of 0x0057FED6, run on the object of the row: the first node with a larger key, the head when there is none
#define ROW "0057fed6"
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
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Rb_tree_node; }
namespace std { template<> class _Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> >, std::less<void *>, std::allocator<std::pair<void *const, float> > > { private: std::_Rb_tree_node<std::pair<void *const, float> > * _M_upper_bound(void *const & a0) const;  friend int __cdecl ::main(); }; }
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
int main()
{
    static long head[4], n[5][6]; long tree[2] = { (long)head, 5 }; int i; for (i = 0; i < 5; ++i) n[i][4] = 10 * (i + 1);   // 40 above 20 (10, 30) and 50
    head[1] = (long)n[3]; n[3][2] = (long)n[1]; n[3][3] = (long)n[4]; n[1][2] = (long)n[0]; n[1][3] = (long)n[2]; n[4][4] = 0x80000000;
    typedef std::pair<void* const, float> V; typedef std::_Rb_tree<void*, V, std::_Select1st<V>, std::less<void*>, std::allocator<V> > T;
    for (unsigned long key = 0; key < 60; ++key) { Stack(); CHECK((void*)((const T*)tree)->_M_upper_bound((void*)key) == (void*)(key < 40 ? n[key / 10] : n[4])); } Stack(); CHECK((void*)((const T*)tree)->_M_upper_bound((void*)0x80000000) == (void*)head); head[1] = 0; Stack(); CHECK((void*)((const T*)tree)->_M_upper_bound((void*)1) == (void*)head);
    if (g_bad) { printf("0057fed6 FAIL\n"); return 1; }
    printf("0057fed6_TEST PASS\n");
    return 0;
}
