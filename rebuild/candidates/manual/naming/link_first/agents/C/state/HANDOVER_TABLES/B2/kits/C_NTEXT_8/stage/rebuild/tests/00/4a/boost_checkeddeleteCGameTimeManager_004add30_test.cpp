// Behaviour test of 0x004ADD30, run on the object of the row: the tree of the time manager is emptied, its head is freed as an empty ring, then the object is deleted; nothing for no object
#define ROW "004add30"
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
static bool g_watch; static long* g_head;
extern "C" void __cdecl free(void* block) { if (!g_watch) return; if (block == g_head) Did('h', (long)block, g_head[2], g_head[3], g_head[1]); else Did('f', (long)block); }   // the free of the library stays out
class CGameTimeManager;
namespace boost { template <class A0> void __fastcall checked_delete(CGameTimeManager * a0); }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
int main()
{
    static long m[0x40 / 4], head[5], root[5], leaf[5]; head[1] = (long)root; head[2] = head[3] = (long)leaf; root[1] = (long)head; root[2] = (long)leaf; leaf[1] = (long)root; m[0x2c / 4] = (long)head; m[0x30 / 4] = 2; g_head = head;
    boost::checked_delete<CGameTimeManager>(0); g_watch = true; boost::checked_delete<CGameTimeManager>((CGameTimeManager*)m); g_watch = false; WAS 'f', (long)root); WAS 'f', (long)leaf); WAS 'h', (long)head, (long)head, (long)head, 0); WAS 'd', (long)m); END; CHECK(m[0x30 / 4] == 0);
    m[0x2c / 4] = 0; g_watch = true; boost::checked_delete<CGameTimeManager>((CGameTimeManager*)m); g_watch = false; WAS 'd', (long)m); END;
    if (g_bad) { printf("004add30 FAIL\n"); return 1; }
    printf("004add30_TEST PASS\n");
    return 0;
}
