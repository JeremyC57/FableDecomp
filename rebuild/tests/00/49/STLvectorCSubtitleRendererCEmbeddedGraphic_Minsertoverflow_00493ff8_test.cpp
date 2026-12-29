// Behaviour test of 0x00493FF8, run on the object of the row: the list gets room for itself and the larger of itself and the new elements; the elements before the place, the new ones and, unless the place is the end, the rest are copied over, the old room is given back
#define ROW "00493ff8"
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
#include <malloc.h>
static bool g_say;
class CSubtitleRenderer;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __false_type; }
class CSubtitleRenderer { public: class CEmbeddedGraphic;  friend int __cdecl ::main(); };
namespace std { template<> class vector<CSubtitleRenderer::CEmbeddedGraphic, std::allocator<CSubtitleRenderer::CEmbeddedGraphic> > { protected: void _M_insert_overflow(CSubtitleRenderer::CEmbeddedGraphic * a0, CSubtitleRenderer::CEmbeddedGraphic const & a1, std::__false_type const & a2, unsigned int a3, bool a4);  friend int __cdecl ::main(); }; }
int main()
{
    typedef CSubtitleRenderer::CEmbeddedGraphic E; long x[4]; int i, k; for (k = 0; k < 4; ++k) x[k] = 0x900 + k;
    g_say = true; g_watch = true;
    struct SCase { int Had, Place, New; bool AtEnd; int Room; }; static const SCase table[] = { { 3, 1, 1, false, 6 }, { 3, 3, 1, true, 6 }, { 3, 0, 2, false, 6 }, { 1, 0, 4, false, 5 }, { 2, 1, 3, true, 5 }, { 4, 2, 3, false, 8 }, { 0, 0, 1, true, 1 }, { 0, 0, 2, true, 2 }, { 3, 3, 0, true, 6 } };
    for (i = 0; i < (int)(sizeof table / sizeof table[0]); ++i) {
        const SCase& q = table[i]; long* old = q.Had ? (long*)malloc(q.Had * 16) : 0; for (k = 0; k < q.Had * 4; ++k) old[k] = 0x100 + k; long v[3] = { (long)old, (long)old + q.Had * 16, (long)old + q.Had * 16 };
        ((std::vector<E>*)v)->_M_insert_overflow((E*)(old + q.Place * 4), *(const E*)x, *(const std::__false_type*)0, q.New, q.AtEnd);
        int copies = q.Place + q.New + (q.AtEnd ? 0 : q.Had - q.Place); long* n = (long*)v[0]; if (old) WAS 'f', (long)old); END; CHECK(n != 0 && _msize(n) == (unsigned)(q.Room * 16));    // as many bytes as the room needs, no more
        CHECK(n != 0 && n != old && v[1] == v[0] + copies * 16 && v[2] == v[0] + q.Room * 16); for (k = 0; k < copies * 4; ++k) { int e = k / 4; CHECK(n[k] == (e < q.Place ? 0x100 + k : e < q.Place + q.New ? 0x900 + k % 4 : 0x100 + k - q.New * 4)); }
    }
    if (g_bad) { printf("00493ff8 FAIL\n"); return 1; }
    printf("00493ff8_TEST PASS\n");
    return 0;
}
