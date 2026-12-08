// std::_Rb_global<bool>::_M_increment(_Rb_tree_node_base* node) -- STLport 4.6 in-order successor of a red-black tree node: the leftmost node of its right subtree, else the first ancestor it is a left descendant of (the header's rightmost guard: node->_M_right != parent)
// Leaf: ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004292C0, 44 bytes, static cdecl `ret`, /Os (the size-built library owner; landed
//   rebuild/include/stlport/fable_map.h notes "The same library specialization is selected from a size-built compiland at 004292C0").
// Identity: the table binds this spelling here (rebuild/oracles/reloc_bindings.tsv, witness 0x00595222 NUISystem::CFrontEndManager::Draw,
//   whose iterator ++ calls 0x004292C0 as the static _Rb_global<bool>::_M_increment); the body is STLport 4.6.2 _tree.c _M_increment,
//   instruction for instruction (right +0x0C, left +0x08, parent +0x04 of _Rb_tree_node_base).
// Name: STLport 4.6.2 `_Rb_global<bool>::_M_increment` (`_tree.c`), in no PDB name set (std:: names are not carved): descriptive_names
//   line. Was the made-up free ?CMemoryAllocatorVariableSize_GetNoAllocatedAreas@@YAKPAUNode@@@Z (DEF50 NAME_FIXES, PRIORITY def51).
// Model: the shared stlport/fable_map.h _Rb_global (its default in-class STLport body), the one member explicitly instantiated; /Os.
#pragma optimize("s", on)
#include "stlport/fable_map.h"
template std::_Rb_tree_node_base* __cdecl std::_Rb_global<bool>::_M_increment(std::_Rb_tree_node_base*);
