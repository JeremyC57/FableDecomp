// Leaf: ?Increment_005d82bd@T@@QAEPAU1@XZ
// Name: Increment_005d82bd is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Increment) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree_iterator::operator++; later evidence replaces it.
//   The body is an instance of _Rb_tree_iterator<T>::operator++ (masked bytes equal to its named rows); T not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Steps this->p with std::_Rb_global<bool>::_M_increment 0x004292C0 (__cdecl: `pop ecx` after the call) and returns this.
// __fastcall this=ecx, no args.
#include "stlport/fable_map.h"
#pragma optimize("s", on)
struct T { std::_Rb_tree_node_base* p; T* Increment_005d82bd(); };
T* T::Increment_005d82bd() { this->p = std::_Rb_global<bool>::_M_increment(this->p); return this; }
