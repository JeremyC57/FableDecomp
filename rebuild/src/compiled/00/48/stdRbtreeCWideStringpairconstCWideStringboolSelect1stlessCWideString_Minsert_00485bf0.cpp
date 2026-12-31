// std::_Rb_tree<CWideString, pair<const CWideString, bool>, _Select1st, less<CWideString> >::_M_insert(iterator* result, _Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- link a new node for v left or right of y, fix root/leftmost/rightmost, rebalance, count, return the iterator
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485BF0, 160 bytes (+ int3 padding), `ret 14h`.
// Callers: insert_unique(const value_type&) @ 0x00485E5C (both of its insert paths), the map<CWideString, bool>
// signature caches (CTCInGameMenu / NUISystem::CFrontEndManager::Signatures).
// Callees: CWideString::operator< @ 0x0099AF70, _M_create_node(const value_type&) @ 0x00485A46 (out of line in this TU),
// _Rb_global<bool>::_Rebalance @ 0x0042971D (__cdecl (node, root&)).
// Shape: STLport 4.x `_M_insert` (same source as the CHeroLogBook instantiation 0x0047C500) in a size TU with a frame
// pointer: the node stays out of line, `__w`/`__x` are tested in their argument slots, the zero links are `and
// [esi+8],0` and the root/rightmost stores are tail-merged; the count is `inc dword ptr [edi+4]`.
// Label correction: catalog "CMemoryAllocatorVariableSize_InsertNode" is propagated; the key compare is CWideString's.
// Leaf: ?_M_insert@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCWideString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCWideString@@_N@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCWideString@@_N@2@0@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_RELATIONAL_PASS32   // CWideString::operator< 0x0099AF70
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::pair<const CWideString, bool> CSignature;
typedef std::_Rb_tree<CWideString, CSignature, std::_Select1st<CSignature>, std::less<CWideString>, std::allocator<CSignature> > CSignatureTree;
#pragma optimize("y", off)
template CSignatureTree::iterator CSignatureTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const CSignature&, std::_Rb_tree_node_base*);
#pragma optimize("y", on)
