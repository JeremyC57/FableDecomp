// std::_Rb_tree<CCharString, pair<const CCharString, pair<long, CDateAndTime> >, ...>::_M_erase(node*) -- STLport 4.6 _tree.c: the recursive node free of
//   map<CCharString, pair<long, CDateAndTime> > (recurse right, remember left, destroy the value -- the key's CCharString -- free the node 0x00BFEA14, continue left)
// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071F8F0; called by ~CTCHeroMorph 0x007223D0 (on this+0x28), the tree's clear() shape 0x00720130 (own this),
//   its own recursion and the pair 0x007208E0 / 0x00720E80.
// Identity (LF17, EXTRA_RULES "Tree-dtor pairs over a stand-in _M_erase callee", member-run pair): the map<CCharString, pair<long, CDateAndTime> > tree, fixed by
//   (1) Ego_r.pdb CTCHeroMorph::CustomToBankIndex, the class's only tree member (Ego_r +60; retail +0x28 after the 12-byte TC base, the 8-byte CCountedPointer,
//   two 4-byte STLport lists and the 12-byte Tattoos vector), freed through this body by ~CTCHeroMorph; (2) the pair of destructors that call it: 0x00720E80
//   directly follows ??0?$map<CCharString, pair<long, CDateAndTime> > 0x00720E40 (agree_pdb), and its twin 0x007208E0 sits in the tree's own member run
//   (next: insert_unique 0x00720960 of the same _Rb_tree, agree_std). The callee itself follows _M_lower_bound 0x0071F890 of the same tree (agree_std).
//   STLport member name _M_erase; no PDB name set holds this instance's name (descriptive_names line).
// Was the stand-in ?FreeTree_CTreeOwner_0071f8f0@CTreeOwner_0071f8f0@@QAEXPAUSNode@@@Z over a local node model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, CDateAndTime> >, std::_Select1st<std::pair<CCharString const, std::pair<long, CDateAndTime> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, std::pair<long, CDateAndTime> > > >::_M_erase(std::_Rb_tree_node<std::pair<CCharString const, std::pair<long, CDateAndTime> > >*);
