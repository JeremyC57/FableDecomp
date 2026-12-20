// std::_Rb_tree<...>::clear() of the map<char, CCharString> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x009EECC0 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@DU?$pair@$$CBDVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBDVCCharString@@@std@@@2@U?$less@D@2@V?$allocator@U?$pair@$$CBDVCCharString@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EF2E0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREECLEAR_3, ruling R-B1-4): the tree type is the proven callee's: 0x009EECC0 is STLport _M_erase of map<char, CCharString> (CConsole::KeyBindingMap, Ego_r.pdb; see that
//   row). Retail holds two byte-identical clear bodies over that callee, 0x009EEF90 and 0x009EF2E0 (no identical-code folding): the container's
//   clear (STLport's inline forwarder to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding, $MAP OPEN, no PDB set holds STLport clears, no constructor adjacency); pair order is a best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear); bytes identical; correct if a binding appears:
//   lower = map::clear, higher = _Rb_tree::clear. Best-guess name (descriptive_names.tsv line).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<char, std::pair<char const, CCharString>, std::_Select1st<std::pair<char const, CCharString> >, std::less<char>, std::allocator<std::pair<char const, CCharString> > >::clear();

