// Behaviour test of 0x00531E90, run on the object of the row: the kind goes to +0xd4, the list of the deletion is assigned to the one at +0xd8; then the nodes and the ring of the argument are given back
#define ROW "00531e90"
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
static long g_ring;
namespace NUISystem { class CComponent; }
namespace NUISystem { class CDeletion; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace NUISystem { class CDeletion {  public: long Kind; void* List; CDeletion(long kind, void* list) : Kind(kind), List(list) { } friend int __cdecl ::main(); }; }
namespace NUISystem { class CComponent { public: virtual void SetDeletion(NUISystem::CDeletion a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class list<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > { public: std::list<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > & operator=(std::list<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > const & a0);  friend int __cdecl ::main(); }; }
std::list<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > & std::list<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >::operator=(std::list<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > const & a0) { Did('=', (long)this, *(const long*)&a0); return *this; }
int main()
{
    static long raw[0x80]; int i; for (i = 0; i < 0x80; ++i) raw[i] = 0x55555555; L* ring = Ring(); L* one = Add(ring, 1); L* two = Add(ring, 2); g_watch = true; g_ring = (long)ring;
    ((NUISystem::CComponent*)raw)->NUISystem::CComponent::SetDeletion(NUISystem::CDeletion(7, ring)); WAS '=', (long)raw + 0xd8, (long)ring); WAS 'f', (long)one); WAS 'f', (long)two); WAS 'f', (long)ring); END;
    for (i = 0; i < 0x80; ++i) CHECK(raw[i] == (i == 0xd4 / 4 ? 7 : 0x55555555));
    if (g_bad) { printf("00531e90 FAIL\n"); return 1; }
    printf("00531e90_TEST PASS\n");
    return 0;
}
