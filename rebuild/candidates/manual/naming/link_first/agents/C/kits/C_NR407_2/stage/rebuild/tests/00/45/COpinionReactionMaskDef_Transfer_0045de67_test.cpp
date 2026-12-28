// Behaviour test for 0x0045DE67 COpinionReactionMaskDef::Transfer(CPersistContext&), linked with the row object: it transfers ReactionEnabledDefault (+0x39) and
// then the map ReactionEnabled (+0x3C) through the context, and takes every entry of the map out whose reaction type is below 18. It steps on before it erases:
// the stub of erase 0x0045DEBA spoils the node, as the real one frees it.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#include "engine/CPersistContext.h"
#include "engine/COpinionReactionMaskDef.h"
#include <stdio.h>
#include <string.h>

typedef std::map<EOpinionReactionType, bool> CReactionMap;
typedef std::pair<EOpinionReactionType const, bool> CValue;
typedef std::_Rb_tree<EOpinionReactionType, CValue, std::_Select1st<CValue>, std::less<EOpinionReactionType>, std::allocator<CValue> > CTree;
typedef std::_Rb_tree_node<CValue> CNode;

static unsigned char g_def[sizeof(COpinionReactionMaskDef)], g_context[sizeof(CPersistContext)];
static unsigned char g_bytes[9][sizeof(CNode)];                 // the header node and 8 entries, in a chain to the right
static int g_steps = 0, g_flag = 0, g_map = 0, g_wrong = 0;
static long g_erased[16]; static int g_erasures = 0;
static CNode* Node(int i) { return reinterpret_cast<CNode*>(g_bytes[i]); }

template <> void CPersistContext::Transfer<bool>(bool& value) { g_flag = ++g_steps; if ((void*)this != g_context || (void*)&value != g_def + 0x39) ++g_wrong; }
template <> void CPersistContext::TransferMap<bool, EOpinionReactionType>(CReactionMap& value) { g_map = ++g_steps; if ((void*)this != g_context || (void*)&value != g_def + 0x3C) ++g_wrong; }
namespace std {
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_M_increment(_Rb_tree_node_base* node)
{
    if (node->_M_right == 0) { ++g_wrong; return Node(0); }     // a node that is gone
    return node->_M_right;
}
template <> void CTree::erase(CTree::iterator position)
{
    if ((void*)this != g_def + 0x3C || g_erasures == 16) { ++g_wrong; return; }
    g_erased[g_erasures++] = position->first;
    position._M_node->_M_right = 0;
}
}

static bool Run(const long* key, int n, int gone)               // the keys in order; the first `gone` of them are to go
{
    int i;
    for (i = 0; i <= n; ++i) {
        Node(i)->_M_right = Node(i == n ? 0 : i + 1); Node(i)->_M_left = 0; Node(i)->_M_parent = 0;
        if (i) memcpy(g_bytes[i] + 0x10, &key[i - 1], 4);
    }
    Node(0)->_M_left = Node(n ? 1 : 0);
    *(CNode**)(g_def + 0x3C) = Node(0);
    g_steps = g_flag = g_map = g_wrong = g_erasures = 0;
    reinterpret_cast<COpinionReactionMaskDef*>(g_def)->COpinionReactionMaskDef::Transfer(*reinterpret_cast<CPersistContext*>(g_context));
    if (g_wrong || g_flag != 1 || g_map != 2 || g_steps != 2 || g_erasures != gone) return false;
    for (i = 0; i < gone; ++i) if (g_erased[i] != key[i]) return false;
    return true;
}

std::_Rb_tree_node_base* (__cdecl* g_increment)(std::_Rb_tree_node_base*) = &std::_Rb_global<bool>::_M_increment;   // so that this object holds the stub

int main()
{
    static const long all[8] = { -1, 0, 3, 17, 18, 19, 57, 78 }, high[3] = { 18, 40, 78 }, low[2] = { 16, 17 };
    int bad = 0;
    if (!Run(all, 8, 4)) bad |= 1;
    if (!Run(high, 3, 0)) bad |= 2;
    if (!Run(low, 2, 2)) bad |= 4;
    if (!Run(0, 0, 0)) bad |= 8;
    if (bad) { printf("0045de67_TEST FAIL %d\n", bad); return 1; }
    printf("0045de67_TEST PASS\n");
    return 0;
}
