// Behaviour test of 0x00476DC3, run on the object of the row: the list and then the nine values are handed over in the order of the file
#define ROW "00476dc3"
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
class CEnvironmentThemeDaySetDef;
class CPersistContext;
class CRGBColour;
class CEnvironmentThemeDef;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CEnvironmentThemeDaySetDef { public: virtual void Transfer(CPersistContext & a0);  friend int __cdecl ::main(); };
class CPersistContext { public: template <class A0> void Transfer(CRGBColour & a0); public: template <class A0> void Transfer(long & a0); public: template <class A0> void Transfer(float & a0); public: template <class A0> void TransferVectorOfSubComponents(std::vector<CEnvironmentThemeDef, std::allocator<CEnvironmentThemeDef> > & a0);  friend int __cdecl ::main(); };
template<> void CPersistContext::Transfer<CRGBColour>(CRGBColour & a0) { Did('c', (long)this, (long)&a0); }
template<> void CPersistContext::Transfer<long>(long & a0) { Did('l', (long)this, (long)&a0); }
template<> void CPersistContext::Transfer<float>(float & a0) { Did('f', (long)this, (long)&a0); }
template<> void CPersistContext::TransferVectorOfSubComponents<CEnvironmentThemeDef>(std::vector<CEnvironmentThemeDef, std::allocator<CEnvironmentThemeDef> > & a0) { Did('v', (long)this, (long)&a0); }
int main()
{
    static long def[0x70 / 4]; long p = (long)def; ((CEnvironmentThemeDaySetDef*)def)->CEnvironmentThemeDaySetDef::Transfer(*(CPersistContext*)0x1234);
    WAS 'v', 0x1234, p + 0x3c); for (long o = 0x48; o <= 0x5c; o += 4) WAS 'f', 0x1234, p + o); WAS 'l', 0x1234, p + 0x60); WAS 'c', 0x1234, p + 0x64); WAS 'f', 0x1234, p + 0x68); END;
    if (g_bad) { printf("00476dc3 FAIL\n"); return 1; }
    printf("00476dc3_TEST PASS\n");
    return 0;
}
