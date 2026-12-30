// Behaviour test of 0x00946B50, run on the object of the row: the candle of a living building that is for work or without the property 0x20; else the candle found before; it has to live and to need a change
#define ROW "00946b50"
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
static void __fastcall DeleteDef(void* self, int) { Did('D', (long)self); }
static void* g_deftable[2] = { 0, (void*)DeleteDef };
static bool g_need, g_work; static long g_self; static void* g_candle; static void* g_house; static void* __fastcall Building(void* self, int) { Did('B', (long)self); return g_house; } static bool __fastcall Work(void* self, int) { Did('W', (long)self); return g_work; }
class CAIStateGroup_LightHomeCandle;
class CBaseIntelligentPointer;
class CBaseObject;
class CThing;
class CThingBuilding;
class CSimBuildingDef;
template <class> class CDefPointer;
class CAIStateGroup_LightHomeCandle { protected: virtual bool IsRunnable(); public: bool IsCandleInNeedOfChanging(CThing const & a0) const; private: CThing * GetCandleInBuildingNeedingChanging(CThingBuilding & a0) const;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseObject * GetPItem() const; public: void SetPItem(CBaseObject * a0); public: CBaseIntelligentPointer();  friend int __cdecl ::main(); };
class CThingBuilding { public: CDefPointer<CSimBuildingDef const> PeekPSimDefinition() const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CSimBuildingDef const> {  public: const CSimBuildingDef* Object; CDefPointer(void* p) : Object((const CSimBuildingDef*)p) { } CDefPointer(const CDefPointer& other) : Object(other.Object) { } friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)this == g_self, (long)a0); if (*(long*)this == 0x5A5A5A5A) ++g_bad; ((long*)this)[1] = (long)a0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Did('b'); *(long*)this = 0x5A5A5A5A; }
void __cdecl operator delete(void * a0) { }
bool CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging(CThing const & a0) const { Did('n', (long)this, (long)&a0); return g_need; }
CThing * CAIStateGroup_LightHomeCandle::GetCandleInBuildingNeedingChanging(CThingBuilding & a0) const { Did('k', (long)this, (long)&a0); return (CThing*)g_candle; }
CDefPointer<CSimBuildingDef const> CThingBuilding::PeekPSimDefinition() const { long* def = (long*)((long*)this)[1]; Did('p', (long)this); if (def) ++def[1]; return CDefPointer<const CSimBuildingDef>(def); }
int main()
{
    static long self[8], house[0x40], candle[0x40], old[0x40], def[0x12]; static void* table[20]; table[14] = (void*)Building; table[16] = (void*)Work; self[0] = (long)table; g_house = house; house[1] = (long)def; def[0] = (long)g_deftable; def[1] = 1; def[0xf] = 0xdf; g_candle = candle; g_need = true; g_self = (long)(self + 5); long h = (long)house, me = (long)self, k = (long)candle, o = (long)old;
    CAIStateGroup_LightHomeCandle* s = (CAIStateGroup_LightHomeCandle*)self; CHECK((Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); WAS 'B', me); WAS 'W', me); WAS 'p', h); WAS 'k', me, h); WAS 'b'); WAS 's', 0, k); WAS 's', 1, k); WAS 'n', me, k); END; CHECK(self[6] == k && def[1] == 1);
    g_need = false; self[6] = o; CHECK(!(Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); CHECK(self[6] == k && g_did == 8); g_did = 0; g_need = true; def[0xf] = 0x20; CHECK(!(Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); WAS 'B', me); WAS 'W', me); WAS 'p', h); END; CHECK(def[1] == 1); def[1] = 0; CHECK(!(Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); CHECK(g_did == 4 && g_calls[3].What == 'D'); g_did = 0;
    def[0xf] = 0; def[1] = 0; self[6] = 0; CHECK((Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); CHECK(g_calls[3].What == 'D' && self[6] == k); g_did = 0; def[1] = 1; g_work = true; def[0xf] = 0x20; CHECK((Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); WAS 'B', me); WAS 'W', me); WAS 'k', me, h); WAS 'b'); WAS 's', 0, k); WAS 's', 1, k); WAS 'n', me, k); END;
    ((char*)candle)[0x91] = 1; CHECK(!(Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); CHECK(g_did == 6); g_did = 0; g_candle = 0; CHECK(!(Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); CHECK(self[6] == 0); g_did = 0; self[6] = o; ((char*)house)[0x91] = 1; CHECK((Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); WAS 'B', me); WAS 'n', me, o); END; g_house = 0; CHECK((Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); WAS 'B', me); WAS 'n', me, o); END;
    ((char*)house)[0x91] = 0; g_house = house; g_work = false; house[1] = 0; g_candle = candle; ((char*)candle)[0x91] = 0; CHECK((Dirty(), s)->CAIStateGroup_LightHomeCandle::IsRunnable()); CHECK(g_did == 8);
    if (g_bad) { printf("00946b50 FAIL\n"); return 1; }
    printf("00946b50_TEST PASS\n");
    return 0;
}
