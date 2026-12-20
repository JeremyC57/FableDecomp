// std::map<std::pair<long, long>, CEngineTextureMorph>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00B2EF20 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@U?$pair@JJ@std@@VCEngineTextureMorph@@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2F520, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_10, ruling R-B1-2): map<std::pair<long, long>, CEngineTextureMorph> (CEngineSurfaceCompositionManager::GeneratedMorphs, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00B2EF20. Byte-identical twin
//   of 0x00B2F1F0 (the tree destructor). Order: this body directly follows map::map() 0x00B2F4E0 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x00B2F1F0 for the checks (descriptive_names.tsv line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00b2ef20@@QAE@XZ over a local node model, shared with 0x00B2F1F0 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "engine/CEngineTextureMorph.h"
#include "stlport/fable_map.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<std::pair<long, long>, CEngineTextureMorph>::~map();

