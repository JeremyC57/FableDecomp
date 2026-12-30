// Behaviour test of 0x006AEB60, run on the object of the row: the followers are asked in order until the thing is found; no thing and an empty list give false
#define ROW "006aeb60"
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
class CTCRegionFollower;
class CThing;
class CBaseIntelligentPointer;
class CBaseObject;
class CTCRegionFollower { public: bool IsRegionFollower(CThing const * a0) const;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('g', (long)this); return (CBaseObject*)((const long*)this)[1]; }
int main()
{
    g_read = g_did = 0;
    long head[4], n[3][4], f[4] = { 0x51, 0x52, 0x53, (long)head }; const CTCRegionFollower* r = (const CTCRegionFollower*)f; head[0] = (long)n[0]; n[0][0] = (long)n[1]; n[1][0] = (long)n[2]; n[2][0] = (long)head; for (int i = 0; i < 3; ++i) n[i][3] = 0x100 + i; n[2][3] = 0;
    CHECK(r->IsRegionFollower((const CThing*)0x101)); WAS 'g', (long)(n[0] + 2)); WAS 'g', (long)(n[1] + 2)); END; CHECK(!r->IsRegionFollower((const CThing*)0x200)); g_read = 3; END; CHECK(!r->IsRegionFollower(0)); END; CHECK(r->IsRegionFollower((const CThing*)0x100)); g_read = 1; END; head[0] = (long)head; CHECK(!r->IsRegionFollower((const CThing*)0x100)); END;
    if (g_bad) { printf("006aeb60 FAIL\n"); return 1; }
    printf("006aeb60_TEST PASS\n");
    return 0;
}
