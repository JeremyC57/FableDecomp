#include <stdlib.h>
// Leaf: ?Construct_00711f00@@YIPAPAXPAPAXPAX1@Z
// Name: Construct_00711f00 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Construct) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00711d70 agree_pdb list<class CAnimSet, class std::allocator<class CAnimSet>>.
struct ListSentinel_00711f00 { ListSentinel_00711f00* next; ListSentinel_00711f00* previous; unsigned long reserved; };
void** __fastcall Construct_00711f00(void** owner, void* unusedRegister, void* unusedStack) { (void)unusedRegister; (void)unusedStack; *owner = 0; ListSentinel_00711f00* node = (ListSentinel_00711f00*)malloc(0x0c); node->next = node; node->previous = node; *owner = node; return owner; }