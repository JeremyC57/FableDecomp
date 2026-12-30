// Behaviour test of 0x0070D030, run on the object of the row: time for the mode 1, distance for 2, for 3 and 4 the old percentage is kept and the new one stored; the other modes do nothing of it; the alphas come after it
#define ROW "0070d030"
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
class CAnimSet;
class CAnimateThingUpdate;
class CAnimSet { private: void Update(CAnimateThingUpdate const & a0); private: void UpdateDistanceMoved(float a0); private: void UpdateInternalAlphas(); private: void UpdateTimePassed(float a0);  friend int __cdecl ::main(); };
void CAnimSet::UpdateDistanceMoved(float a0) { Did('d', (long)this, *(long*)&a0); }
void CAnimSet::UpdateInternalAlphas() { Did('a', (long)this, ((long*)this)[7], ((long*)this)[8]); }
void CAnimSet::UpdateTimePassed(float a0) { Did('t', (long)this, *(long*)&a0); }
int main()
{
    g_read = g_did = 0;
    long set[0x20], update[4] = { 0x3f800000, 0x40000000, 0x40400000, 0x55 }; for (int mode = -1; mode < 8; ++mode) {
        memset(set, 0x55, sizeof set); set[0] = mode; set[7] = 0x3f000000; FILL; ((CAnimSet*)set)->Update(*(const CAnimateThingUpdate*)update); if (mode == 1) WAS 't', (long)set, 0x3f800000); if (mode == 2) WAS 'd', (long)set, 0x40000000); bool p = mode == 3 || mode == 4; WAS 'a', (long)set, p ? 0x40400000 : 0x3f000000, p ? 0x3f000000 : 0x55555555); END;
        for (int i = 1; i < 0x20; ++i) if (i != 7 && i != 8) CHECK(set[i] == 0x55555555); }
    if (g_bad) { printf("0070d030 FAIL\n"); return 1; }
    printf("0070d030_TEST PASS\n");
    return 0;
}
