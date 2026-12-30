// Behaviour test of 0x00773C00, run on the object of the row: a new state is kept, the living shop keeper hears of it, and the map markers are made again; the same state does nothing
#define ROW "00773c00"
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
class CTCShop;
class CBaseIntelligentPointer;
class CBaseObject;
class CPlayerGui;
template <class> class CCountedPointer;
template <class> class CTBaseSingletonNoDefaultAlloc;
class CTCShopKeeper;
class CTCShop { public: enum ESTOCK_STATE { }; public: void SetStockState(CTCShop::ESTOCK_STATE a0);  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CPlayerGui { public: void UpdateMiniMapMarkers(bool a0);  friend int __cdecl ::main(); };
template<> class CCountedPointer<CPlayerGui> {  public: void* p[2]; friend int __cdecl ::main(); };
template<> class CTBaseSingletonNoDefaultAlloc<CPlayerGui> { private: static CCountedPointer<CPlayerGui> PClass;  friend int __cdecl ::main(); };
class CTCShopKeeper { public: void RepressOpinions(bool a0);  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass;
void CPlayerGui::UpdateMiniMapMarkers(bool a0) { Did('u', (long)this, a0); }
void CTCShopKeeper::RepressOpinions(bool a0) { Did('r', (long)this, a0); }
int main()
{
    static long keeper[0x40]; long shop[8]; memset(shop, 0, sizeof shop); shop[3] = 1; shop[5] = (long)keeper; Component(keeper, 0x90, (void*)0x5150); *(long*)&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = 0x60; CTCShop* s = (CTCShop*)shop; typedef CTCShop::ESTOCK_STATE E;
    (Dirty(), s)->SetStockState((E)1); END; CHECK(shop[3] == 1);
    (Dirty(), s)->SetStockState((E)2); WAS 'r', 0x5150, 1); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 2); (Dirty(), s)->SetStockState((E)1); WAS 'r', 0x5150, 0); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 1); (Dirty(), s)->SetStockState((E)0); WAS 'r', 0x5150, 1); WAS 'u', 0x60, 0); END;
    ((char*)keeper)[0x91] = 1; (Dirty(), s)->SetStockState((E)2); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 2); ((char*)keeper)[0x91] = 2; keeper[0xc] = 0; (Dirty(), s)->SetStockState((E)1); WAS 'u', 0x60, 0); END; shop[5] = 0; (Dirty(), s)->SetStockState((E)2); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 2);
    if (g_bad) { printf("00773c00 FAIL\n"); return 1; }
    printf("00773c00_TEST PASS\n");
    return 0;
}
