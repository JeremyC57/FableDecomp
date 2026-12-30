// Behaviour test of 0x004AC2C0, run on the object of the row: of the things in the scan that have one of the two parts and stand in the square, the nearest one; none leaves null
#define ROW "004ac2c0"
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
static void *g_list, *g_range;
class CThingSearchTools;
namespace std { template <class> struct logical_or; }
class CThingFilter_HasTC;
namespace std { template <class, class, class> class binary_compose; }
class CThingFilter_In2DRange;
template <class, class> class CFilter_Bind2;
class CThingCompare_Nearest;
class CThing;
class C3DVector;
class CClass;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
class CThingSearchTools { public: template <class A0, class A1, class A2> bool GetPBestThing(CFilter_Bind2<std::binary_compose<std::logical_or<bool>, CThingFilter_HasTC, CThingFilter_HasTC>, CThingFilter_In2DRange> const & a0, CThingCompare_Nearest const & a1, CThing ** a2) const; protected: std::list<CClass *, std::allocator<CClass *> > const & PeekClassList() const;  friend int __cdecl ::main(); };
class CThingFilter_HasTC { public: bool operator()(CThing const & a0) const;  friend int __cdecl ::main(); };
class CThingFilter_In2DRange { public: bool operator()(CThing const & a0) const;  friend int __cdecl ::main(); };
class CThing { public: C3DVector const & GetPos() const;  friend int __cdecl ::main(); };
C3DVector const & CThing::GetPos() const { return *(const C3DVector*)((const char*)this + 4); }
bool CThingFilter_HasTC::operator()(CThing const & a0) const { return *(const long*)&a0 == *(const long*)this; }
bool CThingFilter_In2DRange::operator()(CThing const & a0) const { CHECK((void*)this == g_range); return ((const long*)&a0)[4] != 0; }
std::list<CClass *, std::allocator<CClass *> > const & CThingSearchTools::PeekClassList() const { Did('l', (long)this); return *(const std::list<CClass*, std::allocator<CClass*> >*)&g_list; }
int main()
{
    static long thing[4][0x98 / 4]; long head[3], node[4][3]; static long compose[3] = { 0, 0x23, 0x34 }, range[4]; long filter[2] = { (long)compose, (long)range }; float pos[3] = { 1, 2, 3 }; CThing* best = (CThing*)1; int i; g_list = head; g_range = range; head[0] = head[1] = (long)head;
    typedef CFilter_Bind2<std::binary_compose<std::logical_or<bool>, CThingFilter_HasTC, CThingFilter_HasTC>, CThingFilter_In2DRange> F_; const CThingSearchTools* p = (const CThingSearchTools*)0x70;
#define BEST p->GetPBestThing<F_, CThingCompare_Nearest, CThing>(*(F_*)filter, *(CThingCompare_Nearest*)pos, &best)
    CHECK(!BEST && best == 0); WAS 'l', 0x70); END; for (i = 0; i < 4; ++i) { node[i][0] = (long)(i < 3 ? node[i + 1] : head); node[i][1] = 0; node[i][2] = (long)thing[i]; thing[i][0] = 0x23; ((char*)thing[i])[0x91] = 0x0c; F(thing[i], 4) = 1.0f + 4 - i; F(thing[i], 8) = 2; F(thing[i], 12) = 3; thing[i][4] = 1; } head[0] = (long)node[0];
    CHECK(BEST && best == (CThing*)thing[3]); thing[3][4] = 0; CHECK(BEST && best == (CThing*)thing[2]); thing[2][0] = 0x35; CHECK(BEST && best == (CThing*)thing[1]); thing[2][0] = 0x34; CHECK(BEST && best == (CThing*)thing[2]);
    static const char out[5] = { 0x08, 0x04, 0x0d, 0x2c, 0x00 }; for (i = 0; i < 5; ++i) { ((char*)thing[2])[0x91] = out[i]; CHECK(BEST && best == (CThing*)thing[1]); } ((char*)thing[2])[0x91] = (char)0xde; CHECK(BEST && best == (CThing*)thing[2]);
    F(thing[0], 4) = 1; F(thing[0], 8) = 2.5f; CHECK(BEST && best == (CThing*)thing[0]); F(thing[0], 8) = 2; F(thing[0], 12) = 9; CHECK(BEST && best == (CThing*)thing[2]); for (i = 0; i < 4; ++i) thing[i][4] = 0; best = (CThing*)1; CHECK(!BEST && best == 0);
    if (g_bad) { printf("004ac2c0 FAIL\n"); return 1; }
    printf("004ac2c0_TEST PASS\n");
    return 0;
}
