// std::_Rb_tree<...>::clear() of the map<long, CCountedPointer<CEngineSceneMap> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes,
//   _M_erase 0x00B97580 on the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B97940, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_20): the tree type is the proven callee's (0x00B97580, _M_erase of map<long, CCountedPointer<CEngineSceneMap> >, the inner map of CEngineScene::MapList, Ego_r.pdb map<long, map<long, CCountedPointer<CEngineSceneMap> > >). This is the only out-of-line
//   clear body over that callee in Fable.exe, so it is the tree's own clear, by the landed precedent (_Rb_tree::clear 0x004CFF70 / 0x004E7720;
//   same reading as kit B_RTREECLEAR_2). Best-evidence name (descriptive_names.tsv line).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

template void std::_Rb_tree<long, std::pair<long const, CCountedPointer<CEngineSceneMap> >, std::_Select1st<std::pair<long const, CCountedPointer<CEngineSceneMap> > >, std::less<long>, std::allocator<std::pair<long const, CCountedPointer<CEngineSceneMap> > > >::clear();

