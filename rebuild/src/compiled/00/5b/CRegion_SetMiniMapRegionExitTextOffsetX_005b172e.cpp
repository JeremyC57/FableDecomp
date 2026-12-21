#pragma optimize("s",on)
// Leaf: ?Increment_005b172e@T@@QAEPAU1@XZ
// Name: Increment_005b172e is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Increment) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree_iterator::operator++; later evidence replaces it.
//   The body is an instance of _Rb_tree_iterator<T>::operator++ (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 005b16ff agree_std _Rb_tree_iterator<struct std::pair<long const, long>, struct std::_.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Rewrites this->p through a cdecl helper (cleaned with `pop ecx`) and returns this.
// __fastcall this=ecx, no args.
struct T { void* p; T* Increment_005b172e(); };
extern "C" void* __cdecl Helper(void* p);
T* T::Increment_005b172e() { this->p = Helper(this->p); return this; }