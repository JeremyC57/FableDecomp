// Behaviour test of 0x0064401C, run on the object of the row: behind a full fade for a region load the fade is opened once and closed at stage 8; then the old state comes back; else it follows the flag; the world's switch is copied
#define ROW "0064401c"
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
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static bool g_faded, g_show, g_load;
namespace NPlayerGui { class CDrawMiniMap; }
class CEnginePrimitivePrepareInfo;
class CFadeInFadeOutBase;
class CRGBColour;
class CWorld;
class CDisplayEngine;
namespace NPlayerGui { class CDrawMiniMap { public: void Update(CEnginePrimitivePrepareInfo const & a0); public: void SetAsActive(bool a0);  friend int __cdecl ::main(); }; }
class CFadeInFadeOutBase { public: void Update(float a0); public: void Open(float a0, float a1, CRGBColour a2);  friend int __cdecl ::main(); };
class CRGBColour {  public: long C; CRGBColour(const CRGBColour& other) : C(other.C) { } friend int __cdecl ::main(); };
class CWorld { public: bool IsPerformingRegionLoad() const; public: bool IsDisplayingMiniMapOnRegionLoad() const;  friend int __cdecl ::main(); };
class CDisplayEngine { public: bool IsScreenFullyFadedOut() const;  friend int __cdecl ::main(); };
void NPlayerGui::CDrawMiniMap::SetAsActive(bool a0) { Did('s', (long)this, a0); }
void CFadeInFadeOutBase::Update(float a0) { Did('u', (long)this, *(long*)&a0); }
void CFadeInFadeOutBase::Open(float a0, float a1, CRGBColour a2) { Did('o', (long)this, *(long*)&a0, *(long*)&a1, a2.C); }
bool CWorld::IsPerformingRegionLoad() const { Did('l', (long)this); return g_load; }
bool CWorld::IsDisplayingMiniMapOnRegionLoad() const { Did('d', (long)this); return g_show; }
bool CDisplayEngine::IsScreenFullyFadedOut() const { Did('f', (long)this); return g_faded; }
int main()
{
    static long m[0x120 / 4], component[0x40 / 4], world[0x110 / 4]; long info[4]; char* b = (char*)m; char* w = (char*)world; NPlayerGui::CDrawMiniMap* p = (NPlayerGui::CDrawMiniMap*)m; long fade = (long)m + 0x100;
    m[3] = (long)world; m[4] = (long)component; component[0x28 / 4] = 0x70; *(float*)info = 0.75f; const CEnginePrimitivePrepareInfo& i = *(const CEnginePrimitivePrepareInfo*)info;
#define RUN p->Update(i)
#define UP WAS 'u', fade, 0x3f400000)
    RUN; WAS 'f', 0x70); UP; END; g_faded = true; RUN; WAS 'f', 0x70); WAS 'd', (long)world); UP; END; g_show = true; RUN; WAS 'f', 0x70); WAS 'd', (long)world); WAS 'l', (long)world); UP; END; g_load = true; b[0xe9] = 1;
#define LOAD WAS 'f', 0x70); WAS 'd', (long)world); WAS 'l', (long)world)
    b[0xe9] = 0; RUN; LOAD; WAS 'o', fade, 0x3f000000, 0x3f800000, (long)0xff000000); UP; END; CHECK(b[0xea] == 0 && b[0xe9] == 1 && b[0xeb] == 1); RUN; LOAD; UP; END; CHECK(b[0x10c] == 0); b[0x10d] = 1; world[0x104 / 4] = 8; RUN; LOAD; UP; END; CHECK(b[0x10c] == 1 && b[0x10d] == 0);
    b[0x10d] = 1; RUN; LOAD; UP; END; CHECK(b[0x10d] == 1); g_load = false; RUN; LOAD; UP; END; CHECK(b[0xe9] == 0 && b[0xeb] == 0); g_faded = false; b[0x10c] = 0; b[0x10d] = 1;
    RUN; WAS 'f', 0x70); UP; END; CHECK(b[0x10d] == 1); b[0x100] = 1; RUN; WAS 'f', 0x70); UP; END; CHECK(b[0x10c] == 1 && b[0x10d] == 0); b[0xe9] = 1; b[0x10c] = 0; RUN; WAS 'f', 0x70); UP; END; CHECK(b[0x10c] == 0); b[0x100] = 0; RUN; WAS 'f', 0x70); WAS 'o', fade, 0x3f000000, 0x3f000000, (long)0xff000000); UP; END;
    b[0x100] = 1; w[0xdd] = 1; w[0xde] = 1; RUN; WAS 'f', 0x70); UP; WAS 's', (long)m, 1); END; CHECK(b[0xe8] == 1); RUN; WAS 'f', 0x70); UP; END; w[0xdd] = 0; RUN; WAS 'f', 0x70); UP; WAS 's', (long)m, 0); END; CHECK(b[0xe8] == 0); w[0xdd] = 1; w[0xde] = 0; RUN; WAS 'f', 0x70); UP; WAS 's', (long)m, 0); END;
    if (g_bad) { printf("0064401c FAIL\n"); return 1; }
    printf("0064401c_TEST PASS\n");
    return 0;
}
