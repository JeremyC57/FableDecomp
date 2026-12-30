// Behaviour test of 0x0085B0D0: the living things of the class list that the filter lets through are added in the order of the list
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include "../src/compiled/00/85/CThingSearchTools_GetAllThings_0085b0d0.cpp"
#define ROW "0085b0d0"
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
    static void* table[40]; table[0x1c] = (void*)Type; static long thing[8][0x60], spline[8][4]; long head[3], node[8][3], self[4]; g_head = head; memset(self, 0, sizeof self); static const unsigned char flags[8] = { 0xc, 0xd, 0x4, 0x8, 0x2c, 0xc, 0xde, 0xc }; CThing& other = *(CThing*)0x700;
    head[0] = (long)node[0]; for (int i = 0; i < 8; ++i) { node[i][0] = i == 7 ? (long)head : (long)node[i + 1]; node[i][2] = (long)thing[i]; ((unsigned char*)thing[i])[0x91] = flags[i]; spline[i][0] = (long)table; Component(thing[i], 0x3f, spline[i]); } g_refuse = spline[5]; const CThingFilter_IsValidCombatSpline filter(3, other);
    std::vector<CThing*> out; out.push_back((CThing*)0x10); (Dirty(), ((const CThingSearchTools*)self))->GetAllThings<CThing>(filter, out);
    static const int asked[4] = { 0, 5, 6, 7 }; WAS 'l', (long)self); for (int k = 0; k < 4; ++k) { WAS 't', (long)spline[asked[k]]); WAS 'v', (long)spline[asked[k]], 3, 0x700); } END;
    CHECK(out.size() == 4 && out[0] == (CThing*)0x10 && (void*)out[1] == thing[0] && (void*)out[2] == thing[6] && (void*)out[3] == thing[7]); head[0] = (long)head; (Dirty(), ((const CThingSearchTools*)self))->GetAllThings<CThing>(filter, out); WAS 'l', (long)self); END; CHECK(out.size() == 4);
    if (g_bad) { printf("0085b0d0 FAIL\n"); return 1; }
    printf("0085b0d0_TEST PASS\n");
    return 0;
}
