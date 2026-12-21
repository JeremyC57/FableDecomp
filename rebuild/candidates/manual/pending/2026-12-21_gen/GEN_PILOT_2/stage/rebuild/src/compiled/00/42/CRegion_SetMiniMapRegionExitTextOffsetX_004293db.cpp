#pragma optimize("s",on)
// Leaf: ?Increment_004293db@T@@QAEPAU1@XZ
// Name: Increment_004293db is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Increment) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree_iterator::operator++; later evidence replaces it.
//   The body is an instance of _Rb_tree_iterator<T>::operator++ (masked bytes equal to its named rows); T not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Rewrites this->p through a cdecl helper (cleaned with `pop ecx`) and returns this.
// __fastcall this=ecx, no args.
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _Helper.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"
struct T { void* p; T* Increment_004293db(); };
T* T::Increment_004293db() { this->p = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)this->p); return this; }