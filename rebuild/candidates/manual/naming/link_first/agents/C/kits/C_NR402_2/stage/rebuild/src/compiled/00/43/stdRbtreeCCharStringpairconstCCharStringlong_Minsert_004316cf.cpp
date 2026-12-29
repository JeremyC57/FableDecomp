// std::_Rb_tree<CCharString, pair<const CCharString, long>, ...>::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const value_type&, _Rb_tree_node_base*) -- link a new node for the value under y (left or right by the key order) and rebalance
// Leaf: ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@J@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004316CF, length 164 bytes, `ret 0x14` (__fastcall: hidden iterator result, x, y, v, w).
// Name: STLport 4.x `_Rb_tree::_M_insert(x, y, v, w)` of the map<CCharString, long> tree whose _M_create_node is the landed 0x00431773;
// called by that tree's insert_unique 0x00431606 (previous row, both exits). The catalog's "BinaryTree_InsertDigScriptNode" is a label.
// Callees: _M_create_node(const value_type&) @ 0x00431773 (landed, out of line), _Rb_global<bool>::_Rebalance(node, root&)
// @ 0x0042971D (landed, static __cdecl: two `pop ecx`), Compare(const char*, const char*) @ 0x00411570 (landed, __fastcall).
// Pragmas: #pragma optimize("s", on) -- `pop ecx ; pop ecx` after _Rebalance; VC7.1 gives the leaf its frame pointer by itself.
// Model: stlport/fable_map.h over fable_string.h (was a row-local STLport / CCharString model).
// Inline-budget: __forceinline CBasicString<char>::operator<, less<CCharString>::operator() and FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS -- retail expands the
//   key compare down to the call of Compare 0x00411570 (0x004316CF, 164 bytes); with plain inline at one of the three places the row has 156, 149 or 146 bytes.
// Shape: STLport verbatim -- `if (y == header || (w == 0 && (x != 0 || key_compare(KeyOfValue()(v), key(y)))))` left else right;
// VC7.1 tail-merges the left arm's `_M_rightmost() = z` into the right arm's identical store (`jmp 0x00431724`) and schedules the
// two zero stores of z's children before the parent store. The key compare is less<CCharString> -> CCharString::operator<,
// inlined: same data block -> false, null left -> true, null right -> false, else Compare(chars, chars) < 0 (`setl al`).
// Layout: STLport _Rb_tree_node (color +0, parent +4, left +8, right +0xc, value +0x10); tree {header +0, node count +4};
// CCharString is one CCharStringData* whose block starts with the C string (the landed 0x0099E900 model).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_CHAR_COMPARE_MINIMAP_PASS26   // Compare as the speed body of its home 0x00411570; ends with optimize("s", on)
#include "fable_string.h"
// CBasicString<char>::operator< (Ego_r.pdb ??M?$CBasicString@D@@QBE_NABV0@@Z, home 0x00429950) is Compare(..) < 0; retail expands it here down to the call of Compare 0x00411570.
#pragma optimize("", on)   // the speed form of its home
template<> FABLE_FORCEINLINE bool CBasicString<char>::operator<(const CBasicString<char>& other) const { return Compare(PData, other.PData) < 0; }
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#pragma optimize("s", on)
#include "stlport/fable_map.h"
namespace std { template<> FABLE_FORCEINLINE bool less<CCharString>::operator()(const CCharString& __x, const CCharString& __y) const { return __x < __y; } }   // the size file expands it
typedef std::pair<const CCharString, long> TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
namespace std { template<> _Rb_tree_node<TValue>* TTree::_M_create_node(const TValue&); }   // 0x00431773 has its own row
template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TValue&, std::_Rb_tree_node_base*);
