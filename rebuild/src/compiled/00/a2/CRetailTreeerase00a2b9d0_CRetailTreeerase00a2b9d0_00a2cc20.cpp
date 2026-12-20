// std::_Rb_tree<...>::~_Rb_tree() of the map<unsigned long, CCountedPointer<C3DAnimation2> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00A2B9D0 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2CC20, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_6, ruling R-B1-2): the tree type is the proven callee's: 0x00A2B9D0 is STLport _M_erase of map<unsigned long, CCountedPointer<C3DAnimation2> > (C3DAnimationInfo::CAnimationData::Animations, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00A2CC20 and 0x00A2D290 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) the PDB name sets hold no STL instance names; (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x00A2D290 directly follows map::map() 0x00A2D250 (agree_pdb): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body sits among vector<C3DAnimationInfo> members (0x00A2CAC0, 0x00A2CBD0), away from the container's constructor. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00a2b9d0@@QAE@XZ over a local node model, shared with 0x00A2D290 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class C3DAnimation2;

template std::_Rb_tree<unsigned long, std::pair<unsigned long const, CCountedPointer<C3DAnimation2> >, std::_Select1st<std::pair<unsigned long const, CCountedPointer<C3DAnimation2> > >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CCountedPointer<C3DAnimation2> > > >::~_Rb_tree();

