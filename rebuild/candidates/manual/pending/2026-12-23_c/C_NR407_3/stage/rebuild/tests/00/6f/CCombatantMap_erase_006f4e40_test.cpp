// Behaviour test for 0x006F4E40 std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, CCombatantInfo>, ..>::erase(iterator first, iterator last),
// linked with the row's object (the test only declares the function). The whole tree is cleared through _M_erase; any other range goes node by node in key order:
// unlinked, the CCombatantInfo destroyed (DefenderInfo first, then the attacker's sequences), freed, and the count goes down.
#include <stdio.h>
#include <string.h>
struct CCombatantInfo;
class CThingCreatureBase;
class CDefendingCombatantInfo { public: class CCombatRing { public: unsigned char Data[0x1c]; }; };
namespace std {
struct __false_type { };
struct _Rb_tree_node_base { long _M_color; _Rb_tree_node_base* _M_parent; _Rb_tree_node_base* _M_left; _Rb_tree_node_base* _M_right; };
template <class V> struct _Rb_tree_node;
template <class _Dummy> struct _Rb_global {
    static _Rb_tree_node_base* __cdecl _Rebalance_for_erase(_Rb_tree_node_base* z, _Rb_tree_node_base*& root, _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost);
};
template <class T> struct less;
template <class T> class allocator;
template <class A, class B> struct pair;
template <class P> struct _Select1st;
template <class T> struct _Nonconst_traits;
template <class V, class Traits> struct _Rb_tree_iterator { _Rb_tree_node_base* _M_node; };
template <class K, class V, class KeyOfValue, class Compare, class Alloc> class _Rb_tree {
public:
    _Rb_tree_node_base* _M_header;
    unsigned long       _M_node_count;
    void erase(_Rb_tree_iterator<V, _Nonconst_traits<V> > first, _Rb_tree_iterator<V, _Nonconst_traits<V> > last);
private:
    void _M_erase(_Rb_tree_node<V>* x);
};
template <class Iterator> void __fastcall __destroy_aux(Iterator first, Iterator last, const __false_type&);
}
typedef std::_Rb_tree_node_base TBase;
typedef std::pair<unsigned __int64 const, CCombatantInfo> TValue;
typedef std::_Rb_tree<unsigned __int64, TValue, std::_Select1st<TValue>, std::less<unsigned __int64>, std::allocator<TValue> > TTree;
typedef std::_Rb_tree_iterator<TValue, std::_Nonconst_traits<TValue> > TIterator;
typedef std::pair<unsigned __int64 const, CThingCreatureBase*> TAttacker;
typedef std::_Rb_tree<unsigned __int64, TAttacker, std::_Select1st<TAttacker>, std::less<unsigned __int64>, std::allocator<TAttacker> > TAttackers;

static char g_log[256]; static int g_n = 0; static const void* g_ptr[256];
static void Log(char what, const void* p) { if (g_n < 255) { g_log[g_n] = what; g_ptr[g_n] = p; ++g_n; g_log[g_n] = 0; } }
static bool g_watch = false;
extern "C" void __cdecl free(void* p) { if (g_watch) Log('F', p); }       // nothing is released, so nothing freed is ever read
class __declspec(novtable) CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('L', this); }    // 0x00A01C10, PLastAttacker
namespace std {
template <> void __fastcall __destroy_aux<CDefendingCombatantInfo::CCombatRing*>(CDefendingCombatantInfo::CCombatRing* first, CDefendingCombatantInfo::CCombatRing* last, const __false_type&)
{ Log((last - first) == 1 ? 'W' : 'w', first); }                           // 0x006F44E0
}
template <> void TTree::_M_erase(std::_Rb_tree_node<TValue>* x) { Log('E', x); }          // 0x006F4C20
template <> void TAttackers::_M_erase(std::_Rb_tree_node<TAttacker>* x) { Log('A', x); }  // the attackers' own tree

// a plain (uncoloured) unlink that keeps the links and the header right
static void Swap(TBase* z, TBase* by, TBase*& root) { if (root == z) root = by; else if (z->_M_parent->_M_left == z) z->_M_parent->_M_left = by; else z->_M_parent->_M_right = by; if (by) by->_M_parent = z->_M_parent; }
template <> TBase* std::_Rb_global<bool>::_Rebalance_for_erase(TBase* z, TBase*& root, TBase*& leftmost, TBase*& rightmost)
{
    Log('R', z);
    if (z->_M_left && z->_M_right) {
        TBase* y = z->_M_right; while (y->_M_left) y = y->_M_left;
        if (y->_M_parent != z) { Swap(y, y->_M_right, root); y->_M_right = z->_M_right; y->_M_right->_M_parent = y; }
        Swap(z, y, root); y->_M_left = z->_M_left; y->_M_left->_M_parent = y;
    } else Swap(z, z->_M_left ? z->_M_left : z->_M_right, root);
    TBase* header = (TBase*)((unsigned char*)&root - 4);
    TBase* p = root; if (p) { while (p->_M_left) p = p->_M_left; leftmost = p; p = root; while (p->_M_right) p = p->_M_right; rightmost = p; }
    else { leftmost = header; rightmost = header; }
    return z;
}
struct SInfo { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
struct SSequence { void* Data; SInfo* Info; };                              // CCountedPointer<CCombatSequenceBase>
static void __fastcall DeleteSequence(void* data) { Log('Q', data); }
struct SPointee { void** Vtable; long Refs; };                             // CDefPointeeBase: the count at +0x04, slot 1 at the last reference
static void __fastcall PointeeSlot1(void* self) { Log('X', self); }
static void* g_pointeeVtable[2] = { 0, (void*)PointeeSlot1 };
struct SNode {                                                              // 0x88 bytes
    TBase Base; unsigned __int64 Key;                                       // +0x10
    void* Parent; unsigned char Attacker[0x24];                             // +0x18, AttackerInfo +0x1c
    SSequence* First; SSequence* Last; SSequence* End;                      // +0x40 CombatSequences
    TBase* AttackersHeader; unsigned long AttackersCount; unsigned long Pad;   // +0x4c DefenderInfo.Attackers
    void* RingsFirst; void* RingsLast; void* RingsEnd;                      // +0x58 CombatWheel.CombatRings
    float LastPos[3]; long LastFrame;                                       // +0x64
    void* PLastAttacker[2];                                                 // +0x74
    SPointee* PAttackPattern; long PatternIndex, NextFrame;                 // +0x7c
};
typedef char SizeCheck[sizeof(SNode) == 0x88 ? 1 : -1];
static SNode g_header, g_node[5]; static TBase g_attackers[5]; static SSequence g_seq[5][2]; static SInfo g_info[5]; static CDefendingCombatantInfo::CCombatRing g_ring[5]; static SPointee g_def[5];
static TTree g_tree;
static void Link(SNode* p, SNode* l, SNode* r) { p->Base._M_left = l ? &l->Base : 0; p->Base._M_right = r ? &r->Base : 0; if (l) l->Base._M_parent = &p->Base; if (r) r->Base._M_parent = &p->Base; }
static void Build()                                                         // keys 0..4: 3 is the root, 1 (0, 2) and 4 its children
{
    memset(&g_header, 0, sizeof g_header); memset(g_node, 0, sizeof g_node);
    Link(&g_node[1], &g_node[0], &g_node[2]); Link(&g_node[3], &g_node[1], &g_node[4]);
    g_node[3].Base._M_parent = &g_header.Base; g_header.Base._M_parent = &g_node[3].Base; g_header.Base._M_left = &g_node[0].Base; g_header.Base._M_right = &g_node[4].Base;
    for (int i = 0; i < 5; ++i) {
        SNode& n = g_node[i]; n.Key = i;
        g_info[i].RefCount = i == 1 ? 2 : 1; g_info[i].DeleteFunc = DeleteSequence; g_info[i].Data = &g_info[i];   // node 1's sequence has another owner
        g_seq[i][0].Data = &g_info[i]; g_seq[i][0].Info = &g_info[i]; g_seq[i][1].Data = 0; g_seq[i][1].Info = 0;
        n.First = g_seq[i]; n.Last = g_seq[i] + 2; n.End = n.Last;
        n.AttackersHeader = &g_attackers[i]; n.AttackersCount = 1; g_attackers[i]._M_parent = (TBase*)&g_ring[i];
        n.RingsFirst = &g_ring[i]; n.RingsLast = n.RingsEnd = &g_ring[i] + 1;
        g_def[i].Vtable = g_pointeeVtable; g_def[i].Refs = i == 2 ? 2 : 1; n.PAttackPattern = &g_def[i];
    }
    g_tree._M_header = &g_header.Base; g_tree._M_node_count = 5; g_n = 0; g_log[0] = 0;
}
static void Erase(TBase* first, TBase* last) { TIterator a, b; a._M_node = first; b._M_node = last; g_watch = true; g_tree.erase(a, b); g_watch = false; }
static int At(const void* p, char what) { for (int i = 0; i < g_n; ++i) if (g_ptr[i] == p && g_log[i] == what) return i; return -1; }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
int main()
{
    // nothing to do: first == last
    Build(); Erase(&g_node[2].Base, &g_node[2].Base);
    CHECK(g_n == 0 && g_tree._M_node_count == 5);

    // [0, 3): nodes 0, 1, 2 in key order; node 1's sequence and node 2's pattern are still owned elsewhere
    Build(); Erase(&g_node[0].Base, &g_node[3].Base);
    CHECK(strcmp(g_log, "RXLWFAFQFFF" "RXLWFAFFF" "RLWFAFQFFF") == 0);
    CHECK(g_tree._M_node_count == 2);
    CHECK(g_header.Base._M_parent == &g_node[3].Base && g_header.Base._M_left == &g_node[3].Base && g_header.Base._M_right == &g_node[4].Base);
    CHECK(g_info[1].RefCount == 1 && g_def[2].Refs == 1 && At(&g_info[1], 'Q') < 0);
    for (int i = 0; i < 3; ++i) {
        SNode& n = g_node[i]; int r = At(&n, 'R');
        CHECK(r >= 0 && At(n.PLastAttacker, 'L') > r && At(&g_ring[i], 'W') > r && At(&g_ring[i], 'F') > r && At(&g_ring[i], 'A') > r && At(&g_attackers[i], 'F') > r);
        CHECK(At(g_seq[i], 'F') > At(&g_attackers[i], 'F') && At(&n, 'F') == At(g_seq[i], 'F') + 1);
    }
    CHECK(At(&g_node[0], 'F') < At(&g_node[1], 'R') && At(&g_node[1], 'F') < At(&g_node[2], 'R'));

    // [1, end): begins inside the tree, so it is not cleared at once although it runs to the end
    Build(); Erase(&g_node[1].Base, &g_header.Base);
    CHECK(At(&g_node[3], 'E') < 0 && g_tree._M_node_count == 1 && At(&g_node[0], 'R') < 0 && At(&g_node[4], 'F') == g_n - 1);

    // [begin, end): one call for the whole tree, then an empty header; an empty tree stays as it is
    Build(); Erase(&g_node[0].Base, &g_header.Base);
    CHECK(strcmp(g_log, "E") == 0 && g_ptr[0] == &g_node[3] && g_tree._M_node_count == 0);
    CHECK(g_header.Base._M_left == &g_header.Base && g_header.Base._M_right == &g_header.Base && g_header.Base._M_parent == 0);
    g_n = 0; Erase(&g_header.Base, &g_header.Base);
    CHECK(g_n == 0 && g_tree._M_node_count == 0);
    puts("006f4e40_TEST PASS");
    return 0;
}
