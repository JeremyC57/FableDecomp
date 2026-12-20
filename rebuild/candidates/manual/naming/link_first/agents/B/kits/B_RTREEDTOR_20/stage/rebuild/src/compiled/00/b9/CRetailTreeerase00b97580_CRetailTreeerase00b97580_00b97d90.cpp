// std::_Rb_tree<...>::~_Rb_tree() of the map<long, CCountedPointer<CEngineSceneMap> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00B97580 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B97D90, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_20, ruling R-B1-2): the tree type is the proven callee's: 0x00B97580 is STLport _M_erase of map<long, CCountedPointer<CEngineSceneMap> > (the inner map of CEngineScene::MapList, Ego_r.pdb map<long, map<long, CCountedPointer<CEngineSceneMap> > >; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00B97D90 and 0x00B98040 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) PDB name sets: FableWin.pdb (a Dinkumware build) holds the ~map spelling (the same mangled name as STLport's container destructor)
//   but no STLport ??1?$_Rb_tree, and its addresses do not order retail's; (b) $MAP has no name at either address; (c) retail neighbours
//   are not decisive: 0x00B97D90 directly precedes map::map() 0x00B97DE0 (agree_std), whose own destructor would follow it if the family pattern held (it does not: 0x00B97E90 is a vector _M_fill_insert); 0x00B98040 directly follows a container constructor whose identity is a stand-in (0x00B97FC0 ??0CUnprovenContainer_00b97fc0). None decides, so R-B1-2 step 3's best guess applies: lower address = ~_Rb_tree,
//   higher = ~map (consistent with the neighbours, not proven by them).
//   Best-evidence name (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00b97580@@QAE@XZ over a local node model, shared with 0x00B98040 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

template std::_Rb_tree<long, std::pair<long const, CCountedPointer<CEngineSceneMap> >, std::_Select1st<std::pair<long const, CCountedPointer<CEngineSceneMap> > >, std::less<long>, std::allocator<std::pair<long const, CCountedPointer<CEngineSceneMap> > > >::~_Rb_tree();

