// __thiscall std::map<enum CHeroLogBook::CHeroLogBookEntry::ECategory, class std::vector<class CHeroLogBook::CHeroLogBookEntry, class std::allocator<class CHeroLogBook::CHeroLogBookEntry>>, struct std::less<enum CHeroLogBook::CHeroLogBookEntry::ECategory>, class std::allocator<struct std::pair<enum CHeroLogBook::CHeroLogBookEntry::ECategory const, class std::vector<class CHeroLogBook::CHeroLogBookEntry, class std::allocator<class CHeroLogBook::CHeroLogBookEntry>>>>>::~map<enum CHeroLogBook::CHeroLogBookEntry::ECategory, class std::vector<class CHeroLogBook::CHeroLogBookEntry, class std::allocator<class CHeroLogBook::CHeroLogBookEntry>>, struct std::less<enum CHeroLogBook::CHeroLogBookEntry::ECategory>, class std::allocator<struct std::pair<enum CHeroLogBook::CHeroLogBookEntry::ECategory const, class std::vector<class CHeroLogBook::CHeroLogBookEntry, class std::allocator<class CHeroLogBook::CHeroLogBookEntry>>>>>(void)
// Leaf: ??1?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D770
// Name: the landed _M_erase name gives key and value.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x0047C6A0 + pair order. Was ??1CRetailTree_erase0047c6a0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x0047C6A0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/CHeroLogBook.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > >, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory >, std::allocator<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > > > >::~map();
