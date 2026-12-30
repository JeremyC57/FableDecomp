// Behaviour test of 0x0065CE9B, run on the object of the row: writing: the crimes go through a list, the frame is written as a distance; reading: the crimes are put in, the frame is counted from now; then the other values
#define ROW "0065ce9b"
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
static bool g_saving; static long g_list; static long N(const char* s) { long n = 0; while (*s) n = n * 31 + *s++; return n; }
class CTCVillage;
class CPersistContext;
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class> class set; }
namespace std { template <class> struct _Const_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { template <class, class> struct pair; }
class CWorld;
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template <class> class back_insert_iterator; }
class CTCVillage { public: virtual void OnSerialise(CPersistContext & a0, bool a1);  friend int __cdecl ::main(); };
class CPersistContext { public: template <class A0> void Transfer(char const * a0, bool & a1, bool const & a2); public: template <class A0> void Transfer(char const * a0, long & a1); public: template <class A0> void Transfer(char const * a0, long & a1, long const & a2); public: template <class A0> void TransferVector(char const * a0, std::vector<long, std::allocator<long> > & a1); public: template <class A0> void Transfer(char const * a0, bool & a1);  friend int __cdecl ::main(); };
namespace std { template<> class set<long, std::less<long>, std::allocator<long> > { public: std::pair<std::_Rb_tree_iterator<long, std::_Const_traits<long> >, bool> insert(long const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<long, std::_Const_traits<long> > {  public: void* Node; _Rb_tree_iterator(void* node) : Node(node) { } friend int __cdecl ::main(); }; }
namespace std { template<> struct pair<std::_Rb_tree_iterator<long, std::_Const_traits<long> >, bool> {  public: long V[2]; pair() { } friend int __cdecl ::main(); }; }
class CWorld { public: static long __fastcall GetFrame();  friend int __cdecl ::main(); };
namespace std { template<> class vector<long, std::allocator<long> > { public: void reserve(unsigned int a0);  public: long *B, *E, *C; friend int __cdecl ::main(); }; }
namespace std { template<> class back_insert_iterator<std::vector<long, std::allocator<long> > > {  public: void* Container; explicit back_insert_iterator(void* container) : Container(container) { } friend int __cdecl ::main(); }; }
template<> void CPersistContext::Transfer<bool>(char const * a0, bool & a1, bool const & a2) { Did('d', (long)this, N(a0), (long)&a1, a2); }
template<> void CPersistContext::Transfer<long>(char const * a0, long & a1) { Did('n', (long)this, N(a0), (long)&a1); }
std::pair<std::_Rb_tree_iterator<long, std::_Const_traits<long> >, bool> std::set<long, std::less<long>, std::allocator<long> >::insert(long const & a0) { Did('i', (long)this, a0); return std::pair<std::_Rb_tree_iterator<long, std::_Const_traits<long> >, bool>(); }
template<> void CPersistContext::Transfer<long>(char const * a0, long & a1, long const & a2) { Did('l', (long)this, N(a0), a1, a2); }
long __fastcall CWorld::GetFrame() { Did('f'); return 100; }
template<> void CPersistContext::TransferVector<long>(char const * a0, std::vector<long, std::allocator<long> > & a1) { if (!g_list) g_list = (long)&a1; Did('v', (long)this, N(a0), (long)&a1 - g_list); if (!g_saving) { a1.B = (long*)malloc(8); a1.B[0] = 31; a1.B[1] = 32; a1.E = a1.C = a1.B + 2; } }
namespace std { template <class A0, class A1> std::back_insert_iterator<std::vector<long, std::allocator<long> > > __fastcall copy(std::_Rb_tree_iterator<long, std::_Const_traits<long> > a0, std::_Rb_tree_iterator<long, std::_Const_traits<long> > a1, std::back_insert_iterator<std::vector<long, std::allocator<long> > > a2); }
namespace std { template<> std::back_insert_iterator<std::vector<long, std::allocator<long> > > __fastcall copy<std::_Rb_tree_iterator<long, std::_Const_traits<long> >, std::back_insert_iterator<std::vector<long, std::allocator<long> > > >(std::_Rb_tree_iterator<long, std::_Const_traits<long> > a0, std::_Rb_tree_iterator<long, std::_Const_traits<long> > a1, std::back_insert_iterator<std::vector<long, std::allocator<long> > > a2) { Did('c', (long)a0.Node, (long)a1.Node, (long)a2.Container - g_list); return a2; } }
void std::vector<long, std::allocator<long> >::reserve(unsigned int a0) { g_list = (long)this; Did('r', a0); B = E = (long*)malloc(8); C = B + 2; }
template<> void CPersistContext::Transfer<bool>(char const * a0, bool & a1) { Did('b', (long)this, N(a0), (long)&a1); }
int main()
{
    static long m[0xe8 / 4]; long head[4]; head[2] = 0x222; m[0x64 / 4] = (long)head; m[0x68 / 4] = 2; CTCVillage* p = (CTCVillage*)m; long self = (long)m, c; static long raw[0x40]; c = (long)raw; CPersistContext& context = *(CPersistContext*)raw; int full, mode;
    for (full = 0; full < 2; ++full) for (mode = 0; mode < 4; mode += 2) {   // text and binary, the mode is at +0x18
        g_saving = true; raw[0x18 / 4] = mode + 1; m[0x80 / 4] = 1000; ((char*)m)[0xb2] = 1; ((char*)m)[0xb3] = 0; p->CTCVillage::OnSerialise(context, full != 0);
        WAS 'b', c, N("HasBeenInitiallyPopulated"), self + 0x7a); WAS 'r', 2); WAS 'c', 0x222, (long)head, 0); WAS 'v', c, N("PlayersCrimes"), 0); WAS 'f'); WAS 'l', c, N("FramePlayerLastSeenByGuard"), 900, 0);
        if (full) WAS 'n', c, N("AmountOfFineAlreadyPaid"), self + 0xa0); WAS 'b', c, N("Limbo"), self + 0xb2); WAS 'b', c, N("IsEnemyBecauseOfCrime"), self + 0x7c); WAS 'd', c, N("CurrentIsHeroCriminal"), self + 0xe4, 0); END; CHECK(m[0x80 / 4] == 1000 && ((char*)m)[0xb3] == 0);
        g_saving = false; raw[0x18 / 4] = mode; m[0x80 / 4] = -20; g_list = 0; p->CTCVillage::OnSerialise(context, full != 0);
        WAS 'b', c, N("HasBeenInitiallyPopulated"), self + 0x7a); WAS 'v', c, N("PlayersCrimes"), 0); WAS 'i', self + 0x64, 31); WAS 'i', self + 0x64, 32); WAS 'n', c, N("FramePlayerLastSeenByGuard"), self + 0x80); WAS 'f');
        if (full) WAS 'n', c, N("AmountOfFineAlreadyPaid"), self + 0xa0); WAS 'b', c, N("Limbo"), self + 0xb2); WAS 'b', c, N("IsEnemyBecauseOfCrime"), self + 0x7c); WAS 'd', c, N("CurrentIsHeroCriminal"), self + 0xe4, 0); END; CHECK(m[0x80 / 4] == 80 && ((char*)m)[0xb3] == 1); g_list = 0;
    }
    if (g_bad) { printf("0065ce9b FAIL\n"); return 1; }
    printf("0065ce9b_TEST PASS\n");
    return 0;
}
