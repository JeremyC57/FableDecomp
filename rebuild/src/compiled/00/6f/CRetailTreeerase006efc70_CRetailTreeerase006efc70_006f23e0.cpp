// std::map<unsigned __int64, CThingCreatureBase*>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x006EFC70 on the root when the
//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@_KPAVCThingCreatureBase@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F23E0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): map<unsigned __int64, CThingCreatureBase*> (proven by the landed caller 0x006F1BF0's binding of that _Rb_tree instance, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x006EFC70; the spelling is in FableWin.pdb (one PDB name set).
//   Twin of 0x006F1A90 (the tree destructor; same bytes but the rel32 displacements). Order: this body directly follows map::map() 0x006F23A0 (agree_pdb),
//   the container's constructor (VC7.1 emits a container's constructor and destructor together); see 0x006F1A90 for the checks.
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase006efc70@@QAE@XZ over a local node model, shared with 0x006F1A90 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThingCreatureBase;

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<unsigned __int64, CThingCreatureBase*>::~map();
