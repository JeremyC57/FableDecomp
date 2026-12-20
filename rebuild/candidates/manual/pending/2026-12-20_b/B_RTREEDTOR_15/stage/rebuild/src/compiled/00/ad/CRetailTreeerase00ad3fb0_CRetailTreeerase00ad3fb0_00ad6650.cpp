// std::multimap<float, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >::~multimap() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00AD3FB0 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$multimap@MV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@U?$less@M@std@@V?$allocator@U?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD6650, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_15, ruling R-B1-2): multimap<float, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > (QuadricOptimiserInternals::COptimisedPrimitive::VertexPairContractions, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00AD3FB0. Byte-identical twin
//   of 0x00AD5F00 (the tree destructor). Order: this body directly follows multimap::multimap() 0x00AD6610 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x00AD5F00 for the checks (descriptive_names.tsv line).
// Form: STLport's multimap has no user-declared destructor; the new guarded opt-in FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY (stlport/fable_map.h,
//   add-only, default off, like FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY) declares it and this row supplies the same empty body (the member tree's
//   destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00ad3fb0@@QAE@XZ over a local node model, shared with 0x00AD5F00 (group-1 collision).
#define FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_STLP_MAP
#include "engine/QuadricOptimiserTypes.h"

template <class K, class V, class Compare, class A>
std::multimap<K, V, Compare, A>::~multimap()
{
}

template std::multimap<float, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >::~multimap();

