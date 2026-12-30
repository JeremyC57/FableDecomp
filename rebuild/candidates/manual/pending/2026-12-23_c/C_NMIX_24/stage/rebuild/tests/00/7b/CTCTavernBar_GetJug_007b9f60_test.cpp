// Behaviour test of 0x007B9F60, run on the object of the row: the jug of the slot, an empty pointer for a slot the bar does not have
#define ROW "007b9f60"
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
static long g_base;
class CTCTavernBar;
class CThingObject;
template <class> class CIntelligentPointer;
class CBaseIntelligentPointer;
class CBaseObject;
class CTCTavernBar { public: CIntelligentPointer<CThingObject> GetJug(long a0);  friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CThingObject> {  public: long v[2]; CIntelligentPointer() { } CIntelligentPointer(const CIntelligentPointer& o) { v[0] = o.v[0]; v[1] = o.v[1]; } friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: void SetPItem(CBaseObject * a0); public: CBaseObject * GetPItem() const; public: CBaseIntelligentPointer();  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('~', (long)this); }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)this, (long)a0); ((long*)this)[1] = (long)a0; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('g', (long)this); return (CBaseObject*)((long*)this)[1]; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Did('b', (long)this); g_base = *(long*)this; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
int main()
{
    long jugs[4] = { 0, 0x111, 0, 0x222 }; long bar[6] = { 0, 0, 0, (long)jugs, (long)(jugs + 4), 0 }; typedef CIntelligentPointer<CThingObject> P; CTCTavernBar* b = (CTCTavernBar*)bar;
    long table; { P got = (Dirty(), b)->GetJug(1); WAS 'b', (long)&got); WAS 'g', (long)(jugs + 2)); WAS 's', (long)&got, 0x222); END; CHECK(got.v[1] == 0x222); table = got.v[0]; CHECK(table != g_base); }
    { P got = (Dirty(), b)->GetJug(0); WAS 'b', (long)&got); WAS 'g', (long)jugs); WAS 's', (long)&got, 0x111); END; CHECK(got.v[0] == table); }
    { P got = (Dirty(), b)->GetJug(2); WAS 'b', (long)&got); WAS 's', (long)&got, 0); END; CHECK(got.v[0] == table); }
    { P got = (Dirty(), b)->GetJug(-1); WAS 'b', (long)&got); WAS 's', (long)&got, 0); END; CHECK(got.v[0] == table); }
    if (g_bad) { printf("007b9f60 FAIL\n"); return 1; }
    printf("007b9f60_TEST PASS\n");
    return 0;
}
