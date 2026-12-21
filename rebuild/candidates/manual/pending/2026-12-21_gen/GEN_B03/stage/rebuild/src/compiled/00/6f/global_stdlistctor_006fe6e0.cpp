#include <stdlib.h>
// Leaf: ?Construct_006fe6e0@@YIPAPAXPAPAXPAX1@Z
// Name: Construct_006fe6e0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Construct) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 006fe7c0 agree_pdb list<class CThingGameObject *, class std::allocator<class CThingGam.
struct ListSentinel_006fe6e0 { ListSentinel_006fe6e0* next; ListSentinel_006fe6e0* previous; unsigned long reserved; };
void** __fastcall Construct_006fe6e0(void** owner, void* unusedRegister, void* unusedStack) { (void)unusedRegister; (void)unusedStack; *owner = 0; ListSentinel_006fe6e0* node = (ListSentinel_006fe6e0*)malloc(0x0c); node->next = node; node->previous = node; *owner = node; return owner; }