// std::map<CCharString, float>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00A54240 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@VCCharString@@MU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A54E50, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_14, ruling R-B1-2): map<CCharString, float> (the _Rb_tree<CCharString, pair<const CCharString, float> > that multimap<CCharString, float> C3DAnimationStats::TimingEvents (Ego_r.pdb) shares; the map container is the one whose constructor 0x00A54E10 (agree_std) precedes 0x00A54E50), whose tree's _M_erase is the proven callee 0x00A54240. Byte-identical twin
//   of 0x00A54950 (the tree destructor). Order: this body directly follows map::map() 0x00A54E10 (agree_std), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x00A54950 for the checks (descriptive_names.tsv line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00a54240@@QAE@XZ over a local node model, shared with 0x00A54950 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CCharString, float>::~map();

