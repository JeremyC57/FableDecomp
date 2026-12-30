// Behaviour test of 0x00AE8490, run on the object of the row: a fresh group goes to the end of the list and is destroyed after that: a hundred thousand rounds with 32 KB each would else use up the memory of the process
#define ROW "00ae8490"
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
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static bool g_empty;
class C3DGroup2;
template <class> class CArray;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class C3DGroup2 { public: C3DGroup2();  public: long v[4]; friend int __cdecl ::main(); };
namespace std { template<> class vector<C3DGroup2, std::allocator<C3DGroup2> > { public: void push_back(C3DGroup2 const & a0);  friend int __cdecl ::main(); }; }
template<> class CArray<C3DGroup2> : public std::vector<C3DGroup2, std::allocator<C3DGroup2> > { public: void push_back();  friend int __cdecl ::main(); };
void std::vector<C3DGroup2, std::allocator<C3DGroup2> >::push_back(C3DGroup2 const & a0) { const long* g = (const long*)&a0; Did('p', (long)this, g[0], g[1] && g[1] == g[2]); }
C3DGroup2::C3DGroup2() { long* g = (long*)this; Did('c'); g[0] = 77; g[1] = g[2] = g[3] = g_empty ? 0 : (long)malloc(32768); }
int main()
{
    CArray<C3DGroup2>* list = (CArray<C3DGroup2>*)0x5000; (Dirty(), list)->push_back(); WAS 'c'); WAS 'p', 0x5000, 77, 1); END; g_empty = true; (Dirty(), list)->push_back(); WAS 'c'); WAS 'p', 0x5000, 77, 0); END; g_empty = false;
    for (int k = 0; k < 100000 && !g_bad; ++k) { (Dirty(), list)->push_back(); CHECK(g_calls[1].A[2] == 1); g_did = 0; }
    if (g_bad) { printf("00ae8490 FAIL\n"); return 1; }
    printf("00ae8490_TEST PASS\n");
    return 0;
}
