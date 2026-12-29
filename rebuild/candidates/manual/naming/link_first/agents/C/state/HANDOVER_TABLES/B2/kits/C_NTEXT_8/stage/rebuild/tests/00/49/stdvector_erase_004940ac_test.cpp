// Behaviour test of 0x004940AC, run on the object of the row: the elements behind the range move down, the ones that are left over are destroyed, the place comes back
#define ROW "004940ac"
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
class CSubtitleRenderer;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CWideString;
class CSubtitleRenderer { public: class CEmbeddedHighlight;  friend int __cdecl ::main(); };
namespace std { template<> class vector<CSubtitleRenderer::CEmbeddedHighlight, std::allocator<CSubtitleRenderer::CEmbeddedHighlight> > { public: CSubtitleRenderer::CEmbeddedHighlight * erase(CSubtitleRenderer::CEmbeddedHighlight * a0, CSubtitleRenderer::CEmbeddedHighlight * a1);  friend int __cdecl ::main(); }; }
class CWideString { public: ~CWideString(); public: CWideString const & operator=(CWideString const & a0);  friend int __cdecl ::main(); };
CWideString::~CWideString() { Did('~', (long)this); }
CWideString const & CWideString::operator=(CWideString const & a0) { Did('=', (long)this, (long)&a0); *(long*)this = *(const long*)&a0; return *this; }
void __cdecl operator delete(void * a0) { }
int main()
{
    typedef CSubtitleRenderer::CEmbeddedHighlight E; long e[5][5]; int i, k; for (i = 0; i < 5; ++i) for (k = 0; k < 5; ++k) e[i][k] = k < 4 ? 10 * i + k : 0x55555500 | (i & 1); long v[3] = { (long)e, (long)(e + 5), 0x77 }; std::vector<E>* p = (std::vector<E>*)v;
    CHECK((void*)p->erase((E*)(e + 1), (E*)(e + 3)) == e + 1); WAS '=', (long)e[1], (long)e[3]); WAS '=', (long)e[2], (long)e[4]); WAS '~', (long)e[3]); WAS '~', (long)e[4]); END; CHECK(v[0] == (long)e && v[1] == (long)(e + 3) && v[2] == 0x77);
    for (k = 0; k < 4; ++k) CHECK(e[1][k] == 30 + k && e[2][k] == 40 + k && e[0][k] == k); CHECK((e[1][4] & 1) == 1 && (e[2][4] & 1) == 0); CHECK((void*)p->erase((E*)(e + 3), (E*)(e + 3)) == e + 3); END; CHECK(v[1] == (long)(e + 3));
    if (g_bad) { printf("004940ac FAIL\n"); return 1; }
    printf("004940ac_TEST PASS\n");
    return 0;
}
