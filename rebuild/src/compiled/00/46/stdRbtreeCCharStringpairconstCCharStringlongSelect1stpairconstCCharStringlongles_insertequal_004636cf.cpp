// std::_Rb_tree<CCharString, pair<const CCharString, long>, _Select1st<pair<const CCharString, long> >, less<CCharString> >::insert_equal(const value_type& v) -- STLport multimap insert: walk from the root to a leaf by key (equal keys go right), then link the new node there
// Leaf: ?insert_equal@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABU?$pair@$$CBVCCharString@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004636CF, 99 bytes, `ret 8` (the hidden iterator return slot + the value); y-off + size TU
//         (frame pointer, `this` spilled to [ebp-4], `leave`).
// Callees: _Rb_tree::_M_insert(_Base_ptr x, _Base_ptr y, const value_type& v, _Base_ptr w = 0) @ 0x004316CF (catalogued as the
//          behavioural BinaryTree_InsertDigScriptNode; it returns the iterator through the hidden slot), the CBasicString compare
//          Compare(const char*, const char*) @ 0x00411570 (__fastcall, landed) inside the inline CCharString::operator<.
// Identity: both callers, 0x004634DB and 0x004637F7 (the CStringParser module around the landed 0x0046381B copy constructor),
//   build a pair {CCharString (copy ctor 0x0099EC30), long} on the stack, pass it here and destroy the string after: the value
//   is pair<const CCharString, long> and the walk is insert_equal's (no predecessor check), so the container is a
//   multimap<CCharString, long>. The catalog label BinarySearchTree_FindOrInsert is behavioural.
// Layout: STLport tree {_M_header (node*), _M_node_count, _M_key_compare}; node {color, parent +4, left +8, right +0xc,
//   value +0x10}; CCharString {CCharStringData* PStringData}, data block {const char* Chars, Length} (the landed 0x0099E900).
// Shape: STLport 4.x insert_equal verbatim; less<CCharString> -> CCharString::operator< inline: same block -> false, own block
//   null -> true, other null -> false, else Compare(...) < 0 (`setl` then the bool re-tested; the equality test is written
//   other-first for `cmp eax(node key),ebx`); `_M_insert(x, y, v)` pushes the default w = 0. Compare's body (the landed
//   0x00411570) must be visible in the TU: VC7.1 then knows the call only reads memory and hoists the value key's data
//   pointer into ebx for the whole walk (saved inside the `x != 0` guard); with a bare declaration it is re-read per node.
// Inline-budget: __forceinline CBasicString<char>::operator<, less<CCharString>::operator() and FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS -- the size-built
//   row keeps them out of line, retail expands them (0x004636CF, 99 bytes); with plain inline at one of the three places the row has 93, 74 or 71 bytes.
// Callee copies: Compare 0x00411570 and CBasicString<char>::operator< 0x00429950 are speed code; both stand under the command-line mode, the leaf under
//   optimize("s", on). No optimize("y", off): VC7.1 gives the leaf its ebp frame by itself (same bytes).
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
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#pragma optimize("s", on)
#include "stlport/fable_map.h"
namespace std { template<> FABLE_FORCEINLINE bool less<CCharString>::operator()(const CCharString& __x, const CCharString& __y) const { return __x < __y; } }   // the size file expands it
typedef std::pair<const CCharString, long> CNameCountPair;
template std::_Rb_tree<CCharString, CNameCountPair, std::_Select1st<CNameCountPair>, std::less<CCharString>, std::allocator<CNameCountPair> >::iterator
    std::_Rb_tree<CCharString, CNameCountPair, std::_Select1st<CNameCountPair>, std::less<CCharString>, std::allocator<CNameCountPair> >::insert_equal(const CNameCountPair&);
