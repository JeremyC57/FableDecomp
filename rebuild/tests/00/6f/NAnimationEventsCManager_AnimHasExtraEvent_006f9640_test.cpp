// Behaviour test of 0x006F9640, run on the object of the row: an extra event of the animation, looked up by the number of its name
#define ROW "006f9640"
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
static bool g_found; static long g_index;
namespace NAnimationEvents { class CManager; }
class CCharString;
class CSymbolMap;
namespace NAnimationEvents { class CManager { private: bool AnimHasExtraEvent(unsigned long a0, CCharString const & a1) const;  friend int __cdecl ::main(); }; }
class CCharString {  public: long v; CCharString() : v(0) { } friend int __cdecl ::main(); };
class CSymbolMap { public: bool FindSymbol(CCharString const & a0, long & a1) const;  friend int __cdecl ::main(); };
bool CSymbolMap::FindSymbol(CCharString const & a0, long & a1) const { Did('f', (long)this, (long)&a0, a1); if (g_found) a1 = g_index; return g_found; }
int main()
{
    static long map[2][3]; long ev0[4] = { 3, 0, 7, 0 }, ev1[2] = { 9, 0 }; map[0][0] = 5; map[0][1] = (long)ev0; map[0][2] = 2; map[1][0] = 8; map[1][1] = (long)ev1; map[1][2] = 1;
    long man[0x10]; memset(man, 0, sizeof man); man[0xb] = (long)map; man[0xc] = (long)(map + 2); const NAnimationEvents::CManager* c = (const NAnimationEvents::CManager*)man; const CCharString& name = *(const CCharString*)0x70;
    g_found = true; g_index = 7; CHECK((Dirty(), c)->AnimHasExtraEvent(5, name)); WAS 'f', (long)(man + 2), 0x70, -1); END; g_index = 3; CHECK((Dirty(), c)->AnimHasExtraEvent(5, name)); g_index = 9; CHECK(!(Dirty(), c)->AnimHasExtraEvent(5, name)); CHECK((Dirty(), c)->AnimHasExtraEvent(8, name)); g_did = 0;
    g_index = 3; g_found = false; CHECK(!(Dirty(), c)->AnimHasExtraEvent(5, name)); WAS 'f', (long)(man + 2), 0x70, -1); END; g_found = true; CHECK(!(Dirty(), c)->AnimHasExtraEvent(6, name)); CHECK(!(Dirty(), c)->AnimHasExtraEvent(9, name)); CHECK(!(Dirty(), c)->AnimHasExtraEvent(0, name)); END;
    if (g_bad) { printf("006f9640 FAIL\n"); return 1; }
    printf("006f9640_TEST PASS\n");
    return 0;
}
