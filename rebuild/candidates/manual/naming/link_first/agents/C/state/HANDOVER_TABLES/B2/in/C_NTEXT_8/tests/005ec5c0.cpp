// Behaviour test of 0x005EC5C0, run on the object of the row: every handle lets go: the last one tells its primitive first, the primitive ends with its last user; then all handles are destroyed
#define ROW "005ec5c0"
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
static void __fastcall Handle(void* self, int, unsigned flags) { Did('x', (long)self, flags); }
static void __fastcall Bad(void* self, int) { Did('!'); }
static void __fastcall Destroy(void* self, int) { Did('D', (long)self); }
static void __fastcall Last(void* self, int, void* handle) { Did('l', (long)self, (long)handle); }
class CTCTavernGame;
class CEnginePrimitiveHandle;
namespace std { struct random_access_iterator_tag; }
class CTCTavernGame { protected: void ClearBox();  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> CEnginePrimitiveHandle * __fastcall __copy(CEnginePrimitiveHandle * a0, CEnginePrimitiveHandle * a1, CEnginePrimitiveHandle * a2, std::random_access_iterator_tag const & a3, int * a4); }
namespace std { template<> CEnginePrimitiveHandle * __fastcall __copy<CEnginePrimitiveHandle *, CEnginePrimitiveHandle *, int>(CEnginePrimitiveHandle * a0, CEnginePrimitiveHandle * a1, CEnginePrimitiveHandle * a2, std::random_access_iterator_tag const & a3, int * a4) { Did('c', (long)a0, (long)a1, (long)a2); return a2; } }
int main()
{
    static long m[0x60 / 4], p[2][2], h[4][2]; static void* handles[1] = { (void*)Handle }; static void* table[4] = { (void*)Bad, (void*)Destroy, (void*)Bad, (void*)Last }; int i; for (i = 0; i < 4; ++i) h[i][0] = (long)handles;
    p[0][0] = p[1][0] = (long)table; p[0][1] = 1; p[1][1] = 3; h[0][1] = (long)p[0]; h[2][1] = h[3][1] = (long)p[1]; m[0x50 / 4] = (long)h; m[0x54 / 4] = (long)(h + 4); m[0x58 / 4] = 0x55; m[0x44 / 4] = 0x66;
    ((CTCTavernGame*)m)->ClearBox(); WAS 'l', (long)p[0], (long)h[0]); WAS 'D', (long)p[0]); WAS 'c', (long)(h + 4), (long)(h + 4), (long)h); for (i = 0; i < 4; ++i) WAS 'x', (long)h[i]); END;
    CHECK(p[0][1] == 0 && p[1][1] == 1 && !h[0][1] && !h[2][1] && !h[3][1]); CHECK(m[0x50 / 4] == (long)h && m[0x54 / 4] == (long)h && m[0x58 / 4] == 0x55 && m[0x44 / 4] == 0x66);
    ((CTCTavernGame*)m)->ClearBox(); WAS 'c', (long)h, (long)h, (long)h); END;
    if (g_bad) { printf("005ec5c0 FAIL\n"); return 1; }
    printf("005ec5c0_TEST PASS\n");
    return 0;
}
