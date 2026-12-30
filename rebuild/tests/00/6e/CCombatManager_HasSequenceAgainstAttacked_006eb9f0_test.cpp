// Behaviour test of 0x006EB9F0, run on the object of the row: the entry of the creature, then the entry of the one it attacks, are looked up by the id of 8 bytes; true for an index of 0 and more
#define ROW "006eb9f0"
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
static long (*g_node)[16]; static long g_index;
class CCombatManager;
class CThingCreatureBase;
struct CCombatantInfo;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Rb_tree_node; }
class CCombatManager { public: bool HasSequenceAgainstAttacked(CThingCreatureBase const & a0); private: long GetBestSequenceIndexAttackerOnDefender(CCombatantInfo const & a0, CCombatantInfo const & a1) const;  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo>, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo> > > { private: template <class A0> std::_Rb_tree_node<std::pair<unsigned __int64 const, CCombatantInfo> > * _M_find(unsigned __int64 const & a0) const;  friend int __cdecl ::main(); }; }
template<> std::_Rb_tree_node<std::pair<unsigned __int64 const, CCombatantInfo> > * std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo>, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo> > >::_M_find<unsigned __int64>(unsigned __int64 const & a0) const { const long* k = (const long*)&a0; Did('f', (long)this, k[0], k[1]); return (std::_Rb_tree_node<std::pair<unsigned __int64 const, CCombatantInfo> >*)g_node[k[0] == 0x3333]; }
long CCombatManager::GetBestSequenceIndexAttackerOnDefender(CCombatantInfo const & a0, CCombatantInfo const & a1) const { Did('b', (long)this, (long)&a0, (long)&a1); return g_index; }
int main()
{
    g_read = g_did = 0;
    long creature[2][16], m[8]; static long node[2][16]; int i; creature[0][6] = 0x1111; creature[0][7] = 0x2222; creature[1][6] = 0x3333; creature[1][7] = 0x4444; node[0][7] = (long)creature[1]; g_node = node; static const long index[4] = { 0, 1, -1, 0x7fffffff };
    for (i = 0; i < 4; ++i) { g_index = index[i]; CHECK(((CCombatManager*)m)->HasSequenceAgainstAttacked(*(const CThingCreatureBase*)creature[0]) == (i != 2)); WAS 'f', (long)(m + 4), 0x1111, 0x2222); WAS 'f', (long)(m + 4), 0x3333, 0x4444); WAS 'b', (long)m, (long)(node[0] + 6), (long)(node[1] + 6)); END; }
    if (g_bad) { printf("006eb9f0 FAIL\n"); return 1; }
    printf("006eb9f0_TEST PASS\n");
    return 0;
}
