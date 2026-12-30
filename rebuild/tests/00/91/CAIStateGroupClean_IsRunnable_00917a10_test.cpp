// Behaviour test of 0x00917A10, run on the object of the row: a building with a body and without the property 0x20, whose middle lies inside it; the handle of the definition is given back
#define ROW "00917a10"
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
static bool g_in; static void* g_house; static void* __fastcall Building(void* self, int) { Did('B', (long)self); return g_house; }
class CAIStateGroup_Clean;
class CThingBuilding;
class C3DVector;
class CTCPhysicsBase;
class CSimBuildingDef;
template <class> class CDefPointer;
class CAIStateGroup_Clean { protected: virtual bool IsRunnable();  friend int __cdecl ::main(); };
class CThingBuilding { public: bool IsPointInside(C3DVector const & a0) const; public: CDefPointer<CSimBuildingDef const> PeekPSimDefinition() const;  friend int __cdecl ::main(); };
class CTCPhysicsBase { public: void GetBoundingInfo(C3DVector & a0, float & a1) const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CSimBuildingDef const> {  public: const CSimBuildingDef* Object; CDefPointer(void* p) : Object((const CSimBuildingDef*)p) { } CDefPointer(const CDefPointer& other) : Object(other.Object) { } friend int __cdecl ::main(); };
bool CThingBuilding::IsPointInside(C3DVector const & a0) const { const float* v = (const float*)&a0; Did('I', (long)this, (long)v[0], (long)v[1], (long)v[2]); return g_in; }
void CTCPhysicsBase::GetBoundingInfo(C3DVector & a0, float & a1) const { Did('k', (long)this); ((float*)&a0)[0] = 1; ((float*)&a0)[1] = 2; ((float*)&a0)[2] = 3; a1 = 9; }
CDefPointer<CSimBuildingDef const> CThingBuilding::PeekPSimDefinition() const { long* def = (long*)((long*)this)[1]; Did('p', (long)this); if (def) ++def[1]; return CDefPointer<const CSimBuildingDef>(def); }
int main()
{
    static long def[0x12], house[0x40], self[2]; static void* table[20]; table[14] = (void*)Building; self[0] = (long)table; g_house = house; house[1] = (long)def; house[0x18] = 0x70; def[0] = (long)g_deftable; def[1] = 1; def[0xf] = 0xdf; g_in = true; CAIStateGroup_Clean* s = (CAIStateGroup_Clean*)self; long h = (long)house, me = (long)self;
    CHECK((Dirty(), s)->CAIStateGroup_Clean::IsRunnable()); WAS 'B', me); WAS 'B', me); WAS 'p', h); WAS 'B', me); WAS 'B', me); WAS 'k', 0x70); WAS 'B', me); WAS 'I', h, 1, 2, 3); END; CHECK(def[1] == 1);
    g_in = false; CHECK(!(Dirty(), s)->CAIStateGroup_Clean::IsRunnable()); CHECK(g_did == 8 && def[1] == 1); g_did = 0; g_in = true; def[0xf] = 0x20; CHECK(!(Dirty(), s)->CAIStateGroup_Clean::IsRunnable()); WAS 'B', me); WAS 'B', me); WAS 'p', h); END; CHECK(def[1] == 1);
    def[0xf] = 0; house[0x18] = 0; def[1] = 0; CHECK(!(Dirty(), s)->CAIStateGroup_Clean::IsRunnable()); WAS 'B', me); WAS 'B', me); WAS 'p', h); WAS 'B', me); WAS 'D', (long)def); END; house[0x18] = 0x70; def[1] = 0; CHECK((Dirty(), s)->CAIStateGroup_Clean::IsRunnable()); CHECK(g_did == 9 && g_calls[8].What == 'D'); g_did = 0;
    house[1] = 0; CHECK((Dirty(), s)->CAIStateGroup_Clean::IsRunnable()); g_did = 0; g_house = 0; CHECK(!(Dirty(), s)->CAIStateGroup_Clean::IsRunnable()); WAS 'B', me); END;
    if (g_bad) { printf("00917a10 FAIL\n"); return 1; }
    printf("00917a10_TEST PASS\n");
    return 0;
}
