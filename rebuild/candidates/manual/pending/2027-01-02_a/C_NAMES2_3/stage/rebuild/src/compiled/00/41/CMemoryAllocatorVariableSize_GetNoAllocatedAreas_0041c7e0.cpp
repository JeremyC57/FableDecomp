// std::_Rb_tree_node_base::_S_minimum(_Rb_tree_node_base*) -- STLport stl/_tree.h: the leftmost node of a subtree
// Leaf: ?_S_minimum@_Rb_tree_node_base@std@@SAPAU12@PAU12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C7E0, 26 bytes, cdecl.
// Callers: 0x00429366 (by `jmp`), 0x0042A424, 0x0042CEBE, 0x0053CBE9, all in tree functions.
// Name: descriptive (no PDB has STLport); the landed callers bind it. The body is in the class, in stlport/fable_map.h, so the function is pick-any.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_SMINIMUM
#include "stlport/fable_map.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the function; internal to this unit, never called.
std::_Rb_tree_node_base* FindMinimum(std::_Rb_tree_node_base* node) { return std::_Rb_tree_node_base::_S_minimum(node); }
std::_Rb_tree_node_base* (*const FindMinimumUse)(std::_Rb_tree_node_base*) = &FindMinimum;
}
