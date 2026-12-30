// Behaviour test of 0x0066124B, run on the object of the row: first, last and target are handed on, the answer comes back
#define ROW "0066124b"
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
namespace std { struct __false_type; }
namespace std { struct input_iterator_tag; }
namespace std { template<> class back_insert_iterator<std::vector<long, std::allocator<long> > > {  public: void* Container; explicit back_insert_iterator(void* container) : Container(container) { } friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<long, std::_Const_traits<long> > {  public: void* Node; _Rb_tree_iterator(void* node) : Node(node) { } friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1> std::back_insert_iterator<std::vector<long, std::allocator<long> > > __fastcall __copy_aux(std::_Rb_tree_iterator<long, std::_Const_traits<long> > a0, std::_Rb_tree_iterator<long, std::_Const_traits<long> > a1, std::back_insert_iterator<std::vector<long, std::allocator<long> > > a2, std::__false_type const & a3); }
namespace std { template <class A0, class A1, class A2> std::back_insert_iterator<std::vector<long, std::allocator<long> > > __fastcall __copy(std::_Rb_tree_iterator<long, std::_Const_traits<long> > a0, std::_Rb_tree_iterator<long, std::_Const_traits<long> > a1, std::back_insert_iterator<std::vector<long, std::allocator<long> > > a2, std::input_iterator_tag const & a3, int * a4); }
namespace std { template<> std::back_insert_iterator<std::vector<long, std::allocator<long> > > __fastcall __copy<std::_Rb_tree_iterator<long, std::_Const_traits<long> >, std::back_insert_iterator<std::vector<long, std::allocator<long> > >, int>(std::_Rb_tree_iterator<long, std::_Const_traits<long> > a0, std::_Rb_tree_iterator<long, std::_Const_traits<long> > a1, std::back_insert_iterator<std::vector<long, std::allocator<long> > > a2, std::input_iterator_tag const & a3, int * a4) { Did('c', (long)a0.Node, (long)a1.Node, (long)a2.Container, (long)a4); return std::back_insert_iterator<std::vector<long> >((void*)0x99); } }
int main()
{
    typedef std::_Rb_tree_iterator<long, std::_Const_traits<long> > I; typedef std::back_insert_iterator<std::vector<long> > O;
    O o = std::__copy_aux<I, O>(I((void*)0x10), I((void*)0x20), O((void*)0x30), *(std::__false_type*)0); CHECK(o.Container == (void*)0x99); WAS 'c', 0x10, 0x20, 0x30, 0); END;
    if (g_bad) { printf("0066124b FAIL\n"); return 1; }
    printf("BEHAVIOR_OK\n");
    return 0;
}
