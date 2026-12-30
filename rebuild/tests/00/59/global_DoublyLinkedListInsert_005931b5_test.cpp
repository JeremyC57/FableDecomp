// Behaviour test of 0x005931B5, run on the object of the row: a new node stands before the place, the ring is closed on both sides, the new place comes back
#define ROW "005931b5"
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
namespace NUISystem { class CEditBox; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _List_iterator; }
namespace std { template<> class list<NUISystem::CEditBox *, std::allocator<NUISystem::CEditBox *> > { public: std::_List_iterator<NUISystem::CEditBox *, std::_Nonconst_traits<NUISystem::CEditBox *> > insert(std::_List_iterator<NUISystem::CEditBox *, std::_Nonconst_traits<NUISystem::CEditBox *> > a0, NUISystem::CEditBox *const & a1);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _List_iterator<NUISystem::CEditBox *, std::_Nonconst_traits<NUISystem::CEditBox *> > {  public: void* Node; _List_iterator(void* node) : Node(node) { } friend int __cdecl ::main(); }; }
int main()
{
    typedef NUISystem::CEditBox* T; typedef std::list<T> L; typedef std::_List_iterator<T, std::_Nonconst_traits<T> > I; long head[3], a[3]; head[0] = head[1] = (long)a; a[0] = a[1] = (long)head; long list[1] = { (long)head }; T value = (T)0x44;
    long* n = (long*)((L*)list)->insert(I(a), value).Node; CHECK(n != a && n != head && n[0] == (long)a && n[1] == (long)head && n[2] == 0x44 && head[0] == (long)n && head[1] == (long)a && a[1] == (long)n && a[0] == (long)head);
    long* e = (long*)((L*)list)->insert(I(head), value).Node; CHECK(e[0] == (long)head && e[1] == (long)a && head[1] == (long)e && a[0] == (long)e && head[0] == (long)n);
    if (g_bad) { printf("005931b5 FAIL\n"); return 1; }
    printf("LISTINSERT_005931b5_PASS\n");
    return 0;
}
