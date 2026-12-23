// void __thiscall std::_Rb_tree<enum CHeroLogBook::CHeroLogBookEntry::ECategory, struct std::pair<enum CHeroLogBook::CHeroLogBookEntry::ECategory const, class std::vector<class CHeroLogBook::CHeroLogBookEntry, class std::allocator<class CHeroLogBook::CHeroLogBookEntry>>>, struct std::_Select1st<struct std::pair<enum CHeroLogBook::CHeroLogBookEntry::ECategory const, class std::vector<class CHeroLogBook::CHeroLogBookEntry, class std::allocator<class CHeroLogBook::CHeroLogBookEntry>>>>, struct std::less<enum CHeroLogBook::CHeroLogBookEntry::ECategory>, class std::allocator<struct std::pair<enum CHeroLogBook::CHeroLogBookEntry::ECategory const, class std::vector<class CHeroLogBook::CHeroLogBookEntry, class std::allocator<class CHeroLogBook::CHeroLogBookEntry>>>>>::clear(void)
// Leaf: ?clear@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047CAE0
// Name: the landed _M_erase name gives key and value; the other clear of this tree is 0047cae0 (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x0047C6A0 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x0047C6A0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "engine/CHeroLogBook.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > >, std::_Select1st<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > > >, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory >, std::allocator<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > > > >::clear();
