// Behaviour test of 0x00612980, run on the object of the row: region, name, position, length, graphic and angle go over, the name through its copy constructor
#define ROW "00612980"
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
class CTCInventoryMap;
class CCharString;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __false_type; }
class CTCInventoryMap { public: class CUIMiniMapMarker;  friend int __cdecl ::main(); };
class CTCInventoryMap::CUIMiniMapMarker { public: CUIMiniMapMarker(CTCInventoryMap::CUIMiniMapMarker const & a0);  friend int __cdecl ::main(); };
class CCharString { public: CCharString(CCharString const & a0); public: ~CCharString(); public: CCharString const & operator=(CCharString const & a0);  public: long v; friend int __cdecl ::main(); };
namespace std { template<> class vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> > { protected: void _M_insert_overflow(CTCInventoryMap::CUIMiniMapMarker * a0, CTCInventoryMap::CUIMiniMapMarker const & a1, std::__false_type const & a2, unsigned int a3, bool a4);  friend int __cdecl ::main(); }; }
CCharString::CCharString(CCharString const & a0) { Did('c', (long)this, (long)&a0); v = 0x99; }
CCharString::~CCharString() { }
CCharString const & CCharString::operator=(CCharString const & a0) { return *(CCharString*)0; }
void std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::_M_insert_overflow(CTCInventoryMap::CUIMiniMapMarker * a0, CTCInventoryMap::CUIMiniMapMarker const & a1, std::__false_type const & a2, unsigned int a3, bool a4) { }
int main()
{
    g_read = g_did = 0;
    typedef CTCInventoryMap::CUIMiniMapMarker M; long from[8] = { 1, 2, 3, 4, 5, 6, 7, 8 }, to[8]; memset(to, 0x55, sizeof to); CHECK(new (to) M(*(const M*)from) == (M*)to); WAS 'c', (long)(to + 1), (long)(from + 1)); END; for (int i = 0; i < 8; ++i) CHECK(to[i] == (i == 1 ? 0x99 : i == 7 ? 0x55555555 : i + 1));
    if (g_bad) { printf("00612980 FAIL\n"); return 1; }
    printf("00612980_TEST PASS\n");
    return 0;
}
