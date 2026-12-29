// Behaviour test of 0x0053C7D9, run on the object of the row: the first node leaves the list and is given back, the others stay
#define ROW "0053c7d9"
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
static bool g_watch;
extern "C" void __cdecl free(void* p) { if (g_watch) Did('f', (long)p); }    // written down only: nothing that is given back is used again

struct L { L* Next; L* Prev; long Value; };
static L* Ring() { L* n = (L*)malloc(sizeof(L)); n->Next = n->Prev = n; n->Value = 0x55555555; return n; }
static L* Add(L* ring, long value) { L* n = (L*)malloc(sizeof(L)); n->Value = value; n->Next = ring; n->Prev = ring->Prev; ring->Prev->Next = n; ring->Prev = n; return n; }
static bool Holds(L* ring, int count, long a = 0, long b = 0, long c = 0, long d = 0, long e = 0)    // these values in this order, both ways, and no more
{
    long v[5] = { a, b, c, d, e }; L* n = ring->Next; int i; for (i = 0; i < count; ++i, n = n->Next) if (n == ring || n->Value != v[i] || n->Next->Prev != n || n->Prev->Next != n) return false;
    return n == ring && ring->Value == 0x55555555;
}
namespace NUISystem { class CList; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace std { template<> class list<NUISystem::CList *, std::allocator<NUISystem::CList *> > { public: void pop_front();  friend int __cdecl ::main(); }; }
int main()
{
    L* ring = Ring(); L* n[3]; int i; for (i = 0; i < 3; ++i) n[i] = Add(ring, 0x101 + i); long list[1] = { (long)ring }; g_watch = true;
#define POP ((std::list<NUISystem::CList*>*)list)->pop_front()
    POP; WAS 'f', (long)n[0]); END; CHECK(Holds(ring, 2, 0x102, 0x103)); POP; WAS 'f', (long)n[1]); END; CHECK(Holds(ring, 1, 0x103)); POP; WAS 'f', (long)n[2]); END; CHECK(Holds(ring, 0) && ring->Prev == ring && list[0] == (long)ring);
    if (g_bad) { printf("0053c7d9 FAIL\n"); return 1; }
    printf("PASS_0053c7d9\n");
    return 0;
}
