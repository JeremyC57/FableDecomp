// public: void __thiscall std::_List_base<long, std::allocator<long>>::clear(void) -- STLport 4.6 _list.c: free every node after the sentinel, then relink the sentinel to itself
// Leaf: ?clear@?$_List_base@JV?$allocator@J@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042A168, thiscall, plain `ret`; `pop ecx` after free = compiled for size.
// Identity: ~_List_base<long> 0x0042AB73 calls it (call 0x0042AB76); the nodes free no element.
// Name: the STLport 4.6 form of this body on its real element type (no PDB name set lists this instance).
// Callee: free 0x00BFEA14.
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
template void std::_List_base<long, std::allocator<long> >::clear();
