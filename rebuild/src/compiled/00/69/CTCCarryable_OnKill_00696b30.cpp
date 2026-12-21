// std::_Rb_tree<...>::clear() of the map<EActionRegisteredType, CCountedPointer<CCreatureActionBase> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00696970 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@W4EActionRegisteredType@@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@U?$less@W4EActionRegisteredType@@@3@V?$allocator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00696B30, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x00696970 is STLport _M_erase of map<EActionRegisteredType, CCountedPointer<CCreatureActionBase> >,
//   the creature action factory registry map (sandwich: the tree members 0x00696900 / 0x006969D0 / 0x00696AF0 around it are landed agree_std). Exe call xrefs of that _M_erase show one 51-byte clear body only (this row), so this is the tree's own clear (a lone
//   clear body over a proven callee needs no pair order). No PDB name set holds STLport tree instance names: best-evidence name
//   (descriptive_names.tsv line, basis one-source:callee-tree).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/EActionRegisteredType.h"
class CCreatureActionBase;

template void std::_Rb_tree<EActionRegisteredType, std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> >, std::_Select1st<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > >, std::less<EActionRegisteredType>, std::allocator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > > >::clear();
