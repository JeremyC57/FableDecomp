// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, ..>::_M_find(const CCharString&) const -- STLport 4.6 _tree.h
// Leaf: ?_M_find@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00475861, size-optimised unit.
// Identity: the map<CCharString, EGameAction> of CPersistContext::TransferMap 0x0047550F, which calls it through find and erase.
// Was the same function over the value type long.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CUTSCENE_SOUND_KEY_LOOKUP_PASS32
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
namespace std {
template <class K, class V, class KeyOfValue, class Compare, class A>
_Rb_tree_node<V>* _Rb_tree<K, V, KeyOfValue, Compare, A>::_M_find(const K& key) const
{
    _Link_type y = this->_M_header._M_data;
    _Link_type x = _M_root();
    while (x != 0)
        if (!_M_key_compare(_S_key(x), key))
            y = x, x = _S_left(x);
        else
            x = _S_right(x);
    if (y == this->_M_header._M_data || _M_key_compare(key, _S_key(y)))
        y = this->_M_header._M_data;
    return y;
}
}
template std::_Rb_tree_node<CActionEntry>* CActionTree::_M_find(const CCharString&) const;
