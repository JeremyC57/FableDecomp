// Behaviour test of 0x0088B870, run on the object of the row: the first group that can run and stands above the priority; behind the first group that does not, nobody is asked
#define ROW "0088b870"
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
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class CAIBrain;
class CAIStateGroupBase;
class CAIBrain { private: CAIStateGroupBase * FindNextStateGroupToUse(long a0);  friend int __cdecl ::main(); };
class CAIStateGroupBase { public: bool IsRunnableMain();  friend int __cdecl ::main(); };
bool CAIStateGroupBase::IsRunnableMain() { Did('r', (long)this); return *(char*)this != 0; }
int main()
{
    unsigned char g[3][0x14]; memset(g, 0, sizeof g); g[0][0x11] = 200; g[1][0x11] = 9; g[2][0x11] = 7; long map[6] = { 0, (long)g[0], 0, (long)g[1], 0, (long)g[2] }, brain[12]; memset(brain, 0, sizeof brain); brain[10] = (long)map; brain[11] = (long)(map + 6); CAIBrain* b = (CAIBrain*)brain;
    CHECK((Dirty(), b)->FindNextStateGroupToUse(5) == 0); WAS 'r', (long)g[0]); WAS 'r', (long)g[1]); WAS 'r', (long)g[2]); END;
    CHECK((Dirty(), b)->FindNextStateGroupToUse(7) == 0); WAS 'r', (long)g[0]); WAS 'r', (long)g[1]); END;
    g[1][0] = 1; CHECK((Dirty(), b)->FindNextStateGroupToUse(5) == (CAIStateGroupBase*)g[1]); WAS 'r', (long)g[0]); WAS 'r', (long)g[1]); END;
    g[2][0] = 1; g[1][0] = 0; CHECK((Dirty(), b)->FindNextStateGroupToUse(6) == (CAIStateGroupBase*)g[2]); g_did = 0; CHECK((Dirty(), b)->FindNextStateGroupToUse(200) == 0); END; CHECK((Dirty(), b)->FindNextStateGroupToUse(199) == 0); WAS 'r', (long)g[0]); END;
    brain[11] = (long)map; CHECK((Dirty(), b)->FindNextStateGroupToUse(-1) == 0); END;
    if (g_bad) { printf("0088b870 FAIL\n"); return 1; }
    printf("0088b870_TEST PASS\n");
    return 0;
}
