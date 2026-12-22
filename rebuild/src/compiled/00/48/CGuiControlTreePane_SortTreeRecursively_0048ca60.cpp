// std::_List_base<C3DVector, std::allocator<C3DVector> >::~_List_base() -- STLport list base destructor: clear() expanded, then the sentinel freed.
// Leaf: ??1?$_List_base@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048CA60, 62 bytes, thiscall, /O2.
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
template std::_List_base<C3DVector, std::allocator<C3DVector> >::~_List_base();
