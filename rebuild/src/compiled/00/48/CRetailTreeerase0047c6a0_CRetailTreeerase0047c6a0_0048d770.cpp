// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x0047C6A0 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D770, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBook::CHeroLogBookEntry,
//   std::allocator<CHeroLogBook::CHeroLogBookEntry> >, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory>,
//   std::allocator<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry,
//   std::allocator<CHeroLogBook::CHeroLogBookEntry> > > > >, the type of the callee 0x0047C6A0 (_M_erase).
// Name: FableWin.pdb, player.obj. Order: this body directly follows the container's constructor 0x0048D730; VC7.1 emits a container's constructor and
//   destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase0047c6a0@@QAE@XZ, shared with 0x0048D6E0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/CHeroLogBook.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > >, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory >, std::allocator<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry > > > > >::~map();
