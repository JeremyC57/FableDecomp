// Behaviour test of 0x00946730, run on the object of the row: for a creature with a village: whether the light of the candle is another than the one asked for; without a village false
#define ROW "00946730"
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
static void Component(long* thing, int key, void* component) { static long pairs[8][6]; static int n; long* p = pairs[n++ & 7]; p[0] = key - 1; p[1] = 0x661; p[2] = key; p[3] = (long)component; p[4] = key + 1; p[5] = 0x662; thing[8 + key / 32] |= 1L << key % 32; thing[0x11] = (long)p; thing[0x12] = (long)(p + 6); }
static bool g_should; static void* g_village; static bool __fastcall Should(void* self, int) { Did('l', (long)self); return g_should; }
class CAIStateGroup_LightHomeCandle;
class CThing;
class CTCVillageMember;
class CTCVillage;
class CAIStateGroup_LightHomeCandle { public: bool IsCandleInNeedOfChanging(CThing const & a0) const;  friend int __cdecl ::main(); };
class CTCVillageMember { public: CTCVillage * GetPVillage() const;  friend int __cdecl ::main(); };
CTCVillage * CTCVillageMember::GetPVillage() const { Did('v', (long)this); return (CTCVillage*)g_village; }
int main()
{
    static long self[8], brain[8], creature[0x40], candle[0x40], member[4], light[0x20]; static void* table[20]; table[15] = (void*)Should; self[0] = (long)table; self[1] = (long)brain; brain[6] = (long)creature; Component(creature, 0x23, member); Component(candle, 0x27, light); long me = (long)self, m = (long)member;
    const CAIStateGroup_LightHomeCandle* s = (const CAIStateGroup_LightHomeCandle*)self; const CThing& c = *(const CThing*)candle; g_village = (void*)0x5150;
    for (int lit = 0; lit < 2; ++lit) for (int want = 0; want < 2; ++want) { memset(light, lit ? 0 : 0xff, sizeof light); ((bool*)light)[0x1c] = lit != 0; g_should = want != 0; CHECK((Dirty(), s)->IsCandleInNeedOfChanging(c) == (lit != want)); WAS 'v', m); WAS 'l', me); END; }
    g_village = 0; CHECK(!(Dirty(), s)->IsCandleInNeedOfChanging(c)); WAS 'v', m); END; creature[9] = ~8L; CHECK(!(Dirty(), s)->IsCandleInNeedOfChanging(c)); CHECK(g_did == 1 && g_calls[0].A[0] != m); g_did = 0;
    if (g_bad) { printf("00946730 FAIL\n"); return 1; }
    printf("00946730_TEST PASS\n");
    return 0;
}
