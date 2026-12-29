// Behaviour test of 0x0085AFD0: a thing with a camera point that is a scripted spline is asked whether the spline fits the animation and the other thing
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include "../src/compiled/00/85/CThingFilterIsValidCombatSpline_operator_0085afd0.cpp"
#define ROW "0085afd0"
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
static void Component(long* thing, int key, void* component) { static long pairs[8][6]; static int n; long* p = pairs[n++ & 7]; p[0] = key - 1; p[1] = 0x661; p[2] = key; p[3] = (long)component; p[4] = key + 1; p[5] = 0x662; thing[8 + key / 32] |= 1L << key % 32; thing[0x11] = (long)p; thing[0x12] = (long)(p + 6); }
static long g_type = 7, g_valid = 1; static const void* g_refuse; static long* g_head; static long __fastcall Type(void* self, int) { Did('t', (long)self); return g_type; }
bool CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing(long anim, const CThing& thing) const { Did('v', (long)this, anim, (long)&thing); return g_valid && this != g_refuse; }
const std::list<CClass*>& CThingSearchTools::PeekClassList() const { Did('l', (long)this); return *(const std::list<CClass*>*)&g_head; }
int main()
{
    static void* table[40]; table[0x1c] = (void*)Type; long spline[4] = { (long)table, 0, 0, 0 }; static long thing[0x60], other[0x60]; Component(thing, 0x3f, spline); const CThingFilter_IsValidCombatSpline f(21, *(CThing*)other); const CThing& t = *(const CThing*)thing;
    CHECK((Dirty(), f)(t)); WAS 't', (long)spline); WAS 'v', (long)spline, 21, (long)other); END; g_valid = 0; CHECK(!(Dirty(), f)(t)); WAS 't', (long)spline); WAS 'v', (long)spline, 21, (long)other); END;
    g_valid = 1; g_type = 6; CHECK(!(Dirty(), f)(t)); WAS 't', (long)spline); END; g_type = 8; CHECK(!(Dirty(), f)(t)); WAS 't', (long)spline); END; g_type = 7; thing[9] = 0x7fffffff; CHECK(!(Dirty(), f)(t)); END;
    if (g_bad) { printf("0085afd0 FAIL\n"); return 1; }
    printf("0085afd0_TEST PASS\n");
    return 0;
}
