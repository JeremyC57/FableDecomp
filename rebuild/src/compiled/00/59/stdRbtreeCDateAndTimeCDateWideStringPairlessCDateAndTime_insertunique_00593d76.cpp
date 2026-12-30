// std::_Rb_tree<CDateAndTime, CDateWideStringPair, less<CDateAndTime>>::insert_unique(const value_type& v) -- insert a (date, wide string) entry unless the date is already present; returns (position, inserted)
// Leaf: ?insert_unique@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCDateAndTime@@VCWideString@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593D76, 146 bytes, `ret 8` (thiscall; the pair<iterator, bool> result through
// the hidden pointer at [ebp+8], then v).
// Tree: map<CDateAndTime, CWideString> (Ego_r.pdb / FableWin.pdb `??A?$map@VCDateAndTime@@VCWideString@@...`), key at
// node + 0x10. Callees: CDateAndTime::operator< const @ 0x009E9B80 (the inline less<CDateAndTime>), _M_insert(x, y, v,
// w = 0) @ 0x00593CE4 (this chunk), the STLport `_Rb_global<bool>::_M_decrement` @ 0x004294E2 (`__cdecl`; the
// iterator's `--`).
// Label: the catalog "BinarySearchTree_FindOrInsert_DateAndTime" is descriptive: the body is STLport 4.x
// `_Rb_tree::insert_unique(const value_type&)` verbatim, with the `_M_insert(/* __x*/ __y, __y, __v)` call of the
// begin() arm (`push edi ; push v ; push esi ; push esi`: the zero x doubles as the default w).
// Shape: this in ebx, y in esi, x in edi, the comparison flag in al (`mov al,1` before the walk); the iterator `j`
// lives in [ebp-4]; the `_M_insert` result temporary reuses the dead `v` slot ([ebp+0Ch]).
// Frame-pointer size TU: `optimize("y", off)` + `optimize("s", on)`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
typedef std::pair<const CDateAndTime, CWideString> TValue;
typedef std::_Rb_tree<CDateAndTime, TValue, std::_Select1st<TValue>, std::less<CDateAndTime>, std::allocator<TValue> > TTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#pragma optimize("y", off)
extern template std::_Rb_tree_node_base* std::_Rb_global<bool>::_M_decrement(std::_Rb_tree_node_base*);
extern template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TValue&, std::_Rb_tree_node_base*);   // 0x00593CE4
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TValue&);
