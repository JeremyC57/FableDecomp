#pragma optimize("s",on)
// Leaf: ?M@S@@QAEPAU1@XZ
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _sub.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"
struct S { void* f0; S* M(); };
S* S::M(){ this->f0 = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)this->f0); return this; }