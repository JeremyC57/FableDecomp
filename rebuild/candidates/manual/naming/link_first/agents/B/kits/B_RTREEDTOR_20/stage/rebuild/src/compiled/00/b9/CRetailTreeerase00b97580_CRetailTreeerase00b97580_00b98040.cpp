// std::map<long, CCountedPointer<CEngineSceneMap> >::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00B97580 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98040, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_20, ruling R-B1-2): map<long, CCountedPointer<CEngineSceneMap> > (the inner map of CEngineScene::MapList, Ego_r.pdb map<long, map<long, CCountedPointer<CEngineSceneMap> > >), whose tree's _M_erase is the proven callee 0x00B97580. Byte-identical twin
//   of 0x00B97D90. Order: no check decides (see 0x00B97D90); R-B1-2 step 3 best guess, higher address = the container destructor (spelling in FableWin.pdb's name set: no descriptive line, A log 2643;
//   the order doubt is on the twin's line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00b97580@@QAE@XZ over a local node model, shared with 0x00B97D90 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<long, CCountedPointer<CEngineSceneMap> >::~map();

