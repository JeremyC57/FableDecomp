// std::_Rb_tree<CThing*, CThing*, _Identity<CThing*>, less<CThing*>, allocator<CThing*> >::_M_erase(_Rb_tree_node<CThing*>*) -- STLport 4.6 _tree.c: the
//   recursive node free of set<CThing*> (recurse right, remember left, _Destroy the trivial value, free the node 0x00BFEA14, continue left)
// Leaf: ?_M_erase@?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@AAEXPAU?$_Rb_tree_node@PAVCThing@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079EEC0, 51 bytes; called by ~CTCPhysicalShieldSpell 0x0079E990, the tree's clear/erase 0x0079EA30 / 0x0079F070 run and the pair 0x0079F2E0 / 0x0079F450.
// Identity (LF16): the set<CThing*> tree, fixed by (1) Ego_r.pdb CTCPhysicalShieldSpell::AllowReactionAttackers, a set<CThing*> at +0x48, whose destructor
//   0x0079E990 calls this body; (2) the pair of destructors that call it: 0x0079F2E0 directly follows ??0?$_Rb_tree<CThing*, CThing*, _Identity..> 0x0079F2A0
//   (agree_std) and 0x0079F450 directly follows ??0?$set<CThing*> 0x0079F410 (agree_pdb; ~set<CThing*> is in FableWin.pdb). The STLport member name is
//   _M_erase (the library spelling every landed tree uses); no PDB name set holds this instance's name, so the row takes a descriptive_names line.
//   The body shape is shared by every trivially destructible tree (no ICF in retail), so the type rests on the callers, not the bytes.
// Was the stand-in ?FreeTree_CTreeOwner_0079eec0@CTreeOwner_0079eec0@@QAEXPAUSNode@@@Z over a local node model.
#define FABLE_RETAIL_STLP_MAP
class CThing;
#include "stlport/fable_map.h"

template void std::_Rb_tree<CThing*, CThing*, std::_Identity<CThing*>, std::less<CThing*>, std::allocator<CThing*> >::_M_erase(std::_Rb_tree_node<CThing*>*);
