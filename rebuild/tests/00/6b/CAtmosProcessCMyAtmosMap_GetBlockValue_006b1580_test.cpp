// Behaviour test of 0x006B1580, run on the object of the row: the map of the world is asked for the block; no game or sound themes that are off give 0
#define ROW "006b1580"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
static void* __fastcall GetWorldMap(void* self, int) { Did('w', (long)self); return (void*)((long*)self)[1]; }
class CAtmosProcess;
class C2DCoordI;
class CMainGameComponent;
class CWorldMap;
class CAtmosProcess { public: class CMyAtmosMap;  friend int __cdecl ::main(); };
class CAtmosProcess::CMyAtmosMap { public: virtual long GetBlockValue(C2DCoordI const & a0);  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent;  friend int __cdecl ::main(); };
class CWorldMap { public: unsigned long GetSoundThemeAtBlock(C2DCoordI const & a0) const;  friend int __cdecl ::main(); };
CMainGameComponent * CMainGameComponent::PMainGameComponent;
unsigned long CWorldMap::GetSoundThemeAtBlock(C2DCoordI const & a0) const { Did('b', (long)this, ((const long*)&a0)[0], ((const long*)&a0)[1]); return 77; }
int main()
{
    g_read = g_did = 0;
    static long game[16], world[4], map[32]; void* table[13] = { 0 }; table[12] = (void*)GetWorldMap; world[0] = (long)table; world[1] = (long)map; game[9] = (long)world; long block[2] = { 3, 4 }; ((char*)map)[0x4b] = ((char*)map)[0x4d] = 1;
    CAtmosProcess::CMyAtmosMap* m = (CAtmosProcess::CMyAtmosMap*)0x10; CHECK(m->CAtmosProcess::CMyAtmosMap::GetBlockValue(*(const C2DCoordI*)block) == 0); END; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; CHECK(m->CAtmosProcess::CMyAtmosMap::GetBlockValue(*(const C2DCoordI*)block) == 77); WAS 'w', (long)world); WAS 'w', (long)world); WAS 'b', (long)map, 3, 4); END;
    ((char*)map)[0x4c] = 1; CHECK(m->CAtmosProcess::CMyAtmosMap::GetBlockValue(*(const C2DCoordI*)block) == 0); WAS 'w', (long)world); END;
    if (g_bad) { printf("006b1580 FAIL\n"); return 1; }
    printf("006b1580_TEST PASS\n");
    return 0;
}
