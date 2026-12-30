// Behaviour test of 0x007F50B0, run on the object of the row: the base first, then the living spaces of the buildings of the village are added up
#define ROW "007f50b0"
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
static void __fastcall DeleteDef(void* self, int) { Did('D', (long)self); }
static void* g_deftable[2] = { 0, (void*)DeleteDef };
class CTCSoundAtmosphereVillage;
class CBaseIntelligentPointer;
class CBaseObject;
class CThingBuilding;
class CSimBuildingDef;
template <class> class CDefPointer;
class CTCSoundAtmosphere;
class CTCSoundAtmosphereVillage { public: virtual void OnInitialActivate();  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CThingBuilding { public: CDefPointer<CSimBuildingDef const> PeekPSimDefinition() const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CSimBuildingDef const> {  public: const CSimBuildingDef* Object; CDefPointer(void* p) : Object((const CSimBuildingDef*)p) { } CDefPointer(const CDefPointer& other) : Object(other.Object) { } friend int __cdecl ::main(); };
class CTCSoundAtmosphere { public: virtual void OnInitialActivate();  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
CDefPointer<CSimBuildingDef const> CThingBuilding::PeekPSimDefinition() const { long* def = (long*)((long*)this)[1]; Did('p', (long)this); if (def) ++def[1]; return CDefPointer<const CSimBuildingDef>(def); }
void CTCSoundAtmosphere::OnInitialActivate() { Did('o', (long)this, ((long*)this)[5]); }
int main()
{
    static long thing[0x40], village[0x20], defs[2][0x12]; long a[2] = { 0, (long)defs[0] }, b[2] = { 0, 0 }, e[2] = { 0, (long)defs[1] }; long head[4], n[3][4]; Component(thing, 0x22, village); thing[8 + 1] &= 0x7fffffff; village[10] = (long)head;
    head[0] = (long)n[0]; n[0][0] = (long)n[1]; n[1][0] = (long)n[2]; n[2][0] = (long)head; n[0][3] = (long)a; n[1][3] = (long)b; n[2][3] = (long)e; defs[0][0] = defs[1][0] = (long)g_deftable; defs[0][1] = 1; defs[1][1] = 0; defs[0][0x11] = 3; defs[1][0x11] = 5;
    long self[8]; memset(self, 0, sizeof self); self[1] = (long)thing; self[5] = 77; self[6] = 88; CTCSoundAtmosphereVillage* s = (CTCSoundAtmosphereVillage*)self;
    (Dirty(), s)->CTCSoundAtmosphereVillage::OnInitialActivate(); WAS 'o', (long)self, 77); WAS 'p', (long)a); WAS 'p', (long)b); WAS 'p', (long)e); WAS 'D', (long)defs[1]); END; CHECK(self[5] == 8 && self[6] == 88 && defs[0][1] == 1);
    head[0] = (long)head; (Dirty(), s)->CTCSoundAtmosphereVillage::OnInitialActivate(); WAS 'o', (long)self, 8); END; CHECK(self[5] == 0);
    if (g_bad) { printf("007f50b0 FAIL\n"); return 1; }
    printf("007f50b0_TEST PASS\n");
    return 0;
}
