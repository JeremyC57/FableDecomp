// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, ..>::_M_insert(x, y, v, w) -- STLport 4.6 _tree.c
// Leaf: ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@W4EGameAction@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004759AD, size-optimised unit.
// Identity: called by insert_unique 0x004758E3 of the map<CCharString, EGameAction> of CPersistContext::TransferMap 0x0047550F.
// Was the same function over the value type long.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("", on)                          // the comparison itself is a speed-optimised copy of 0x00411570
template <> inline long __fastcall CBasicString<char>::Compare(const char* a, const char* b)
{
    for (;;) {
        char ca = *a;
        if (ca == 0 && *b == 0)
            return 0;
        char cb = *b;
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
        ++a;
        ++b;
    }
}
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)
#include "engine/CCharStringLessExpanded.h"           // less<CCharString> as retail expands it here
enum EGameAction { EGameAction_Force32 = 0x7fffffff };
typedef std::pair<const CCharString, EGameAction> CActionEntry;
typedef std::_Rb_tree<CCharString, CActionEntry, std::_Select1st<CActionEntry>, std::less<CCharString>, std::allocator<CActionEntry> > CActionTree;
template <> CActionTree::_Link_type CActionTree::_M_create_node(const CActionEntry&);   // 0x0046ECE7
template CActionTree::iterator CActionTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const CActionEntry&, std::_Rb_tree_node_base*);
