// std::map<unsigned long, CCodeSectionManager::CSectionDesc>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x009F0D40 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@KUCSectionDesc@CCodeSectionManager@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F1400, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_8, ruling R-B1-2): map<unsigned long, CCodeSectionManager::CSectionDesc> (CCodeSectionManager::SectionDesc, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x009F0D40. Byte-identical twin
//   of 0x009F1130 (the tree destructor). Order: this body directly follows map::map() 0x009F13C0 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x009F1130 for the checks (descriptive_names.tsv line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase009f0d40@@QAE@XZ over a local node model, shared with 0x009F1130 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#include "stlport/fable_map.h"
#include "engine/CCodeSectionManager.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<unsigned long, CCodeSectionManager::CSectionDesc>::~map();

