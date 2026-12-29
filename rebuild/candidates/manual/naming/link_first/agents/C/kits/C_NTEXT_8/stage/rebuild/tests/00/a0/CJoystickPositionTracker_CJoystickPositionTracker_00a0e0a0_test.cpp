// Behaviour test of 0x00A0E0A0, run on the object of the row: the list of positions starts empty, with a map of 8 places and one node, then it gets 30 positions at 0, 0
#define ROW "00a0e0a0"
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
class CJoystickPositionTracker;
class C2DVector;
namespace std { template <class> class allocator; }
namespace std { template <class, class> class deque; }
class CJoystickPositionTracker { public: CJoystickPositionTracker();  friend int __cdecl ::main(); };
namespace std { template<> class deque<C2DVector, std::allocator<C2DVector> > { public: void resize(unsigned int a0, C2DVector const & a1);  friend int __cdecl ::main(); }; }
void std::deque<C2DVector, std::allocator<C2DVector> >::resize(unsigned int a0, C2DVector const & a1) { Did('r', (long)this, (long)a0, ((const long*)&a1)[0], ((const long*)&a1)[1]); }
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
int main()
{
    long m[11]; memset(m, 0x55, sizeof m); Stack(); CHECK((void*)new (m) CJoystickPositionTracker == m); WAS 'r', (long)m, 30, 0, 0); END; long** map = (long**)m[8]; long node = (long)map[3];
    CHECK(m[9] == 8 && _msize(map) == 32 && _msize((void*)node) == 128); for (int i = 0; i < 8; i += 4) CHECK(m[i] == node && m[i + 1] == node && m[i + 2] == node + 128 && m[i + 3] == (long)(map + 3)); CHECK(m[10] == 0x55555555);
    if (g_bad) { printf("00a0e0a0 FAIL\n"); return 1; }
    printf("00a0e0a0_TEST PASS\n");
    return 0;
}
