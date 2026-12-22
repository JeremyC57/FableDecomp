// std::map<CCharString, unsigned long>::insert(iterator position, const value_type& value) -- STLport 4.6 _map.h
// Leaf: ?insert@?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@K@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@K@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@K@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042CDA6; size-optimised TU, no frame pointer.
// Identity: hands (position, value) to _Rb_tree::insert_unique(iterator, const value_type&) 0x0042C940; called by map::operator[] 0x0042D131.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)

template std::map<CCharString, unsigned long>::iterator std::map<CCharString, unsigned long>::insert(iterator, const value_type&);
