// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, ..>::insert_unique(const value_type&) -- STLport 4.6 _tree.c
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@W4EGameAction@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004758E3, size-optimised unit.
// Identity: the map<CCharString, EGameAction> of CPersistContext::TransferMap 0x0047550F.
// Was the same function over the value type long.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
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
template std::pair<CActionTree::iterator, bool> CActionTree::insert_unique(const CActionEntry&);
