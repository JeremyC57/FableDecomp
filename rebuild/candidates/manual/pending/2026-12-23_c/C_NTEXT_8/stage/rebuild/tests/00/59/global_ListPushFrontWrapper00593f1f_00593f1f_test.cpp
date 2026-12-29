// Behaviour test of 0x00593F1F, run on the object of the row: the value is put in before the end of the list
#define ROW "00593f1f"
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
namespace NUISystem { class CComponent; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _List_iterator; }
namespace std { template<> class list<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > { public: void push_back(std::pair<NUISystem::CComponent *, NUISystem::CComponent *> const & a0); public: std::_List_iterator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > insert(std::_List_iterator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > a0, std::pair<NUISystem::CComponent *, NUISystem::CComponent *> const & a1);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _List_iterator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > {  public: void* Node; _List_iterator(void* node) : Node(node) { } friend int __cdecl ::main(); }; }
std::_List_iterator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > std::list<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > >::insert(std::_List_iterator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > a0, std::pair<NUISystem::CComponent *, NUISystem::CComponent *> const & a1) { Did('i', (long)this, (long)a0.Node, (long)&a1); return a0; }
int main()
{
    long node[2]; long list[1] = { (long)node }, value[2]; ((std::list<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> >*)list)->push_back(*(std::pair<NUISystem::CComponent *, NUISystem::CComponent *>*)value); WAS 'i', (long)list, (long)node, (long)value); END; CHECK(list[0] == (long)node);
    if (g_bad) { printf("00593f1f FAIL\n"); return 1; }
    printf("LISTPUSH_00593f1f_PASS\n");
    return 0;
}
