// Behaviour test of 0x00655145, run on the object of the row: the base is built, the table is the one of the pointer and the item is set
#define ROW "00655145"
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
class CThingPhysical;
template <class> class CIntelligentPointer;
class CBaseIntelligentPointer;
class CBaseObject;
class CBaseIntelligentPointer { public: void SetPItem(CBaseObject * a0); public: CBaseIntelligentPointer(); public: virtual ~CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CThingPhysical const> : public CBaseIntelligentPointer { public: CIntelligentPointer(CThingPhysical const * a0);  friend int __cdecl ::main(); };
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)this, (long)a0); }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Did('c', (long)this); }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('~', (long)this); }
int main()
{
    g_read = g_did = 0;
    typedef CIntelligentPointer<const CThingPhysical> P; long p[3] = { 0x51, 0x52, 0x53 }; CHECK(new (p) P((const CThingPhysical*)0x44) == (P*)p); WAS 'c', (long)p); WAS 's', (long)p, 0x44); END; CHECK(p[0] != 0x51 && p[1] == 0x52 && p[2] == 0x53); long base[2]; new (base) CBaseIntelligentPointer; g_did = 0; CHECK(p[0] != base[0]);
    (*(void (__fastcall**)(void*, int, unsigned))p[0])(p, 0, 0); WAS '~', (long)p); END; (*(void (__fastcall**)(void*, int, unsigned))p[0])(p, 0, 1); WAS '~', (long)p); WAS 'd', (long)p); END;
    if (g_bad) { printf("00655145 FAIL\n"); return 1; }
    printf("00655145_TEST PASS\n");
    return 0;
}
