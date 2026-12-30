// Behaviour test of 0x0059332F, run on the object of the row: a new node of 0x10 bytes carries both pointers
#define ROW "0059332f"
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
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace std { template <class> struct _List_node; }
namespace std { template<> class list<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > { protected: std::_List_node<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > * _M_create_node(std::pair<NUISystem::CComponent *, NUISystem::CComponent *> const & a0);  friend int __cdecl ::main(); }; }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<NUISystem::CComponent*, NUISystem::CComponent*> P; long value[2] = { 0x44, 0x48 }; long list[1] = { 0x55 }; long* node = (long*)((std::list<P>*)list)->_M_create_node(*(P*)value);
    CHECK(node && node[2] == 0x44 && node[3] == 0x48 && list[0] == 0x55 && value[0] == 0x44); value[0] = 0x54; long* other = (long*)((std::list<P>*)list)->_M_create_node(*(P*)value); CHECK(other != node && other[2] == 0x54 && node[2] == 0x44); free(node); free(other);
    if (g_bad) { printf("0059332f FAIL\n"); return 1; }
    printf("0059332f_TEST PASS\n");
    return 0;
}
