// std::_Rb_tree<...>::~_Rb_tree() of the multimap<CCharString, float> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00A54240 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@M@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@M@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A54950, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_14, ruling R-B1-2; corrected by B1c, B_RTREEDTOR_14_FIX, A batch-3 ruling (2)): the tree type is the proven callee's:
//   0x00A54240 is STLport _M_erase of _Rb_tree<CCharString, pair<const CCharString, float> >, the tree of multimap<CCharString, float>
//   C3DAnimationStats::TimingEvents (Ego_r.pdb; FableWin.pdb spells ??0 / ??1 / ??4 ?$multimap over it; no PDB set or layout holds a map over it).
//   Retail holds two byte-identical bodies over that callee, 0x00A54950 and 0x00A54E50 (no identical-code folding): the tree's destructor and the
//   multimap's (which holds the tree as its member _M_t and inlines this whole body).
// Order: placed by ELIMINATION, kept landed (A batch-3 ruling (2)). The container side is decided: 0x00A54E50 directly follows the multimap's
//   constructor 0x00A54E10 (both respelt from an auto-RE map label to the FableWin multimap names by B_RTREEDTOR_14_FIX). This body has no positive
//   witness of its own: it does not follow the tree's constructor, and both retail neighbours (0x00A54940, 0x00A549A0) are unrowed. It is the
//   ~_Rb_tree because it is the pair's other body and the multimap is the only container over the tree (no map / set / sole-member class).
//   Under EXTRA_RULES "Tree-dtor twin placed by the tree's own member run" a new pair of this kind would be held. None of the three PDB name sets
//   holds a ??1?$_Rb_tree@ name (FableWin.pdb, a Dinkumware build where ~_Rb_tree is always inlined, holds the multimap's destructor spelling);
//   $MAP has no name at either address. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00a54240@@QAE@XZ over a local node model, shared with 0x00A54E50 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<CCharString, std::pair<CCharString const, float>, std::_Select1st<std::pair<CCharString const, float> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, float> > >::~_Rb_tree();

