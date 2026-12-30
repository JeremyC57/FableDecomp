// Behaviour test of 0x006C91E0, run on the object of the row: a new node of 0x24 bytes with a copy of the value stands before the end of the list
#define ROW "006c91e0"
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
class CWitnessesSearchingDeed;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
class CWitnessesSearchingDeed { public: CWitnessesSearchingDeed(CWitnessesSearchingDeed const & a0);  friend int __cdecl ::main(); };
namespace std { template<> class list<CWitnessesSearchingDeed, std::allocator<CWitnessesSearchingDeed> > { public: void push_back(CWitnessesSearchingDeed const & a0);  friend int __cdecl ::main(); }; }
CWitnessesSearchingDeed::CWitnessesSearchingDeed(CWitnessesSearchingDeed const & a0) { Did('c', (long)this, (long)&a0); }
int main()
{
    g_read = g_did = 0;
    long head[2], a[2], b[2]; head[0] = (long)b; b[1] = (long)head; b[0] = (long)a; a[1] = (long)b; head[1] = (long)a; a[0] = (long)head; long list[1] = { (long)head }; typedef std::list<CWitnessesSearchingDeed> L; FILL; ((L*)list)->push_back(*(const CWitnessesSearchingDeed*)0x44); long* n = (long*)head[1];
    WAS 'c', (long)(n + 2), 0x44); END; CHECK(n != a && n != b && n[0] == (long)head && n[1] == (long)a && a[0] == (long)n && a[1] == (long)b && head[0] == (long)b && b[0] == (long)a && list[0] == (long)head); free(n);
    if (g_bad) { printf("006c91e0 FAIL\n"); return 1; }
    printf("006c91e0_TEST PASS\n");
    return 0;
}
