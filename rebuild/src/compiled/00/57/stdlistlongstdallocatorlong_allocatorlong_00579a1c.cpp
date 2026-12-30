// std::list<long>::list(const list<long>&) -- copy constructor of STLport 4.6 list<long>: an empty list, then the elements of the other one
// Leaf: ??0?$list@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z
// Flags:
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579A1C, 47 bytes, size-optimised TU.
// Callees: _List_base constructor 0x0042AB58 and insert(iterator, const_iterator, const_iterator), both called out of line.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_VISIBLE_NOINLINE
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // after the header: the iterator base is no template and is speed code in Fable.exe (0x0041C7A0, 0x0041C7C0)
template std::list<long>::list(const std::list<long>&);
