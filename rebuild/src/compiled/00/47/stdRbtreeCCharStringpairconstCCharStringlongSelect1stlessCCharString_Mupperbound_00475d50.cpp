// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, ..>::_M_upper_bound(const CCharString&) const -- STLport 4.6 _tree.h
// Leaf: ?_M_upper_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00475D50, 73 bytes, size-optimised unit.
// Identity: map<CCharString, EGameAction>; its only caller is equal_range 0x00475CDD of the map CPersistContext::TransferMap 0x0047550F loads.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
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
#include "engine/EGameAction.h"
typedef std::pair<const CCharString, EGameAction> CBoundEntry;
typedef std::_Rb_tree<CCharString, CBoundEntry, std::_Select1st<CBoundEntry>, std::less<CCharString>, std::allocator<CBoundEntry> > CBoundTree;
template std::_Rb_tree_node<CBoundEntry>* CBoundTree::_M_upper_bound(const CCharString&) const;
