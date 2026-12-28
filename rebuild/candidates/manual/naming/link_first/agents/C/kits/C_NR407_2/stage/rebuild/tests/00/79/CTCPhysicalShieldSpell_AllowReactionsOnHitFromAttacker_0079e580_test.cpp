// Behaviour test for 0x0079E580 CTCPhysicalShieldSpell::AllowReactionsOnHitFromAttacker(CThing*, bool), linked with the row object: `true` puts the thing into the
// tree of AllowReactionAttackers (+0x48) when it is not there yet, `false` looks it up with the tree's find 0x0079F210 and takes the node out when it is there:
// _Rebalance_for_erase 0x0042A34E, free, count. The three functions that the row only calls (_M_insert, find, _Rebalance_for_erase) are stubs over a real tree.
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicalShieldSpell.h"
#include <stdio.h>
#include <string.h>

typedef std::_Rb_tree<CThing*, CThing*, std::_Identity<CThing*>, std::less<CThing*>, std::allocator<CThing*> > CThingTree;
typedef std::_Rb_tree_node<CThing*> CNode;

static unsigned char g_spell[sizeof(CTCPhysicalShieldSpell)];
static CNode g_header, g_node[8];
static int g_nodes = 0, g_order = 0, g_insert = 0, g_find = 0, g_rebalance = 0, g_free = 0, g_wrong = 0;
static std::_Rb_tree_node_base* g_out = 0;
static CThing* Thing(unsigned long address) { return reinterpret_cast<CThing*>(address); }
static CThing* Key(std::_Rb_tree_node_base* n) { return static_cast<CNode*>(n)->_M_value_field; }

namespace std {
// links a new leaf below y; the balance work is not needed here
template <> CThingTree::iterator CThingTree::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, CThing* const& value, _Rb_tree_node_base* w)
{
    g_insert = ++g_order;
    if ((void*)this != g_spell + 0x48 || g_nodes == 8) { ++g_wrong; return CThingTree::iterator(&g_header); }
    CNode* n = &g_node[g_nodes++];
    n->_M_value_field = value; n->_M_parent = y; n->_M_left = n->_M_right = 0;
    if (y == &g_header || x != 0 || value < Key(y)) { y->_M_left = n; if (y == &g_header) { y->_M_parent = n; y->_M_right = n; } else if (y == g_header._M_left) g_header._M_left = n; }
    else { y->_M_right = n; if (y == g_header._M_right) g_header._M_right = n; }
    ++*(unsigned long*)(g_spell + 0x4C);
    return CThingTree::iterator(n);
}
template <> template <> CThingTree::const_iterator CThingTree::find<CThing*>(CThing* const& key) const
{
    g_find = ++g_order;
    if ((void*)this != g_spell + 0x48) { ++g_wrong; return CThingTree::const_iterator(&g_header); }
    _Rb_tree_node_base* x = g_header._M_parent;
    while (x && Key(x) != key) x = key < Key(x) ? x->_M_left : x->_M_right;
    return CThingTree::const_iterator(x ? static_cast<CNode*>(x) : &g_header);
}
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_Rebalance_for_erase(_Rb_tree_node_base* node, _Rb_tree_node_base*& root,
    _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost)
{
    g_rebalance = ++g_order; g_out = node;
    if (&root != &g_header._M_parent || &leftmost != &g_header._M_left || &rightmost != &g_header._M_right) ++g_wrong;
    return node;
}
}
extern "C" void __cdecl free(void* block)
{
    if (block >= g_node && block < g_node + 8) { g_free = ++g_order; if (block != g_out) ++g_wrong; }
}

static unsigned long Set(unsigned long address, bool allow)     // answers the count afterwards
{
    g_order = g_insert = g_find = g_rebalance = g_free = g_wrong = 0; g_out = 0;
    reinterpret_cast<CTCPhysicalShieldSpell*>(g_spell)->AllowReactionsOnHitFromAttacker(Thing(address), allow);
    return *(unsigned long*)(g_spell + 0x4C);
}

int main()
{
    int bad = 0, i;
    memset(g_spell, 0xCC, sizeof(g_spell));
    g_header._M_color = false; g_header._M_parent = 0; g_header._M_left = g_header._M_right = &g_header;
    *(CNode**)(g_spell + 0x48) = &g_header; *(unsigned long*)(g_spell + 0x4C) = 0;
    static const unsigned long in[5] = { 0x5000, 0x2000, 0x90000000, 0x3000, 0x1000 };
    for (i = 0; i < 5; ++i) if (Set(in[i], true) != (unsigned long)i + 1 || g_insert != 1 || g_order != 1 || g_wrong || Key(&g_node[i]) != Thing(in[i])) bad |= 1;
    for (i = 0; i < 5; ++i) if (Set(in[i], true) != 5 || g_order != 0) bad |= 2;                                   // all there already
    if (Set(0x4000, false) != 5 || g_find != 1 || g_order != 1 || g_wrong) bad |= 4;                               // not there: nothing goes
    if (Set(0x3000, false) != 4 || g_out != &g_node[3] || g_find != 1 || g_rebalance != 2 || g_free != 3 || g_order != 3 || g_wrong) bad |= 8;
    if (Set(0x90000000, false) != 3 || g_out != &g_node[2] || g_free != 3 || g_order != 3 || g_wrong) bad |= 16;
    if (*(CNode**)(g_spell + 0x48) != &g_header) bad |= 32;
    for (i = 0; i < 0x48; ++i) if (g_spell[i] != 0xCC) bad |= 64;
    if (bad) { printf("0079e580_TEST FAIL %d\n", bad); return 1; }
    printf("0079e580_TEST PASS\n");
    return 0;
}
