// Leaf: ?_M_erase@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@2@@Z
// private: void __thiscall std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>, std::_Select1st<std::pair<CTCHeroOnlineScoreboard
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569A80, 102 bytes, thiscall `ret 4`, self-recursive (this spilled to the
//   `push ecx` word and reloaded for the recursion). Identity: the landed tree destructors 0x0056A320 / 0x0056A5C0
//   bind this address as CRetailTree_erase00569a80::Erase(node*) (the catalog convention for these erase
//   instantiations, as the landed sibling 0x0056DE50), so the row keeps that symbol. The catalog label
//   "TreeNode_DestructWithCCharString" is descriptive.
// Callees: CWideString::~CWideString() @ 0x0099B510 (each element's second member), free @ 0x00BFEA14 (the
//   vector storage, then the node).
// Layout: STLport node -- colour +0, parent +4, left +8, right +0xC, value +0x10 = pair<const long, vector<
//   pair<long, CWideString> > > (key +0x10, vector start/finish/end +0x14/+0x18/+0x1C); 8-byte elements with the
//   CWideString at +4 (the scoreboard operator[] 0x0056A680 builds the same value).
// Shape: `while (x) { _M_erase(right(x)); y = left(x); destroy_node(x); x = y; }` with the STLport vector
//   destructor inline: `_Destroy(_M_start, _M_finish)` element loop (finish cached in ebx), then the
//   _Vector_base `if (_M_start) deallocate` (start re-read), then the node's free.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CTCBase.h"
#include "engine/CTCHeroOnlineScoreboard.h"
template void std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString> > > >, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString> > > > >, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString> > > > > >::_M_erase(std::_Rb_tree_node<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString> > > > > *);
