// Behaviour test of 0x00B424D0, run on the object of the row: the grid is built, the changed areas are emptied, the bank file throws away what it no longer needs
#define ROW "00b424d0"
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
class CEngineWorldMap;
class CEngineComponentParams;
class CBankFileAsync;
class C2DBoxI;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CEngineWorldMap { public: virtual void FrameStart(CEngineComponentParams const & a0); private: void AutoBuildWorldMapGrid();  friend int __cdecl ::main(); };
class CBankFileAsync { public: void ProcessDisposalList();  friend int __cdecl ::main(); };
namespace std { template<> class vector<C2DBoxI, std::allocator<C2DBoxI> > { public: C2DBoxI * erase(C2DBoxI * a0, C2DBoxI * a1);  friend int __cdecl ::main(); }; }
void CBankFileAsync::ProcessDisposalList() { Did('d', (long)this); }
C2DBoxI * std::vector<C2DBoxI, std::allocator<C2DBoxI> >::erase(C2DBoxI * a0, C2DBoxI * a1) { Did('e', (long)this, (long)a0, (long)a1); return a0; }
void CEngineWorldMap::AutoBuildWorldMapGrid() { Did('g', (long)this); }
int main()
{
    static long m[0x1c4 / 4]; long p = (long)m; int n; for (n = 0; n < 4; n += 3) {
        memset(m, 0x55, sizeof m); m[0x20 / 4] = 0x1000; m[0x24 / 4] = 0x1000 + 4 * n; m[0x1b4 / 4] = 0x111; m[0x1b8 / 4] = 0x222; ((CEngineWorldMap*)m)->CEngineWorldMap::FrameStart(*(CEngineComponentParams*)0x9);
        WAS 'g', p); WAS 'e', p + 0x1b4, 0x111, 0x222); WAS 'd', p + 0x34); END; CHECK(m[0x1a4 / 4] == 0x55550055 && m[0x1a8 / 4] == 0x55555555);
    }
    if (g_bad) { printf("00b424d0 FAIL\n"); return 1; }
    printf("00b424d0_TEST PASS\n");
    return 0;
}
