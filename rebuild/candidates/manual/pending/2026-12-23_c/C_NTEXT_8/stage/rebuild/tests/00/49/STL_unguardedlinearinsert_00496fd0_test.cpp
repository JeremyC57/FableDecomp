// Behaviour test of 0x00496FD0, run on the object of the row: the value moves down past every larger one, letters without regard to case, and stops at the first that is not larger
#define ROW "00496fd0"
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
static const unsigned short A[] = { 'a', 0 }, B[] = { 'B', 0 }, C[] = { 'c', 0 }, D_[] = { 'D', 0 }, E[] = { 'e', 0 };
class CWideString;
namespace NGameComponentHelpers { class CCaseInsensitiveStringCompare; }
class CWideString { public: unsigned short const * GetAsCharArray() const; public: ~CWideString(); public: CWideString const & operator=(CWideString const & a0);  public: const unsigned short* p; CWideString() : p(0) { ++g_live; } CWideString(const unsigned short* text) : p(text) { ++g_live; } CWideString(const CWideString& other) : p(other.p) { ++g_live; } friend int __cdecl ::main(); };
namespace NGameComponentHelpers { class CCaseInsensitiveStringCompare { public: long v; }; }
namespace std { template <class A0, class A1, class A2> void __fastcall __unguarded_linear_insert(CWideString * a0, CWideString a1, NGameComponentHelpers::CCaseInsensitiveStringCompare a2); }
unsigned short const * CWideString::GetAsCharArray() const { return p; }
CWideString::~CWideString() { --g_live; }
CWideString const & CWideString::operator=(CWideString const & a0) { p = a0.p; return *this; }
int main()
{
    { static NGameComponentHelpers::CCaseInsensitiveStringCompare cmp; CWideString v[5]; v[0].p = A; v[1].p = C; v[2].p = D_; v[3].p = E;
    std::__unguarded_linear_insert<CWideString*, CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare>(v + 4, CWideString(B), cmp); CHECK(v[0].p == A && v[1].p == B && v[2].p == C && v[3].p == D_ && v[4].p == E); CHECK(g_live == 5);
    std::__unguarded_linear_insert<CWideString*, CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare>(v + 4, CWideString(E), cmp); CHECK(v[3].p == D_ && v[4].p == E); CHECK(g_live == 5); }
    CHECK(g_live == 0);
    if (g_bad) { printf("00496fd0 FAIL\n"); return 1; }
    printf("00496fd0_TEST PASS\n");
    return 0;
}
