// std::_Rb_tree<...>::clear() of the map<NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x0069D3D0 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@W4EMode@NCameraModes@@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@U?$less@W4EMode@NCameraModes@@@4@V?$allocator@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069D8C0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x0069D3D0 is STLport _M_erase of map<NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> >,
//   CGameCameraManager::RegisteredModes (Ego_r.pdb; sandwich: the tree members 0x0069D520 / 0x0069D900 are landed agree_std). Exe call xrefs of that _M_erase show one 51-byte clear body only (this row), so this is the tree's own clear (a lone
//   clear body over a proven callee needs no pair order). No PDB name set holds STLport tree instance names: best-evidence name
//   (descriptive_names.tsv line, basis one-source:callee-tree).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/NCameraModes_CBaseInit.h"
#include "engine/NCameraModes_CBase.h"

template void std::_Rb_tree<NCameraModes::EMode, std::pair<NCameraModes::EMode const, CCountedPointer<NCameraModes::CBaseInit> >, std::_Select1st<std::pair<NCameraModes::EMode const, CCountedPointer<NCameraModes::CBaseInit> > >, std::less<NCameraModes::EMode>, std::allocator<std::pair<NCameraModes::EMode const, CCountedPointer<NCameraModes::CBaseInit> > > >::clear();
