// std::map<unsigned long, CDefPointer<CDefClassBase> >::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x009B40F0 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@KV?$CDefPointer@VCDefClassBase@@@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B6F80, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_17, ruling R-B1-2): map<unsigned long, CDefPointer<CDefClassBase> > (CDefinitionManager::RecompiledDefs, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x009B40F0. Byte-identical twin
//   of 0x009B6010 (the tree destructor). Order: this body directly follows map::map() 0x009B6F40 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x009B6010 for the checks (spelling in FableWin.pdb's name set: no descriptive line, A log 2643;
//   the order doubt is on the twin's line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase009b40f0@@QAE@XZ over a local node model, shared with 0x009B6010 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "stlport/fable_map.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<unsigned long, CDefPointer<CDefClassBase> >::~map();

