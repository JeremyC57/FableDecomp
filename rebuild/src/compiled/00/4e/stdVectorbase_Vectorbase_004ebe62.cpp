// std::_Vector_base<C2DVector>::_Vector_base(size_type, const allocator&) -- STLport 4.6 _vector.h: storage for n points
// Leaf: ??0?$_Vector_base@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@IABV?$allocator@VC2DVector@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBE62, 52 bytes, thiscall, `ret 8`, compiled for size; one call, at 0x004EBE31 in the vector's copy constructor 0x004EBE1A.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callee: malloc 0x00BFEA0E.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // allocator::allocate expanded in place, as in Fable.exe
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/C2DVector.h"

template std::_Vector_base<C2DVector, std::allocator<C2DVector> >::_Vector_base(unsigned int, const std::allocator<C2DVector>&);
