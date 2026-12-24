// Leaf: ?Increment_005925ca@S@@QAEPAU1@XZ
// Name: Increment_005925ca is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Increment) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree_iterator::operator++; later evidence replaces it.
//   The body is an instance of _Rb_tree_iterator<T>::operator++ (masked bytes equal to its named rows); T not determinable.
//   The class token S is a pre-existing stand-in, kept because renaming it would move other symbols.
#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "stlport/fable_map.h"
#pragma optimize("s", on)
struct S { std::_Rb_tree_node_base* f0; S* Increment_005925ca(); };
S* S::Increment_005925ca(){ this->f0 = std::_Rb_global<bool>::_M_increment(this->f0); return this; }
