// Behaviour test of 0x0065D7D6, run on the object of the row: the base is built, the table is the one of the pointer and the item of the other pointer is set
#define ROW "0065d7d6"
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
class CThingBuilding;
template <class> class CIntelligentPointer;
class CBaseIntelligentPointer;
class CBaseObject;
class CBaseIntelligentPointer { public: void SetPItem(CBaseObject * a0); public: CBaseObject * GetPItem() const; public: CBaseIntelligentPointer(); public: virtual ~CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CThingBuilding> : public CBaseIntelligentPointer { public: CIntelligentPointer(CIntelligentPointer<CThingBuilding> const & a0);  friend int __cdecl ::main(); };
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)this, (long)a0); }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('g', (long)this); return (CBaseObject*)0x77; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Did('c', (long)this); }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x', (long)this); }
int main()
{
    typedef CIntelligentPointer<CThingBuilding> P; long m[2] = { 0, 0 }; long other[2]; new (m) P(*(const P*)other); WAS 'c', (long)m); WAS 'g', (long)other); WAS 's', (long)m, 0x77); END; CHECK(m[0] != 0); (*(void (__fastcall**)(void*, int, unsigned))m[0])(m, 0, 0); WAS 'x', (long)m); END;
    if (g_bad) { printf("0065d7d6 FAIL\n"); return 1; }
    printf("0065d7d6_TEST PASS\n");
    return 0;
}
