// Leaf: ?erase@?$vector@KV?$allocator@K@std@@@std@@QAEPAKPAK0@Z
// Flags: /O2 /Oy /W3
// The size-optimized range erase uses a frame pointer and expands STLport's pointer-copy helper.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#include "stlport/fable_containers.h"

template unsigned long* std::vector<unsigned long>::erase(unsigned long*, unsigned long*);
