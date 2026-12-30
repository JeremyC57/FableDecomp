// std::list<pair<NUISystem::CComponent*, NUISystem::CComponent*> >::_M_create_node(const value_type& value) -- STLport 4.6: a new node with a copy of the value
// Leaf: ?_M_create_node@?$list@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@IAEPAU?$_List_node@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@ABU?$pair@PAVCComponent@NUISystem@@PAV12@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059332F, 34 bytes, `ret 4`; size-optimised TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
typedef std::pair<NUISystem::CComponent*, NUISystem::CComponent*> Value;
template std::_List_node<Value>* std::list<Value>::_M_create_node(const Value&);
