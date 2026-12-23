// std::_Rb_tree<CCharString, pair<const CCharString, long>, ..>::_M_lower_bound(const CCharString&) const -- STLport 4.6 _tree.h
// Leaf: ?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047547D, 73 bytes, size-optimised unit.
// Identity: map<CCharString, long>; its callers are equal_range 0x00475453 and the inlined lower bound in 0x00519230; 0x00514670 / 0x005159E0 hold further call sites.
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
typedef std::pair<const CCharString, long> CBoundEntry;
typedef std::_Rb_tree<CCharString, CBoundEntry, std::_Select1st<CBoundEntry>, std::less<CCharString>, std::allocator<CBoundEntry> > CBoundTree;
template std::_Rb_tree_node<CBoundEntry>* CBoundTree::_M_lower_bound(const CCharString&) const;
