// std::list<long>::erase(iterator position) -- STLport 4.6: unlink the node, free it, return the iterator to the next node
// Leaf: ?erase@?$list@JV?$allocator@J@std@@@std@@QAE?AU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00429B02, 32 bytes, `ret 8` (hidden iterator result, position by value); size TU
// Identity: list<long>::pop_back 0x005791B5 and CTCInventoryClothing::AddClothingToThing 0x005B43A2 bind this name here.
// Callees: free 0x00BFEA14 (STLport malloc node allocator).
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x0053C7B9.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#include "stlport/fable_containers.h"

template std::list<long>::iterator std::list<long>::erase(std::list<long>::iterator);
