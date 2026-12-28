// std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent*>::operator[](CHeroLogBook::CHeroLogBookEntry::ECategory const& __k) -- the value for k, inserting a zero value when missing
// Leaf: ??A?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@7@@std@@QAEAAPAVCComponent@NUISystem@@ABW4ECategory@CHeroLogBookEntry@CHeroLogBook@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00618BE0, 115 bytes, thiscall, `ret 4`.
// Identity (proven): its insert is the landed _Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, pair<const ECategory, NUISystem::CComponent*> >::insert_unique(iterator, const value_type&) 0x00617520 (bound); caller CTCInventoryMap::ConstructLogbookList 0x00607330 (8 calls).
// Callees: _Rb_tree<...>::insert_unique(iterator, const value_type&) 0x00617520 (the iterator by value, the result through a hidden pointer).
// Shape (family M160, representative 0x005E9760): STLport 4.6 `iterator __i = lower_bound(__k); if (__i == end() ||
//   key_comp()(__k, (*__i).first)) __i = insert(__i, value_type(__k, _Tp())); return (*__i).second;`. Speed TU. Explicit instantiation of the
//   shared stlport/fable_map.h with the switches of 0x00617520; the whole chain down to _M_create_node is in sight (_MAP_ORIGINAL_INSERT_BODY), so VC7.1
//   sees that the pair is only read and schedules its second word after the argument pushes, as retail does.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL
#include "engine/CHeroLogBook.h"
namespace NUISystem { class CComponent; }
template NUISystem::CComponent*& std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent*>::operator[](const CHeroLogBook::CHeroLogBookEntry::ECategory&);
