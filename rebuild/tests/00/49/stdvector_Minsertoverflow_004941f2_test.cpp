// Behaviour test of 0x004941F2, run on the object of the row: the list gets room for itself and the larger of itself and the new elements; the elements before the place, the new ones and, unless the place is the end, the rest are copied over, the old room is given back
#define ROW "004941f2"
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
static bool g_say;
class CSubtitleRenderer;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __false_type; }
class CWideString;
class CSubtitleRenderer { public: class CEmbeddedHighlight;  friend int __cdecl ::main(); };
namespace std { template<> class vector<CSubtitleRenderer::CEmbeddedHighlight, std::allocator<CSubtitleRenderer::CEmbeddedHighlight> > { protected: void _M_insert_overflow(CSubtitleRenderer::CEmbeddedHighlight * a0, CSubtitleRenderer::CEmbeddedHighlight const & a1, std::__false_type const & a2, unsigned int a3, bool a4); protected: void _M_clear();  friend int __cdecl ::main(); }; }
class CWideString { public: CWideString(CWideString const & a0);  friend int __cdecl ::main(); };
CWideString::CWideString(CWideString const & a0) { if (g_say) Did('y', (long)&a0); *(long*)this = *(const long*)&a0; }
void std::vector<CSubtitleRenderer::CEmbeddedHighlight, std::allocator<CSubtitleRenderer::CEmbeddedHighlight> >::_M_clear() { Did('l', (long)this); }
int main()
{
    typedef CSubtitleRenderer::CEmbeddedHighlight E; long x[5]; int i, k; for (k = 0; k < 5; ++k) x[k] = 0x900 + k;
    g_say = true; 
    struct SCase { int Had, Place, New; bool AtEnd; int Room; }; static const SCase table[] = { { 3, 1, 1, false, 6 }, { 3, 3, 1, true, 6 }, { 3, 0, 2, false, 6 }, { 1, 0, 4, false, 5 }, { 2, 1, 3, true, 5 }, { 4, 2, 3, false, 8 }, { 0, 0, 1, true, 1 }, { 0, 0, 2, true, 2 }, { 3, 3, 0, true, 6 } };
    for (i = 0; i < (int)(sizeof table / sizeof table[0]); ++i) {
        const SCase& q = table[i]; long* old = q.Had ? (long*)malloc(q.Had * 20) : 0; for (k = 0; k < q.Had * 5; ++k) old[k] = 0x100 + k; long v[3] = { (long)old, (long)old + q.Had * 20, (long)old + q.Had * 20 };
        ((std::vector<E>*)v)->_M_insert_overflow((E*)(old + q.Place * 5), *(const E*)x, *(const std::__false_type*)0, q.New, q.AtEnd);
        int copies = q.Place + q.New + (q.AtEnd ? 0 : q.Had - q.Place); long* n = (long*)v[0]; for (k = 0; k < copies; ++k) { long* from = k < q.Place ? old + k * 5 : k < q.Place + q.New ? x : old + (k - q.New) * 5; WAS 'y', (long)(from + 0)); } WAS 'l', (long)v); END; CHECK(n != 0 && _msize(n) == (unsigned)(q.Room * 20));    // as many bytes as the room needs, no more
        CHECK(n != 0 && n != old && v[1] == v[0] + copies * 20 && v[2] == v[0] + q.Room * 20); for (k = 0; k < copies * 5; ++k) { int e = k / 5; CHECK((n[k] & (k % 5 == 4 ? 0xff : -1)) == ((e < q.Place ? 0x100 + k : e < q.Place + q.New ? 0x900 + k % 5 : 0x100 + k - q.New * 5) & (k % 5 == 4 ? 0xff : -1))); }
    }
    if (g_bad) { printf("004941f2 FAIL\n"); return 1; }
    printf("004941f2_TEST PASS\n");
    return 0;
}
