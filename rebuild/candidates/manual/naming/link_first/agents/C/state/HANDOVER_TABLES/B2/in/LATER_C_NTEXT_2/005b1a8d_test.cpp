// Behaviour test of 0x005B1A8D, run on the object of the row: the node of the key in a tree of three; a key beside it, below or above all gives the head
#define ROW "005b1a8d"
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
namespace NUISystem { class CComponent; }
class CWideString;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Rb_tree_node; }
namespace std { template<> class _Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, std::pair<CWideString, long> >, std::_Select1st<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long> > >, std::less<NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long> > > > { private: template <class A0> std::_Rb_tree_node<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long> > > * _M_find(NUISystem::CComponent *const & a0) const;  friend int __cdecl ::main(); }; }
int main()
{
    g_read = g_did = 0;
    typedef NUISystem::CComponent* K; typedef std::pair<K const, std::pair<CWideString, long> > P; typedef std::_Rb_tree<K, P, std::_Select1st<P>, std::less<K>, std::allocator<P> > T; long head[8], n[3][8]; memset(n, 0, sizeof n); long tree[3] = { (long)head, 3, 0 };
    head[1] = (long)n[1]; head[2] = (long)n[0]; head[3] = (long)n[2]; head[4] = 0; n[1][2] = (long)n[0]; n[1][3] = (long)n[2]; n[0][4] = 0x100; n[1][4] = 0x200; n[2][4] = 0x90000000; K key;
    for (int i = 0; i < 3; ++i) for (int d = -1; d < 2; ++d) { key = (K)(n[i][4] + d); CHECK((void*)((const T*)tree)->_M_find<K>(key) == (d ? head : n[i])); }
    key = 0; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head); key = (K)0xffffffff; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head); head[1] = 0; key = (K)0x200; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head); key = 0; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head);
    if (g_bad) { printf("005b1a8d FAIL\n"); return 1; }
    printf("005b1a8d_TEST PASS\n");
    return 0;
}
