// Behaviour test of 0x00655C55, run on the object of the row: both ends, the map and its size start at 0, then the map is made for the number
#define ROW "00655c55"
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
class CCharString;
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class, class> class _Deque_base; }
namespace std { template<> class _Deque_base<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > > { public: _Deque_base(std::allocator<std::pair<CCharString, long> > const & a0, unsigned int a1); protected: void _M_initialize_map(unsigned int a0);  friend int __cdecl ::main(); }; }
void std::_Deque_base<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > >::_M_initialize_map(unsigned int a0) { int zero = 1; for (int i = 0; i < 10; ++i) if (((long*)this)[i]) zero = 0; Did('i', (long)this, (long)a0, zero); }
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
int main()
{
    typedef std::_Deque_base<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > > B; long m[11]; memset(m, 0x55, sizeof m); Stack(); new (m) B(*(std::allocator<std::pair<CCharString, long> >*)0x40, 77); WAS 'i', (long)m, 77, 1); END; for (int i = 0; i < 10; ++i) CHECK(m[i] == 0); CHECK(m[10] == 0x55555555);
    if (g_bad) { printf("00655c55 FAIL\n"); return 1; }
    printf("00655c55_TEST PASS\n");
    return 0;
}
