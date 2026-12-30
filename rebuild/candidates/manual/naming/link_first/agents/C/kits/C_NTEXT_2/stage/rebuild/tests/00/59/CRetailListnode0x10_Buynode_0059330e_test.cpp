// Behaviour test of 0x0059330E, run on the object of the row: a new node of 0x10 bytes carries the pair, built from the value
#define ROW "0059330e"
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
class CCharString;
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace std { template <class> struct _List_node; }
class CCharString { public: CCharString(CCharString const & a0);  friend int __cdecl ::main(); };
namespace std { template<> class list<std::pair<CCharString, CCharString>, std::allocator<std::pair<CCharString, CCharString> > > { protected: std::_List_node<std::pair<CCharString, CCharString> > * _M_create_node(std::pair<CCharString, CCharString> const & a0);  friend int __cdecl ::main(); }; }
CCharString::CCharString(CCharString const & a0) { Did('p', (long)this, (long)&a0); }
int main()
{
    g_read = g_did = 0;
    typedef std::list<std::pair<CCharString, CCharString> > L; long value[2]; long list[1] = { 0x55 }; long* node = (long*)((L*)list)->_M_create_node(*(std::pair<CCharString, CCharString>*)value);
    CHECK(node != 0 && list[0] == 0x55); WAS 'p', (long)(node + 2), (long)value); WAS 'p', (long)(node + 3), (long)(value + 1)); END; free(node);
    if (g_bad) { printf("0059330e FAIL\n"); return 1; }
    printf("0059330e_TEST PASS\n");
    return 0;
}
