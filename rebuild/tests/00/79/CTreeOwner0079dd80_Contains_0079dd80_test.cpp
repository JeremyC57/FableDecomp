// Behaviour test for 0x0079DD80 CTCPhysicalShieldSpell::GetAllowReactionsOnHit(CThing*), linked with the row object: it looks the thing up once in the tree of
// AllowReactionAttackers (+0x48) through the tree's find 0x0079F210 (a stub here, which searches a real tree and records what it was given) and answers
// whether the node found is not the header node.
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#define FABLE_RETAIL_STLP_MAP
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

static int g_calls = 0;
static const void* g_tree = 0;
static CThing* g_key = 0;
static unsigned char g_spell[sizeof(CTCPhysicalShieldSpell)];

namespace std {
template <> template <> CThingTree::const_iterator CThingTree::find<CThing*>(CThing* const& key) const
{
    ++g_calls; g_tree = this; g_key = key;
    if (g_tree != g_spell + 0x48) return CThingTree::const_iterator((CNode*)0);
    CNode* header = *reinterpret_cast<CNode* const*>(this);
    _Rb_tree_node_base* y = header;
    _Rb_tree_node_base* x = header->_M_parent;
    while (x) {
        if (static_cast<CNode*>(x)->_M_value_field < key) x = x->_M_right;
        else { y = x; x = x->_M_left; }
    }
    if (y == header || key < static_cast<CNode*>(y)->_M_value_field) y = header;
    return CThingTree::const_iterator(static_cast<CNode*>(y));
}
}

static CThing* Thing(unsigned long address) { return reinterpret_cast<CThing*>(address); }
static bool Ask(unsigned long address, bool want)
{
    g_calls = 0; g_tree = 0; g_key = 0;
    bool got = reinterpret_cast<CTCPhysicalShieldSpell*>(g_spell)->GetAllowReactionsOnHit(Thing(address));
    return got == want && g_calls == 1 && g_tree == g_spell + 0x48 && g_key == Thing(address);
}

int main()
{
    static CNode header, a, b, c;
    memset(g_spell, 0xCC, sizeof(g_spell));
    a._M_value_field = Thing(0x2000); a._M_parent = &header; a._M_left = &b; a._M_right = &c;
    b._M_value_field = Thing(0x1000); b._M_parent = &a;
    c._M_value_field = Thing(0x90000000); c._M_parent = &a;
    header._M_parent = &a; header._M_left = &b; header._M_right = &c;
    *reinterpret_cast<CNode**>(g_spell + 0x48) = &header;
    bool ok = Ask(0x2000, true) && Ask(0x1000, true) && Ask(0x90000000, true) && Ask(0x1800, false) && Ask(0, false) && Ask(0x90000004, false);
    header._M_parent = 0; header._M_left = header._M_right = &header;      // an empty set
    ok = ok && Ask(0x2000, false);
    printf(ok ? "0079dd80_TEST PASS\n" : "0079dd80_TEST FAIL\n");
    return ok ? 0 : 1;
}
