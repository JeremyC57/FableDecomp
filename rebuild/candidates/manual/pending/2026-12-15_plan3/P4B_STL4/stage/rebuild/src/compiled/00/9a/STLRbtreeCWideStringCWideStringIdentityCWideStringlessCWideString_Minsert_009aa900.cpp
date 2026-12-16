// std::_Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString> >::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const CWideString& v, _Rb_tree_node_base* w) -- set<CWideString> node insert: create a node for v, link it left or right of y, fix root/leftmost/rightmost, rebalance, count, return the iterator
// Leaf: ?_M_insert@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@AAE?AU?$_Rb_tree_iterator@VCWideString@@U?$_Nonconst_traits@VCWideString@@@std@@@2@PAU_Rb_tree_node_base@2@0ABVCWideString@@0@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_MAP, FABLE_RETAIL_STLP_SET); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
//   Was ?_M_insert@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@@std@@AAE?AU?$_Rb_tree_iterator@VCWideString@@@2@PAU_Rb_tree_node_base@2@0ABVCWideString@@0@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AA900, 187 bytes, thiscall `ret 14h` (the hidden iterator result pointer first).
// Catalog name "BinaryTree_InsertNode" (descriptive). Caller: insert_unique @ 0x009AAF1E (0x009AAEB0, this chunk).
// Callees: CWideString::operator< @ 0x0099AF70, malloc @ 0x00BFEA0E + CWideString(const CWideString&) @ 0x0099B720
// (_M_create_node inlined: allocate(1) = malloc(0x14), placement copy with VC7.1's null check), _Rb_global<bool>::
// _Rebalance @ 0x0042971D (__cdecl (node, root&)).
// Shape: STLport 4.6 `_M_insert` verbatim in an /O2 TU (the landed 0x00485BF0 is the same source in a size TU): VC7.1
// lays the right-insert arm first and the left-insert arm (the `y == header` target) second.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#include <new>
#include "stlport/fable_map.h"
class CWideString {
public:
    void* PStringData;                                      // +0x00
    CWideString(const CWideString& other);                  // 0x0099B720
    bool operator<(const CWideString& other) const;         // 0x0099AF70
};
namespace std {
template _Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::iterator _Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const CWideString&, _Rb_tree_node_base*);
}
