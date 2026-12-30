// Behaviour test of 0x00927DF0, run on the object of the row: runnable when open and the state is 1, closed and the state is 0, or the state is 2; a permanently stocked shop gets state 0 when open and 1 when closed instead; without a shop nothing
#define ROW "00927df0"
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
static bool g_open, g_permanent; static void* g_shop;
class CAIStateGroup_SetupWares;
class CTCShop;
class CTCShopKeeper;
class CAIStateGroup_SetupWares { public: virtual bool IsRunnable();  friend int __cdecl ::main(); };
class CTCShop { public: enum ESTOCK_STATE { }; public: void SetStockState(CTCShop::ESTOCK_STATE a0); public: bool IsPermanentlyStocked() const; public: bool IsOpeningHours() const;  friend int __cdecl ::main(); };
class CTCShopKeeper { public: CTCShop * GetShopTC() const;  friend int __cdecl ::main(); };
void CTCShop::SetStockState(CTCShop::ESTOCK_STATE a0) { Did('s', (long)this, a0); }
bool CTCShop::IsPermanentlyStocked() const { Did('p', (long)this); return g_permanent; }
bool CTCShop::IsOpeningHours() const { Did('o', (long)this); return g_open; }
CTCShop * CTCShopKeeper::GetShopTC() const { Did('k', (long)this); return (CTCShop*)g_shop; }
int main()
{
    static long self[8], brain[8], creature[0x40], shop[8], keeper[4]; self[1] = (long)brain; brain[6] = (long)creature; Component(creature, 0x90, keeper); g_shop = shop; long h = (long)shop, k = (long)keeper; CAIStateGroup_SetupWares* s = (CAIStateGroup_SetupWares*)self;
    #define RUN (Dirty(), s)->CAIStateGroup_SetupWares::IsRunnable()
    for (int state = 0; state < 4; ++state) for (int open = 0; open < 2; ++open) for (int stay = 0; stay < 2; ++stay) {
        shop[3] = state; g_open = open != 0; g_permanent = stay != 0; bool out = open && state == 1 || !open && state == 0 || state == 2;
        CHECK(RUN == (out && !stay)); WAS 'k', k); WAS 'o', h); if (!(open && state == 1)) WAS 'o', h); if (out) WAS 'p', h); if (out && stay) { WAS 'o', h); WAS 's', h, open ? 0 : 1); } END; CHECK(shop[3] == state);
    }
    g_shop = 0; CHECK(!RUN); WAS 'k', k); END;
    if (g_bad) { printf("00927df0 FAIL\n"); return 1; }
    printf("00927df0_TEST PASS\n");
    return 0;
}
