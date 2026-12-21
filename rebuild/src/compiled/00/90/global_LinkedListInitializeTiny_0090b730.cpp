#include <stdlib.h>
// Leaf: ?Construct_0090b730@@YIPAPAXPAPAXPAX1@Z
// Name: Construct_0090b730 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Construct) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 0090b7d0 agree_pdb list<struct LHNetworkLib::DatagrammPacket *, class std::allocator<s.
struct ListSentinel_0090b730 { ListSentinel_0090b730* next; ListSentinel_0090b730* previous; unsigned long reserved; };
void** __fastcall Construct_0090b730(void** owner, void* unusedRegister, void* unusedStack) { (void)unusedRegister; (void)unusedStack; *owner = 0; ListSentinel_0090b730* node = (ListSentinel_0090b730*)malloc(0x0c); node->next = node; node->previous = node; *owner = node; return owner; }