// Behaviour test of 0x0059AC9F, run on the object of the row: the map has room for the nodes and one more on both sides, 8 at least; the nodes stand in the middle, the two ends point into the first and the last
#define ROW "0059ac9f"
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
#include <malloc.h>
namespace NUISystem { class CComponent; }
namespace std { template <class> class allocator; }
namespace std { template <class, class> class _Deque_base; }
namespace std { template<> class _Deque_base<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > { protected: void _M_initialize_map(unsigned int a0); protected: void _M_create_nodes(NUISystem::CComponent *** a0, NUISystem::CComponent *** a1);  friend int __cdecl ::main(); }; }
void std::_Deque_base<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >::_M_create_nodes(NUISystem::CComponent *** a0, NUISystem::CComponent *** a1) { Did('n', (long)a0, (long)a1); long node = 0x10000; for (; a0 != a1; ++a0, node += 0x1000) *(long*)a0 = node; }
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
int main()
{
    typedef std::_Deque_base<NUISystem::CComponent *, std::allocator<NUISystem::CComponent * > > B; static const unsigned sizes[8] = { 0, 1, 31, 32, 33, 192, 224, 1283 };
    for (int i = 0; i < 8; ++i) {
        long m[11]; memset(m, 0x55, sizeof m); unsigned n = sizes[i], nodes = n / 32 + 1, room = nodes + 2 > 8 ? nodes + 2 : 8; Stack(); ((B*)m)->_M_initialize_map(n); long** map = (long**)m[8]; long** first = map + (room - nodes) / 2; long** last = first + nodes - 1;
        CHECK((unsigned)m[9] == room && _msize(map) == room * 4); WAS 'n', (long)first, (long)(first + nodes)); END;
        CHECK(m[0] == (long)*first && m[1] == (long)*first && m[2] == (long)*first + 128 && m[3] == (long)first); CHECK(m[4] == (long)*last + (long)(n % 32) * 4 && m[5] == (long)*last && m[6] == (long)*last + 128 && m[7] == (long)last); CHECK(m[10] == 0x55555555);
    }
    if (g_bad) { printf("0059ac9f FAIL\n"); return 1; }
    printf("0059ac9f_TEST PASS\n");
    return 0;
}
