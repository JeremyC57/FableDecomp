// Behaviour test of 0x00512410, run on the object of the row: more living spaces first; a building without a definition is never larger; every handle is given back
#define ROW "00512410"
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
class CIsHouseLargerThan;
class CThingBuilding;
class CSimBuildingDef;
template <class> class CDefPointer;
class CIsHouseLargerThan { public: bool operator()(CThingBuilding const * a0, CThingBuilding const * a1) const;  friend int __cdecl ::main(); };
class CThingBuilding { public: CDefPointer<CSimBuildingDef const> PeekPSimDefinition() const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CSimBuildingDef const> {  public: const CSimBuildingDef* Object; CDefPointer(void* p) : Object((const CSimBuildingDef*)p) { } CDefPointer(const CDefPointer& other) : Object(other.Object) { } friend int __cdecl ::main(); };
CDefPointer<CSimBuildingDef const> CThingBuilding::PeekPSimDefinition() const { long* def = (long*)((long*)this)[1]; Did('p', (long)this); if (def) ++def[1]; return CDefPointer<const CSimBuildingDef>(def); }
int main()
{
    static long def[2][0x12]; long a[2] = { 0, (long)def[0] }, b[2] = { 0, (long)def[1] }; CIsHouseLargerThan f; const CThingBuilding* x = (const CThingBuilding*)a; const CThingBuilding* y = (const CThingBuilding*)b;
    def[0][0] = def[1][0] = (long)g_deftable; def[0][1] = def[1][1] = 1; def[0][0x11] = 5; def[1][0x11] = 4; CHECK((Dirty(), f)(x, y)); CHECK(!(Dirty(), f)(y, x)); static long far_[0x80]; long* z = (long*)((long)far_ + 0xff & ~0xffL); z[1] = a[1]; x = (const CThingBuilding*)z; CHECK((Dirty(), f)(x, y)); x = (const CThingBuilding*)a;   // a building at an address that ends in 00: the place of the argument is used again
    def[1][0x11] = 5; CHECK(!(Dirty(), f)(x, y)); CHECK(def[0][1] == 1 && def[1][1] == 1); g_did = 0;
    (Dirty(), f)(x, y); WAS 'p', (long)a); WAS 'p', (long)b); WAS 'p', (long)a); WAS 'p', (long)b); END;
    a[1] = 0; CHECK(!(Dirty(), f)(x, y)); WAS 'p', (long)a); END; CHECK(!(Dirty(), f)(y, x)); WAS 'p', (long)b); WAS 'p', (long)a); END; CHECK(def[1][1] == 1);
    a[1] = (long)def[0]; def[0][1] = 0; def[0][0x11] = -9; CHECK((Dirty(), f)(y, x)); int n = 0; for (int i = 0; i < g_did; ++i) n += g_calls[i].What == 'D' && g_calls[i].A[0] == (long)def[0]; CHECK(n == 2 && def[0][1] == 0); g_did = 0; CHECK(!(Dirty(), f)(x, y)); n = 0; for (int k = 0; k < g_did; ++k) n += g_calls[k].What == 'D' && g_calls[k].A[0] == (long)def[0]; CHECK(n == 2 && def[0][1] == 0);
    if (g_bad) { printf("00512410 FAIL\n"); return 1; }
    printf("00512410_TEST PASS\n");
    return 0;
}
