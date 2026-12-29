// Behaviour test of 0x006611F7, run on the object of the row: every value from first to last is put at the end of the target, in the order of the tree; the target comes back
#define ROW "006611f7"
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
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template <class> class back_insert_iterator; }
namespace std { template <class> struct _Const_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { struct input_iterator_tag; }
namespace std { template <class> class _Rb_global; }
namespace std { struct _Rb_tree_node_base; }
namespace std { template<> class vector<long, std::allocator<long> > { public: void push_back(long const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class back_insert_iterator<std::vector<long, std::allocator<long> > > {  public: void* Container; explicit back_insert_iterator(void* container) : Container(container) { } friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<long, std::_Const_traits<long> > {  public: void* Node; _Rb_tree_iterator(void* node) : Node(node) { } friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_global<bool> { public: static std::_Rb_tree_node_base * __cdecl _M_increment(std::_Rb_tree_node_base * a0);  friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1, class A2> std::back_insert_iterator<std::vector<long, std::allocator<long> > > __fastcall __copy(std::_Rb_tree_iterator<long, std::_Const_traits<long> > a0, std::_Rb_tree_iterator<long, std::_Const_traits<long> > a1, std::back_insert_iterator<std::vector<long, std::allocator<long> > > a2, std::input_iterator_tag const & a3, int * a4); }
std::_Rb_tree_node_base * __cdecl std::_Rb_global<bool>::_M_increment(std::_Rb_tree_node_base * a0) { Did('+', (long)a0); return *(std::_Rb_tree_node_base**)((long*)a0 + 1); }
void std::vector<long, std::allocator<long> >::push_back(long const & a0) { Did('p', (long)this, (long)&a0, a0); }
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
int main()
{
    typedef std::_Rb_tree_iterator<long, std::_Const_traits<long> > I; typedef std::back_insert_iterator<std::vector<long> > O; static long n[4][5]; int i; for (i = 0; i < 3; ++i) { n[i][1] = (long)n[i + 1]; n[i][4] = 10 + i; }
#define COPY(a, b) std::__copy<I, O, int>(I((void*)(a)), I((void*)(b)), O((void*)0x30), *(std::input_iterator_tag*)0, 0).Container
    Stack(); CHECK(COPY(n[0], n[3]) == (void*)0x30); for (i = 0; i < 3; ++i) { WAS 'p', 0x30, (long)&n[i][4], 10 + i); WAS '+', (long)n[i]); } END; Stack(); CHECK(COPY(n[1], n[2]) == (void*)0x30); WAS 'p', 0x30, (long)&n[1][4], 11); WAS '+', (long)n[1]); END; Stack(); CHECK(COPY(n[1], n[1]) == (void*)0x30); END;
    if (g_bad) { printf("006611f7 FAIL\n"); return 1; }
    printf("006611f7_TEST PASS\n");
    return 0;
}
