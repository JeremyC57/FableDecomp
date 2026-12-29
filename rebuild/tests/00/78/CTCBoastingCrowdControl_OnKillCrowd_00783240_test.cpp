// Behaviour test for 0x00783240 CTCBoastingCrowdControl::OnKillCrowd(CThing&), linked with the row object: it looks the hero's 64-bit UID (+0x18 of the thing) up
// in HeroCrowdThings (+0x10) through the tree's _M_find 0x00782E90 (a stub here that searches a real tree) and, when the entry is there, takes the node out
// (_Rebalance_for_erase 0x0042A34E, a stub), destroys its intelligent pointer, frees it and takes one off the count. An unknown hero changes nothing.
class CThing;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
#include <stdio.h>
#include <string.h>

class CTCBoastingCrowdControl { public: void OnKillCrowd(CThing& hero); };
typedef unsigned __int64 CKey;
typedef std::pair<const CKey, CIntelligentPointer<CThing> > CValue;
typedef std::_Rb_tree<CKey, CValue, std::_Select1st<CValue>, std::less<CKey>, std::allocator<CValue> > CTree;
typedef std::_Rb_tree_node<CValue> CNode;

static unsigned char g_control[0x20], g_hero[0x40];
static std::_Rb_tree_node_base g_header;
static unsigned char g_node[3][sizeof(CNode)];
static unsigned char* g_back = 0;
static int g_order = 0, g_find = 0, g_rebalance = 0, g_pointer = 0, g_free = 0, g_wrong = 0;
static const std::_Rb_tree_node_base* g_out = 0;

static CNode* Node(int i) { return reinterpret_cast<CNode*>(g_node[i]); }
static CKey Key(unsigned long high, unsigned long low) { return ((CKey)high << 32) | low; }

namespace std {
template <> template <> CNode* CTree::_M_find<CKey>(const CKey& key) const
{
    g_find = ++g_order;
    if ((const void*)this != g_control + 0x10) ++g_wrong;
    _Rb_tree_node_base* x = g_header._M_parent;
    while (x) {
        const CKey& k = static_cast<CNode*>(x)->_M_value_field.first;
        if (k == key) return static_cast<CNode*>(x);
        x = key < k ? x->_M_left : x->_M_right;
    }
    return static_cast<CNode*>(&g_header);
}
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_Rebalance_for_erase(_Rb_tree_node_base* node, _Rb_tree_node_base*& root,
    _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost)
{
    g_rebalance = ++g_order; g_out = node;
    if (&root != &g_header._M_parent || &leftmost != &g_header._M_left || &rightmost != &g_header._M_right) ++g_wrong;
    return node;
}
}
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_pointer = ++g_order; if ((const unsigned char*)this != (const unsigned char*)g_out + 0x18) ++g_wrong; }
extern "C" void __cdecl free(void* block)
{
    for (int i = 0; i < 3; ++i) if (block == g_node[i]) { g_free = ++g_order; if (block != g_out) ++g_wrong; }
}

static bool Kill(CKey uid, int node)                            // node -1: the hero is not in the map
{
    *(CKey*)(g_hero + 0x18) = uid;
    *(std::_Rb_tree_node_base**)(g_control + 0x10) = &g_header;
    *(unsigned long*)(g_control + 0x14) = 3;
    g_order = g_find = g_rebalance = g_pointer = g_free = g_wrong = 0; g_out = 0;
    ((CTCBoastingCrowdControl*)g_control)->OnKillCrowd(*(CThing*)g_hero);
    unsigned long count = *(unsigned long*)(g_control + 0x14);
    if (g_wrong || g_find != 1 || *(std::_Rb_tree_node_base**)(g_control + 0x10) != &g_header) return false;
    if (node < 0) return g_order == 1 && count == 3;
    return g_out == Node(node) && g_rebalance == 2 && g_pointer == 3 && g_free == 4 && g_order == 4 && count == 2;
}

int main()
{
    static const unsigned long high[3] = { 5, 1, 9 }, low[3] = { 1, 2, 3 };
    for (int i = 0; i < 3; ++i) {
        CKey k = Key(high[i], low[i]);
        memcpy(g_node[i] + 0x10, &k, sizeof(k));
        Node(i)->_M_parent = i ? (std::_Rb_tree_node_base*)Node(0) : &g_header;
    }
    Node(0)->_M_left = Node(1); Node(0)->_M_right = Node(2);
    g_header._M_parent = Node(0); g_header._M_left = Node(1); g_header._M_right = Node(2);
    int bad = 0;
    if (!Kill(Key(5, 1), 0)) bad |= 1;
    if (!Kill(Key(1, 2), 1)) bad |= 2;
    if (!Kill(Key(9, 3), 2)) bad |= 4;
    if (!Kill(Key(7, 0), -1) || !Kill(Key(0, 1), -1) || !Kill(Key(9, 1), -1)) bad |= 8;
    if (bad) { printf("00783240_TEST FAIL %d\n", bad); return 1; }
    printf("00783240_TEST PASS\n");
    return 0;
}
