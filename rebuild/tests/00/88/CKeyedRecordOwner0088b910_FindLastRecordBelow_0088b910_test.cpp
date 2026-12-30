// Behaviour test of 0x0088B910, run on the object of the row: the last zone that begins nearer than the distance
#define ROW "0088b910"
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
class CBrainUpdateZone;
class CAIBrain { private: CBrainUpdateZone const * GetUpdateZone(long a0) const;  friend int __cdecl ::main(); };
int main()
{
    long zones[9] = { 10, 0, 0, 20, 0, 0, 15, 0, 0 }, brain[0x28]; memset(brain, 0, sizeof brain); brain[0x25] = (long)zones; brain[0x26] = (long)(zones + 9); const CAIBrain* b = (const CAIBrain*)brain;
    CHECK((void*)(Dirty(), b)->GetUpdateZone(100) == zones + 6); CHECK((void*)(Dirty(), b)->GetUpdateZone(15) == zones); CHECK((void*)(Dirty(), b)->GetUpdateZone(16) == zones + 6); CHECK((void*)(Dirty(), b)->GetUpdateZone(10) == 0); CHECK((void*)(Dirty(), b)->GetUpdateZone(11) == zones);
    brain[0x26] = (long)(zones + 6); CHECK((void*)(Dirty(), b)->GetUpdateZone(21) == zones + 3 && (void*)(Dirty(), b)->GetUpdateZone(20) == zones); brain[0x26] = (long)(zones + 3); CHECK((void*)(Dirty(), b)->GetUpdateZone(11) == zones); brain[0x26] = (long)zones; CHECK((void*)(Dirty(), b)->GetUpdateZone(100) == 0);
    if (g_bad) { printf("0088b910 FAIL\n"); return 1; }
    printf("0088b910_TEST PASS\n");
    return 0;
}
