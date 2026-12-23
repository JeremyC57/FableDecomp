// std::_Rb_tree<long, long, _Identity<long>, less<long>, allocator<long> >::_M_find(const long& k) const -- STLport set<long> lookup: lower-bound walk from the root, then the header (end) unless the found node's key equals k; returns the node pointer
// Leaf: ??$_M_find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@ABEPAU?$_Rb_tree_node@J@1@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00614A10, 56 bytes (+8 int3), `ret 4` (thiscall: the key reference).
// Callers: CTCVillage code at 0x0065914B (call 0x00659156) and CTCVillage::ReportCrime 0x0065CB6B (call 0x0065CDFD,
//   which compares the result with the header word: `PlayersCrimes.find(crime) == PlayersCrimes.end()`), both on the
//   tree at CTCVillage+0x64. The PDB orders PlayersCrimes (set<long>) after fifteen lists from +0x28; with STLport's
//   4-byte lists that is +0x28 + 15*4 = +0x64.
// Label correction: the catalog `RBTree_FindByKey` is behavioural; the body is STLport 4.5
//   `_M_find(k)` (the out-of-line worker behind `iterator find(k) { return iterator(_M_find(k)); }`, which is why the
//   result is a node pointer in eax rather than an iterator returned through a hidden pointer).
// Layout: STLport _Rb_tree: _M_header._M_data (the heap header node) +0, _M_node_count +4; node: _M_color +0,
//   _M_parent +4, _M_left +8, _M_right +0xC, _M_value_field (long, compared signed: `jl`) +0x10.
// Shape: speed TU (no pragma): the header in eax, the walk cursor in ecx, the candidate in edx, k read once into esi for
//   the loop and re-read for the final `k < key(y)` test.
#define FABLE_RETAIL_STLP_SET
#include "stlport/fable_map.h"
template std::_Rb_tree_node<long>* std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::_M_find<long>(const long&) const;
