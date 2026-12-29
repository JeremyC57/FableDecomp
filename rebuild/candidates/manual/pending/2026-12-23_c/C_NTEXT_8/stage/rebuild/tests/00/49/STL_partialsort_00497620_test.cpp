// Behaviour test of 0x00497620, run on the object of the row: a heap of the first part, every later value below its top changes places with it, then the first part is sorted
#define ROW "00497620"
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
class CWideString { public: unsigned short const * GetAsCharArray() const; public: ~CWideString(); public: CWideString(CWideString const & a0); public: CWideString const & operator=(CWideString const & a0);  public: const unsigned short* p; CWideString() : p(0) { ++g_live; } CWideString(const unsigned short* text) : p(text) { ++g_live; } friend int __cdecl ::main(); };
namespace NGameComponentHelpers { class CCaseInsensitiveStringCompare { public: long v; }; }
void __fastcall __partial_sort(CWideString * a0, CWideString * a1, CWideString * a2, CWideString * a3, NGameComponentHelpers::CCaseInsensitiveStringCompare a4);
unsigned short const * CWideString::GetAsCharArray() const { return p; }
CWideString::~CWideString() { --g_live; }
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __adjust_heap(CWideString * a0, int a1, int a2, CWideString a3, NGameComponentHelpers::CCaseInsensitiveStringCompare a4); }
namespace std { template<> void __fastcall __adjust_heap<CWideString *, int, CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare>(CWideString * a0, int a1, int a2, CWideString a3, NGameComponentHelpers::CCaseInsensitiveStringCompare a4) { Did('a', (long)a0, a1, a2, (long)a3.p); } }
CWideString::CWideString(CWideString const & a0) { p = a0.p; ++g_live; }
CWideString const & CWideString::operator=(CWideString const & a0) { p = a0.p; return *this; }
namespace std { template <class A0, class A1> void __fastcall sort_heap(CWideString * a0, CWideString * a1, NGameComponentHelpers::CCaseInsensitiveStringCompare a2); }
namespace std { template<> void __fastcall sort_heap<CWideString *, NGameComponentHelpers::CCaseInsensitiveStringCompare>(CWideString * a0, CWideString * a1, NGameComponentHelpers::CCaseInsensitiveStringCompare a2) { Did('s', (long)a0, (long)a1); } }
void __fastcall __make_heap(CWideString * a0, CWideString * a1, NGameComponentHelpers::CCaseInsensitiveStringCompare a2, CWideString * a3, int * a4) { Did('m', (long)a0, (long)a1, (long)a3, (long)a4); }
int main()
{
    { static NGameComponentHelpers::CCaseInsensitiveStringCompare cmp; CWideString v[5]; v[0].p = C; v[1].p = B; v[2].p = D_; v[3].p = A; v[4].p = C;
    __partial_sort(v, v + 2, v + 5, 0, cmp); WAS 'm', (long)v, (long)(v + 2)); WAS 'a', (long)v, 0, 2, (long)A); WAS 's', (long)v, (long)(v + 2)); END; CHECK(v[2].p == D_ && v[3].p == C && v[4].p == C && g_live == 5);
    __partial_sort(v, v + 2, v + 2, 0, cmp); WAS 'm', (long)v, (long)(v + 2)); WAS 's', (long)v, (long)(v + 2)); END; }
    CHECK(g_live == 0);
    if (g_bad) { printf("00497620 FAIL\n"); return 1; }
    printf("00497620_TEST PASS\n");
    return 0;
}
