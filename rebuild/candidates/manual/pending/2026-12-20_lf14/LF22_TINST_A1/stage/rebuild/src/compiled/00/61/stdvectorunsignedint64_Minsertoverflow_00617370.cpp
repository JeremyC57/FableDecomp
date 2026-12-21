// protected: void __thiscall std::vector<unsigned __int64, class std::allocator<unsigned __int64>>::_M_insert_overflow(unsigned __int64 *, unsigned __int64 const &, struct std::__true_type const &, unsi
// Leaf: ?_M_insert_overflow@?$vector@_KV?$allocator@_K@std@@@std@@IAEXPA_KAB_KABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00617370; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00A78E20 (CNavQuadTree::IsAreaClear) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?_M_insert_overflow@?$vector@_KU?$allocator@_K@std@@@std@@QAEXPA_KAB_KABU__true_type@2@I_N@Z.
// Model: the caller 0x00A78E20's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"
#include "engine/CNavQuadTreeBuild.inl"
template void std::vector<unsigned __int64, std::allocator<unsigned __int64> >::_M_insert_overflow(unsigned __int64 *, unsigned __int64 const &, std::__true_type const &, unsigned int, bool);
