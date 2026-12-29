// Behaviour test of 0x00748AF0, run on the object of the row: every thing goes over through the pointer class, its two words of danger beside it; the place behind the last comes back
#define ROW "00748af0"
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
class CThing;
template <class> class CIntelligentPointer;
namespace NStealth { class CDangerStatus; }
namespace std { template <class, class> struct pair; }
namespace std { struct random_access_iterator_tag; }
class CBaseIntelligentPointer;
class CBaseObject;
class CBaseIntelligentPointer { public: void SetPItem(CBaseObject * a0); public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus> * __fastcall __copy(std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus> * a0, std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus> * a1, std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus> * a2, std::random_access_iterator_tag const & a3, int * a4); }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)this, (long)a0); }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('g', (long)this); return (CBaseObject*)((const long*)this)[1]; }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> P; const std::random_access_iterator_tag& tag = *(std::random_access_iterator_tag*)0; long a[4][4], b[4][4]; int i; for (i = 0; i < 4; ++i) { a[i][0] = 0x51; a[i][1] = 0x100 + i; a[i][2] = 0x200 + i; a[i][3] = 0x300 + i; } memset(b, 0x55, sizeof b);
    CHECK(((void*)std::__copy<P*, P*, int>((P*)a, (P*)a, (P*)b, tag, (int*)0) == b)); END; CHECK(((void*)std::__copy<P*, P*, int>((P*)a, (P*)(a + 3), (P*)b, tag, (int*)0) == b + 3)); for (i = 0; i < 3; ++i) { WAS 'g', (long)a[i]); WAS 's', (long)b[i], 0x100 + i); CHECK(b[i][0] == 0x55555555 && b[i][2] == 0x200 + i && b[i][3] == 0x300 + i); } END; CHECK(b[3][2] == 0x55555555 && b[3][3] == 0x55555555);
    if (g_bad) { printf("00748af0 FAIL\n"); return 1; }
    printf("00748af0_TEST PASS\n");
    return 0;
}
