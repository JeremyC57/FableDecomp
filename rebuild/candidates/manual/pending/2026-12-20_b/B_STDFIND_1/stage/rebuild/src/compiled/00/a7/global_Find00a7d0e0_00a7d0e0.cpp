// std::__find<const CANavQuadTreeNode* const*, const CANavQuadTreeNode*>(first, last, value, random_access_iterator_tag) -- STLport 4.6 _algobase.c random-access
//   find: four-way unrolled scan, then a switch on the 0..3 remaining elements
// Leaf: ??$__find@PBQBVCANavQuadTreeNode@@PBV1@@std@@YIPBQBVCANavQuadTreeNode@@PBQBV1@0ABQBV1@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A7D0E0, 112 bytes, __fastcall (first in ecx, last in edx), `ret 8` (value, tag).
// Identity: STLport 4.6 _algobase.c __find (random_access_iterator_tag overload), spelt as its binders CNavNavigableLeafNode::IsNeighbourOf 0x00A76C30 / CNavSwitchableLeafNode::IsNeighbourOf 0x00A76C70 bind it (reloc_bindings);
//   each emits it as a pick-any COMDAT of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared stlport/fable_algorithm.h body (FABLE_RETAIL_STLP_FIND_NOINLINE_BODY + FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH),
//   explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to the binders' copies.
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CANavQuadTreeNode;
template const CANavQuadTreeNode* const* FABLE_FASTCALL std::__find<const CANavQuadTreeNode* const*, const CANavQuadTreeNode*>(const CANavQuadTreeNode* const*, const CANavQuadTreeNode* const*,
                                                                                  const CANavQuadTreeNode* const&, const std::random_access_iterator_tag&);
