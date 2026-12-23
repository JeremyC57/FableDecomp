// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x0047C6A0 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D6E0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const,
//   std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry> > >,
//   std::_Select1st<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry,
//   std::allocator<CHeroLogBook::CHeroLogBookEntry> > > >, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory>,
//   std::allocator<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry,
//   std::allocator<CHeroLogBook::CHeroLogBookEntry> > > > >, the type of the callee 0x0047C6A0 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x0048D770, directly follows the container's constructor 0x0048D730 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase0047c6a0@@QAE@XZ, shared with 0x0048D770.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "engine/CHeroLogBook.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > >, std::_Select1st<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > > >, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory >, std::allocator<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > > > >::~_Rb_tree();
