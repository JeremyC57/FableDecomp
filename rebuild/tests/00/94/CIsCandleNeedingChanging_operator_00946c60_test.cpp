// Behaviour test of 0x00946C60, run on the object of the row: an object with property bit 8, or with bit 9 and a light, not in limbo, whose action point is free and not used: then what the state group says about it
#define ROW "00946c60"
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
static bool g_free, g_need; static long g_used, g_properties; static long __fastcall Properties(void* self, int) { Did('P', (long)self); return g_properties; }
class CIsCandleNeedingChanging;
class CThing;
template <class> class CIntelligentPointer;
class CBaseIntelligentPointer;
class CBaseObject;
class CAIStateGroup_LightHomeCandle;
class CTCUserActionPointBase;
class CIsCandleNeedingChanging { public: bool operator()(CIntelligentPointer<CThing> const & a0) const;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CAIStateGroup_LightHomeCandle { public: bool IsCandleInNeedOfChanging(CThing const & a0) const;  friend int __cdecl ::main(); };
class CTCUserActionPointBase { public: long GetNumberOfActionPointsInUse() const; public: bool IsActionPointFree() const;  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
bool CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging(CThing const & a0) const { Did('n', (long)this, (long)&a0); return g_need; }
long CTCUserActionPointBase::GetNumberOfActionPointsInUse() const { Did('u', (long)this); return g_used; }
bool CTCUserActionPointBase::IsActionPointFree() const { Did('f', (long)this); return g_free; }
int main()
{
    static long thing[0x40], points[4]; static void* table[60]; table[48] = (void*)Properties; long group = 0x700, it[2] = { 0, (long)thing }; Component(thing, 0x2d, points); thing[0] = (long)table; ((char*)thing)[0x10] = 5; long t = (long)thing, p = (long)points; ((unsigned char*)thing)[0x91] = 0xdf;
    const CIsCandleNeedingChanging& f = *(const CIsCandleNeedingChanging*)&group; const CIntelligentPointer<CThing>& c = *(const CIntelligentPointer<CThing>*)it; g_free = g_need = true; long present = thing[9];
    #define RUN (Dirty(), f)(c)
    g_properties = 0x100; CHECK(RUN); WAS 'P', t); WAS 'f', p); WAS 'u', p); WAS 'n', 0x700, t); END; g_need = false; CHECK(!RUN); CHECK(g_did == 4); g_did = 0; g_need = true;
    g_properties = ~0x100L; CHECK(!RUN); WAS 'P', t); WAS 'P', t); END; thing[9] = present | 0x80; CHECK(RUN); WAS 'P', t); WAS 'P', t); WAS 'f', p); WAS 'u', p); WAS 'n', 0x700, t); END; g_properties = ~0x300L; CHECK(!RUN); WAS 'P', t); WAS 'P', t); END; g_properties = 0x100;
    g_used = 1; CHECK(!RUN); WAS 'P', t); WAS 'f', p); WAS 'u', p); END; g_used = 0; g_free = false; CHECK(!RUN); WAS 'P', t); WAS 'f', p); END; g_free = true; thing[9] = ~0x2000L; CHECK(!RUN); WAS 'P', t); END; thing[9] = present;
    ((unsigned char*)thing)[0x91] = 0x20; CHECK(!RUN); WAS 'P', t); END; ((unsigned char*)thing)[0x91] = 0; ((char*)thing)[0x10] = 4; CHECK(!RUN); END; ((char*)thing)[0x10] = 6; CHECK(!RUN); END; ((char*)thing)[0x10] = 5; it[1] = 0; CHECK(!RUN); END;
    if (g_bad) { printf("00946c60 FAIL\n"); return 1; }
    printf("00946c60_TEST PASS\n");
    return 0;
}
