// _Rb_tree::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const unsigned __int64& v, _Rb_tree_node_base* w) -- STLport set<unsigned __int64> node insert: create the node under y (left or right by the hint and key order), keep leftmost/rightmost, rebalance, count it
// Leaf: ?_M_insert@?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@AAE?AU?$_Rb_tree_iterator@_KU?$_Nonconst_traits@_K@std@@@2@PAU_Rb_tree_node_base@2@0AB_K0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082F150, 203 bytes (+5 int3), thiscall `ret 14h` (the iterator through the hidden
//   pointer, then x, y, v, w).
// Identity: the 0x18-byte node with an unsigned __int64 value at +0x10 is the set<unsigned __int64> of
//   CScriptedMapBrush::ThingsToDelete / ThingsToAdd (their trees malloc 0x18 headers, 0x0082E600). The catalog label
//   "CMemoryAllocatorVariableSize_InsertNode" is propagated.
// Callees: malloc 0x00BFEA0E (_M_create_node), _Rb_global<bool>::_Rebalance(z, root&) 0x0042971D (__cdecl).
// Shape: STLport 4.x `_M_insert` verbatim (left when y is the header, or no hint w and either x or v < key(y); the
//   u64 compare high dword first), the node copy a null-tested placement of the two key dwords; explicit
//   instantiation.
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?_M_insert@?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@AAE?AU?$_Rb_tree_iterator@_K@2@PAU_Rb_tree_node_base@2@0AB_K0@Z.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<unsigned __int64, unsigned __int64, _Identity<unsigned __int64>, less<unsigned __int64>, allocator<unsigned __int64> >::iterator _Rb_tree<unsigned __int64, unsigned __int64, _Identity<unsigned __int64>, less<unsigned __int64>, allocator<unsigned __int64> >::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, unsigned __int64 const&, _Rb_tree_node_base*);
}
