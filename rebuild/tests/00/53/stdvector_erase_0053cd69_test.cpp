// Behaviour test of 0x0053CD69, run on the object of the row: the elements behind the range move down, the ones left over at the end are ended, the place comes back
#define ROW "0053cd69"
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
namespace NUISystem { class CUIState; }
namespace std { template <class> struct less; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class> class map; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace NUISystem { class CUIState { public: long v; }; }
namespace std { template<> struct less<unsigned long> { }; }
namespace std { template<> struct pair<unsigned long const, NUISystem::CUIState> { }; }
namespace std { template<> class vector<std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > >, std::allocator<std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > > > { public: std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > * erase(std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > * a0, std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > * a1);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Select1st<std::pair<unsigned long const, NUISystem::CUIState> > { }; }
namespace std { template<> class _Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > { public: std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > & operator=(std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > const & a0); public: ~_Rb_tree();  friend int __cdecl ::main(); }; }
std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > & std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > >::operator=(std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > const & a0) { Did('=', (long)this, (long)&a0); memcpy(this, &a0, 12); return *this; }
std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > >::~_Rb_tree() { Did('x', (long)this); }
void __cdecl operator delete(void * a0) { }
int main()
{
    typedef std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > E; typedef std::vector<E> V; long m[6][3]; int first, last, i, k;
    for (first = 0; first <= 5; ++first) for (last = first; last <= 5; ++last) {
        for (i = 0; i < 6; ++i) for (k = 0; k < 3; ++k) m[i][k] = 0x01010101 * (i * 16 + k + 1); long v[3] = { (long)m[0], (long)m[5], (long)(m + 6) }; int gone = last - first;
        CHECK((void*)((V*)v)->erase((E*)m[first], (E*)m[last]) == m[first]); for (i = first; i + gone < 5; ++i) { WAS '=', (long)m[i], (long)m[i + gone]); } for (i = 5 - gone; i < 5; ++i) { WAS 'x', (long)m[i]); } END;
        CHECK(v[0] == (long)m[0] && v[1] == (long)m[5 - gone] && v[2] == (long)(m + 6)); for (i = 0; i < 5 - gone; ++i) for (k = 0; k < 3; ++k) CHECK(m[i][k] == 0x01010101 * ((i < first ? i : i + gone) * 16 + k + 1));
    }
    if (g_bad) { printf("0053cd69 FAIL\n"); return 1; }
    printf("0053cd69_TEST PASS\n");
    return 0;
}
