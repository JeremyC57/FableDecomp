// std::list<long> original STLport owner used by the trade inventories.
// Leaf: ?_M_create_node@?$list@JV?$allocator@J@std@@@std@@IAEPAU?$_List_node@J@2@ABJ@Z
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace std {
template _List_node<long>* list<long>::_M_create_node(const long&);
}
