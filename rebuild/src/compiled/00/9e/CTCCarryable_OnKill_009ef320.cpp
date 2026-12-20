// std::_Rb_tree<CCharString, pair<CCharString const, CCharString>, ...>::clear() -- STLport 4.6 _tree.h clear(): when the tree holds nodes,
//   _M_erase 0x009AA830 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V1@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EF320, 51-byte shape, speed TU.
// Identity (B1, B_RTREECLEAR_2): the tree is the proven callee's: 0x009AA830 is STLport _M_erase of map<CCharString, CCharString>
//   (CBankFileManager::BankAliasMap / CConsole::StringBindingMap, Ego_r.pdb). Retail holds two byte-identical clear bodies over that callee,
//   0x009AACE0 and 0x009EF320 (no identical-code folding).
// Which: the twin 0x009AACE0 is bound as the map's clear (landed caller 0x00D7C470), so this one is the tree's own clear (the
//   0x006DC970 / 0x004E7720 precedent). Descriptive-by-library spelling.
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a group-1 collision with 37 other bodies of this shape).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, CCharString>, std::_Select1st<std::pair<CCharString const, CCharString> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, CCharString> > >::clear();
