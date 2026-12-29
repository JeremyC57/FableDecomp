// Behaviour test of 0x00943AA0, run on the object of the row: the base is built, the table is the one of the pointer to the base task, the item of the other pointer is set
#define ROW "00943aa0"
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
static long g_temp, g_kind;    // the pointer made last, and its table when its item is set
class CVillageTaskBase; class CVillageTaskCarryCrate;
template <class T> class CIntelligentPointer { public: template <class U> CIntelligentPointer(CIntelligentPointer<U>& other); };
class CBaseIntelligentPointer;
class CBaseObject;
class CBaseIntelligentPointer { public: void SetPItem(CBaseObject * a0); public: CBaseObject * GetPItem() const; public: CBaseIntelligentPointer(); public: virtual ~CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { if ((long)this == g_temp) { g_kind = *(long*)this; Did('s', 0, (long)a0); } else Did('S', (long)this, (long)a0); Item = (long)a0; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { if ((long)this == g_temp) Did('g'); else Did('G', (long)this); return (CBaseObject*)Item; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Item = 0x55555555; Did('c'); g_temp = (long)this; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x', (long)this == g_temp); }
int main()
{
    long p[3] = { 0, 0, 0x55555555 }, other[2] = { 0x55555555, 0x44 }; void* got = new (p) CIntelligentPointer<CVillageTaskBase>(*(CIntelligentPointer<CVillageTaskCarryCrate>*)other); CHECK(got == p);
    WAS 'c'); WAS 'G', (long)other); WAS 's', 0, 0x44); END; CHECK(p[0] == g_kind && p[1] == 0x44 && p[2] == 0x55555555 && other[1] == 0x44 && other[0] == 0x55555555); long m[2] = { 0, 0 }; g_temp = (long)m; ((*(void (__fastcall**)(void*, int, unsigned))g_kind)(m, 0, 0)); WAS 'x', 1); END;
    if (g_bad) { printf("00943aa0 FAIL\n"); return 1; }
    printf("00943aa0_TEST PASS\n");
    return 0;
}
