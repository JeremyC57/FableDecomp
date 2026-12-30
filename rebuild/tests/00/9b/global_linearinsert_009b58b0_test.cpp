// Behaviour test of 0x009B58B0, run on the object of the row: a value below the first one goes to the front, the others move up; any other goes on to the search from the end
#define ROW "009b58b0"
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
namespace std { template <class> struct less; }
class CWideString { public: bool operator<(CWideString const & a0) const; public: CWideString(CWideString const & a0); public: ~CWideString(); public: CWideString const & operator=(CWideString const & a0);  public: const unsigned short* p; CWideString() : p(0) { ++g_live; } CWideString(const unsigned short* text) : p(text) { ++g_live; } friend int __cdecl ::main(); };
namespace std { template<> struct less<CWideString> { }; }
namespace std { template <class A0, class A1, class A2> void __fastcall __linear_insert(CWideString * a0, CWideString * a1, CWideString a2, std::less<CWideString> a3); }
bool CWideString::operator<(CWideString const & a0) const { Did('<', (long)p, (long)a0.p); return (*p | 32) < (*a0.p | 32); }
namespace std { template <class A0, class A1, class A2> void __fastcall __unguarded_linear_insert(CWideString * a0, CWideString a1, std::less<CWideString> a2); }
namespace std { template<> void __fastcall __unguarded_linear_insert<CWideString *, CWideString, std::less<CWideString> >(CWideString * a0, CWideString a1, std::less<CWideString> a2) { Did('u', (long)a0, (long)a1.p); } }
CWideString::CWideString(CWideString const & a0) { p = a0.p; ++g_live; }
CWideString::~CWideString() { --g_live; }
CWideString const & CWideString::operator=(CWideString const & a0) { p = a0.p; return *this; }
namespace std { template <class A0, class A1> CWideString * __fastcall copy_backward(CWideString * a0, CWideString * a1, CWideString * a2); }
namespace std { template<> CWideString * __fastcall copy_backward<CWideString *, CWideString *>(CWideString * a0, CWideString * a1, CWideString * a2) { Did('c', (long)a0, (long)a1, (long)a2); return a2; } }
int main()
{
    { static std::less<CWideString> cmp; CWideString v[4]; v[0].p = B; v[1].p = D_; v[2].p = E;
    std::__linear_insert<CWideString*, CWideString, std::less<CWideString> >(v, v + 3, CWideString(A), cmp); WAS '<', (long)A, (long)B); WAS 'c', (long)v, (long)(v + 3), (long)(v + 4)); END; CHECK(v[0].p == A && g_live == 4);
    v[0].p = B; std::__linear_insert<CWideString*, CWideString, std::less<CWideString> >(v, v + 3, CWideString(C), cmp); WAS '<', (long)C, (long)B); WAS 'u', (long)(v + 3), (long)C); END; CHECK(v[0].p == B && g_live == 4); }
    CHECK(g_live == 0);
    if (g_bad) { printf("009b58b0 FAIL\n"); return 1; }
    printf("009b58b0_TEST PASS\n");
    return 0;
}
