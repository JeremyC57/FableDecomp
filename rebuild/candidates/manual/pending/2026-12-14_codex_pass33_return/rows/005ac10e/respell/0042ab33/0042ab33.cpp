// std::list<long> original STLport owner used by the trade inventories.
// Leaf: ?insert@?$list@JV?$allocator@J@std@@@std@@QAE?AU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@2@U32@ABJ@Z
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace std {
template list<long>::iterator list<long>::insert(list<long>::iterator,const long&);
}
