// Behaviour test of 0x0065F056, run on the object of the row: the nearest building with one of the properties; the handle of the definition is given back
#define ROW "0065f056"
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
class CNearestBuildingWithProperty;
class CThingBuilding;
template <class> class CIntelligentPointer;
class CBaseIntelligentPointer;
class CBaseObject;
class CThing;
class C3DVector;
class CSimBuildingDef;
template <class> class CDefPointer;
class CNearestBuildingWithProperty { public: void operator()(CIntelligentPointer<CThingBuilding> const & a0);  friend int __cdecl ::main(); };
class CThingBuilding { public: CDefPointer<CSimBuildingDef const> PeekPSimDefinition() const;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CThing { public: C3DVector const & GetPos() const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CSimBuildingDef const> {  public: const CSimBuildingDef* Object; CDefPointer(void* p) : Object((const CSimBuildingDef*)p) { } CDefPointer(const CDefPointer& other) : Object(other.Object) { } friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
C3DVector const & CThing::GetPos() const { return *(C3DVector*)((char*)this + 8); }
CDefPointer<CSimBuildingDef const> CThingBuilding::PeekPSimDefinition() const { long* def = (long*)((long*)this)[1]; Did('p', (long)this); if (def) ++def[1]; return CDefPointer<const CSimBuildingDef>(def); }
int main()
{
    static long def[0x12]; float house[5]; long* h = (long*)house; h[1] = (long)def; house[2] = 4; house[3] = 6; house[4] = 5; long thing[2] = { 0, (long)house }; def[0] = (long)g_deftable; def[1] = 1; def[0xf] = 6;
    float f[6] = { 0, 1, 2, 3, 0, 0 }; long* w = (long*)f; w[0] = 4; CNearestBuildingWithProperty* n = (CNearestBuildingWithProperty*)f; const CIntelligentPointer<CThingBuilding>& p = *(const CIntelligentPointer<CThingBuilding>*)thing;
    (Dirty(), *n)(p); CHECK(w[4] == (long)house && f[5] == 29.0f && def[1] == 1); w[4] = 0x99; f[5] = 29.0f; (Dirty(), *n)(p); CHECK(w[4] == 0x99 && f[5] == 29.0f); f[5] = 29.5f; (Dirty(), *n)(p); CHECK(w[4] == (long)house && f[5] == 29.0f);
    w[4] = 0; w[0] = 9; (Dirty(), *n)(p); CHECK(w[4] == 0 && def[1] == 1); w[0] = 2; h[1] = 0; (Dirty(), *n)(p); CHECK(w[4] == 0); h[1] = (long)def; def[1] = 0; g_did = 0; (Dirty(), *n)(p); CHECK(w[4] == (long)house && g_calls[g_did - 1].What == 'D' && g_calls[g_did - 1].A[0] == (long)def && f[1] == 1 && f[2] == 2 && f[3] == 3);
    if (g_bad) { printf("0065f056 FAIL\n"); return 1; }
    printf("0065f056_TEST PASS\n");
    return 0;
}
