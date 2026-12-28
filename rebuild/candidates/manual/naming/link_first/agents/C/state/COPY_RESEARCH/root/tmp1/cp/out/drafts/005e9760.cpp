// std::map<long, unsigned long>::operator[](long const& __k) -- the value for k, inserting a zero value when missing
// Leaf: ??A?$map@JKU?$less@J@std@@V?$allocator@U?$pair@$$CBJK@std@@@2@@std@@QAEAAKABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9760, 115 bytes, thiscall, `ret 4`.
// Identity (proven): its insert is the landed _Rb_tree<long, pair<const long, unsigned long> >::insert_unique(iterator, const value_type&) 0x005E93E0 (bound); callers CTCQuestCompletionUI's QuestCard_SetupDialog 0x005E4860 / 0x005E49E0 / ActivateReal 0x005E5F30.
// Callees: _Rb_tree<...>::insert_unique(iterator, const value_type&) 0x005E93E0 (the iterator by value, the result through a hidden pointer).
// Shape (family M160, representative 0x005E9760): STLport 4.6 `iterator __i = lower_bound(__k); if (__i == end() ||
//   key_comp()(__k, (*__i).first)) __i = insert(__i, value_type(__k, _Tp())); return (*__i).second;` -- the M130 model with a
//   plain 4-byte value (the pair temporary in the 8-byte frame, the result homed in the dead k slot) and, as the landed
//   map<unsigned long, unsigned long>::operator[] 0x00553E60, a same-TU stand-in body for insert_unique. Speed TU.
// Same-TU stand-in for _Rb_tree::insert_unique(iterator, const value_type&) (its own row, landed): kept out of line and
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"

template unsigned long& std::map<long, unsigned long>::operator[](const long&);
