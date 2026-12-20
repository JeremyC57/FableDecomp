// std::_Rb_tree<...>::clear() of the map<unsigned long, CDefPointer<CDefClassBase> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes,
//   _M_erase 0x009B40F0 on the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B4D20, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_17): the tree type is the proven callee's (0x009B40F0, _M_erase of map<unsigned long, CDefPointer<CDefClassBase> >, CDefinitionManager::RecompiledDefs,
//   Ego_r.pdb). This is the only out-of-line clear body over that callee in Fable.exe (~CDefinitionManager 0x009B02E0 inlines its own), so it is
//   the tree's own clear, by the landed precedent (_Rb_tree::clear 0x004CFF70 / 0x004E7720; same reading as kit B_RTREECLEAR_2).
//   Best-evidence name (descriptive_names.tsv line).
// Form: FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY (existing opt-in, scaffolding for link determinism) makes the object's pick-any
//   CDefPointer<CDefClassBase> Release / destructor copies the homes' 24-byte bodies (0x00485033 / 0x0048550C); the clear bytes do not change.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<unsigned long, std::pair<unsigned long const, CDefPointer<CDefClassBase> >, std::_Select1st<std::pair<unsigned long const, CDefPointer<CDefClassBase> > >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CDefPointer<CDefClassBase> > > >::clear();
