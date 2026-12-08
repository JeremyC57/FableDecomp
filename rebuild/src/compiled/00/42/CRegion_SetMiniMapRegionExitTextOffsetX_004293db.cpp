#pragma optimize("s",on)
// Leaf: ?Fixup@T@@QAEPAU1@XZ
// Rewrites this->p through a cdecl helper (cleaned with `pop ecx`) and returns this.
// __fastcall this=ecx, no args.
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _Helper.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"
struct T { void* p; T* Fixup(); };
T* T::Fixup() { this->p = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)this->p); return this; }