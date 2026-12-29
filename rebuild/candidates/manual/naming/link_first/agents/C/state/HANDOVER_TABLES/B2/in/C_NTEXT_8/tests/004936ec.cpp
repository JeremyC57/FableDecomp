// Behaviour test of 0x004936EC, run on the object of the row: text, place, offset and the split mark go over one by one, and the target comes back
#define ROW "004936ec"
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
class CWideString;
class CSubtitleRenderer { public: class CEmbeddedHighlight;  friend int __cdecl ::main(); };
class CSubtitleRenderer::CEmbeddedHighlight { public: CSubtitleRenderer::CEmbeddedHighlight & operator=(CSubtitleRenderer::CEmbeddedHighlight const & a0);  friend int __cdecl ::main(); };
class CWideString { public: ~CWideString(); public: CWideString const & operator=(CWideString const & a0);  friend int __cdecl ::main(); };
CWideString::~CWideString() { }
CWideString const & CWideString::operator=(CWideString const & a0) { Did('=', (long)this, (long)&a0); *(long*)this = *(const long*)&a0; return *this; }
void __cdecl operator delete(void * a0) { }
int main()
{
    typedef CSubtitleRenderer::CEmbeddedHighlight E; long a[5] = { 1, 2, 3, 4, 0x55555501 }, b[5] = { 9, 9, 9, 9, 0x77777700 }; E& r = (*(E*)b = *(const E*)a); CHECK((void*)&r == b); WAS '=', (long)b, (long)a); END; CHECK(b[0] == 1 && b[1] == 2 && b[2] == 3 && b[3] == 4 && b[4] == 0x77777701);
    if (g_bad) { printf("004936ec FAIL\n"); return 1; }
    printf("004936ec_TEST PASS\n");
    return 0;
}
