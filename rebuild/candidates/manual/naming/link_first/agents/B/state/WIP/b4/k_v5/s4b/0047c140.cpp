// Leaf: ?_M_insert_overflow@?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@IAEXPAVCHeroLogBookEntry@CHeroLogBook@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "engine/CHeroLogBook.h"
template void std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry> >::_M_insert_overflow(CHeroLogBook::CHeroLogBookEntry *, CHeroLogBook::CHeroLogBookEntry const &, std::__false_type const &, unsigned int, bool);
