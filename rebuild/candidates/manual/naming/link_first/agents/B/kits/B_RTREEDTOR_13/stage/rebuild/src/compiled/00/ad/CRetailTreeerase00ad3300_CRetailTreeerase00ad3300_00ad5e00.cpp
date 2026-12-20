// std::map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00AD3300 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@U?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD5E00, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_13, ruling R-B1-2): map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > (the local tree of COptimisedPrimitive::Initialise 0x00ACA830, per the callee row), whose tree's _M_erase is the proven callee 0x00AD3300. Byte-identical twin
//   of 0x00AD4F30 (the tree destructor). Order: this body directly follows map::map() 0x00AD5DC0 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x00AD4F30 for the checks (descriptive_names.tsv line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00ad3300@@QAE@XZ over a local node model, shared with 0x00AD4F30 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_STLP_MAP
#include "engine/QuadricOptimiserTypes.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >::~map();

