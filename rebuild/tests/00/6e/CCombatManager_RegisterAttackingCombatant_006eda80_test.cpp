// Behaviour test of 0x006EDA80, run on the object of the row: the attacker leaves his old fight when he has one (and the attacked is entered when he is not known), gets an entry when he has none, his sequences, his target and the number of attackers; the attacked who can hide is told of the danger
#define ROW "006eda80"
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
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
extern "C" void __cdecl free(void* p) { Did('f', (long)p); }
static bool g_melee, g_filled; static long g_node[3][0x24], g_head[0x24];
class CCombatManager;
class CThingCreatureBase;
class CCombatSequenceBase;
template <class> class CCountedPointer;
namespace std { struct __false_type; }
struct CCombatantInfo;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { struct _Rb_tree_node_base; }
class CDefendingCombatantInfo;
class CTCStealth;
class CThing;
namespace NStealth { enum EDangerStatus { }; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CCombatManager { private: void RegisterAttackingCombatant(CThingCreatureBase & a0, CThingCreatureBase & a1, bool a2); private: void FillCombatSequenceList(CThingCreatureBase & a0, CThingCreatureBase & a1, std::vector<CCountedPointer<CCombatSequenceBase>, std::allocator<CCountedPointer<CCombatSequenceBase> > > & a2) const; private: void RegisterAttackedCombatant(CThingCreatureBase & a0, CThingCreatureBase & a1); private: void DeregisterAttackingCombatant(CThingCreatureBase & a0);  friend int __cdecl ::main(); };
class CThingCreatureBase { public: bool IsInMeleeAsAttacker() const;  friend int __cdecl ::main(); };
struct CCombatantInfo { public: CCombatantInfo(CCombatantInfo const & a0); public: CCombatantInfo();  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo>, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo> > > { private: std::_Rb_tree_iterator<std::pair<unsigned __int64 const, CCombatantInfo>, std::_Nonconst_traits<std::pair<unsigned __int64 const, CCombatantInfo> > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<unsigned __int64 const, CCombatantInfo> const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<unsigned __int64 const, CCombatantInfo>, std::_Nonconst_traits<std::pair<unsigned __int64 const, CCombatantInfo> > > {  public: void* Node; _Rb_tree_iterator(void* node) : Node(node) { } friend int __cdecl ::main(); }; }
class CDefendingCombatantInfo { public: ~CDefendingCombatantInfo();  friend int __cdecl ::main(); };
class CTCStealth { public: void SetAsInDanger(CThing const & a0, NStealth::EDangerStatus a1);  friend int __cdecl ::main(); };
namespace std { template <class A0> void __fastcall __destroy_aux(CCountedPointer<CCombatSequenceBase> * a0, CCountedPointer<CCombatSequenceBase> * a1, std::__false_type const & a2); }
namespace std { template<> void __fastcall __destroy_aux<CCountedPointer<CCombatSequenceBase> *>(CCountedPointer<CCombatSequenceBase> * a0, CCountedPointer<CCombatSequenceBase> * a1, std::__false_type const & a2) { Did('v', (long)a0, (long)a1); } }
std::_Rb_tree_iterator<std::pair<unsigned __int64 const, CCombatantInfo>, std::_Nonconst_traits<std::pair<unsigned __int64 const, CCombatantInfo> > > std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo>, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo> > >::_M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<unsigned __int64 const, CCombatantInfo> const & a2, std::_Rb_tree_node_base * a3) { const long* v = (const long*)&a2; Did('i', (long)this, v[0], v[1], v[2]); g_node[2][6] = v[2]; g_node[2][4] = v[0]; g_node[2][5] = v[1]; if (a1 != (void*)(g_head[1] ? g_head[1] : (long)g_head)) ++g_bad; if (g_head[1]) { g_node[1][2] = (long)g_node[2]; } return std::_Rb_tree_iterator<std::pair<unsigned __int64 const, CCombatantInfo>, std::_Nonconst_traits<std::pair<unsigned __int64 const, CCombatantInfo> > >(g_node[2]); }
CDefendingCombatantInfo::~CDefendingCombatantInfo() { Did('x', ((long*)this)[1]); }
CCombatantInfo::CCombatantInfo(CCombatantInfo const & a0) { Did('c'); memcpy(this, &a0, 0x70); }
void CTCStealth::SetAsInDanger(CThing const & a0, NStealth::EDangerStatus a1) { Did('h', (long)this, (long)&a0, a1); }
void CCombatManager::FillCombatSequenceList(CThingCreatureBase & a0, CThingCreatureBase & a1, std::vector<CCountedPointer<CCombatSequenceBase>, std::allocator<CCountedPointer<CCombatSequenceBase> > > & a2) const { Did('F', (long)this, (long)&a0, (long)&a1, (long)&a2); }
CCombatantInfo::CCombatantInfo() { Did('n'); memset(this, 0, 0x70); ((long*)this)[14] = 0x60; if (g_filled) { ((long*)this)[10] = 0x5550; ((long*)this)[11] = 0x5560; } }
void CCombatManager::RegisterAttackedCombatant(CThingCreatureBase & a0, CThingCreatureBase & a1) { Did('R', (long)this, (long)&a0, (long)&a1); if (!g_head[1]) { g_head[1] = g_head[2] = g_head[3] = (long)g_node[1]; g_node[1][1] = (long)g_head; } else { g_node[0][3] = g_head[3] = (long)g_node[1]; g_node[1][1] = (long)g_node[0]; } }
void CCombatManager::DeregisterAttackingCombatant(CThingCreatureBase & a0) { Did('D', (long)this, (long)&a0); }
bool CThingCreatureBase::IsInMeleeAsAttacker() const { Did('?', (long)this); return g_melee; }
int main()
{
    g_read = g_did = 0;
    static long a[0x80], b[0x80], stealth, mgr[8]; long i, round; CCombatManager* m = (CCombatManager*)mgr; long bits[2];
    for (round = 0; round < 16; ++round) {
        bool melee = (round & 1) != 0, known = (round & 2) != 0, victim = (round & 4) != 0 || !melee, hides = (round & 8) != 0; Thing(b, 0x36, (long)&stealth); if (!hides) b[9] = ~b[9]; memset(a, 0, sizeof a); a[6] = 2; a[7] = 1; b[6] = 2; b[7] = 3; a[0x57] = 0x55555550; g_melee = melee;
        memset(g_node, 0x55, sizeof g_node); for (i = 0; i < 3; ++i) g_node[i][2] = g_node[i][3] = 0; long* h = g_head; h[0] = 0; mgr[4] = (long)h; mgr[5] = known + victim; g_node[0][4] = 2; g_node[0][5] = 1; g_node[1][4] = 2; g_node[1][5] = 3; g_node[1][0x14] = 0x700; h[0x14] = 0x701; h[4] = 0;
        long* root = known ? g_node[0] : victim ? g_node[1] : 0; h[1] = h[2] = h[3] = root ? (long)root : (long)h; if (!root) { h[1] = 0; } if (known && victim) { g_node[0][3] = (long)g_node[1]; h[3] = (long)g_node[1]; g_node[1][1] = (long)g_node[0]; } if (root) root[1] = (long)h; g_filled = (round & 6) != 0;
        FILL; m->RegisterAttackingCombatant(*(CThingCreatureBase*)a, *(CThingCreatureBase*)b, (round & 2) != 0);
        WAS '?', (long)a); if (melee) { WAS 'D', (long)mgr, (long)a); if (!victim) WAS 'R', (long)mgr, (long)a, (long)b); }
        long* n = known ? g_node[0] : g_node[2]; if (!known) { WAS 'n'); WAS 'c'); WAS 'i', (long)mgr + 0x10, 2, 1, (long)a); for (i = 0; i < 2; ++i) { WAS 'x', 0x60); if (g_filled) { WAS 'v', 0x5550, 0x5560); WAS 'f', 0x5550); } else WAS 'v', 0, 0); } }
        WAS 'F', (long)mgr, (long)a, (long)b, (long)(n + 16)); if (hides) WAS 'h', (long)&stealth, (long)a, 3); END; CHECK(a[0x57] == 0x55555554);
        CHECK(n[7] == (long)b && n[8] == 0x700 && n[9] == -1 && n[10] == 0x55555500 && n[11] == -1 && n[12] == 0x55555555 && n[13] == 0x55555555 && n[14] == (0x55555500 | (round & 2) >> 1) && n[15] == -1 && n[16] == 0x55555555 && n[6] == (known ? 0x55555555 : (long)a)); (void)bits;
    }
    if (g_bad) { printf("006eda80 FAIL\n"); return 1; }
    printf("006eda80_TEST PASS\n");
    return 0;
}
