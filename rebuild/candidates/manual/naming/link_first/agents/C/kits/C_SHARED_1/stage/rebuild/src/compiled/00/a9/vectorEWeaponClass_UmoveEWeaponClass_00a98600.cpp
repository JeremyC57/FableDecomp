// std::vector<CCountedPointer<C3DClothPrimitive> >::resize(size_type) -- STLport 4.6 _vector.h: resize(n, T())
// Leaf: ?resize@?$vector@V?$CCountedPointer@VC3DClothPrimitive@@@@V?$allocator@V?$CCountedPointer@VC3DClothPrimitive@@@@@std@@@std@@QAEXI@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A98600, 32 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb. Nothing in Fable.exe refers to it; its callee fixes the element.
// Callee: resize(size_type, const T&) of the same vector 0x00A98540.
// Unit: the landed 0x00A97AB0 (_M_insert_overflow of the same vector) has /Gr too; the free STLport functions that the members call are __fastcall in Fable.exe.
//   With it the copies of resize(n, value), _M_fill_insert and _M_insert_overflow equal their homes.
// Shape: the null temporary stands in the frame and its destructor is folded away, as the callee keeps no address of it.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD             // STLport's own dispatch, in _M_fill_insert
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class C3DClothPrimitive;
template void std::vector<CCountedPointer<C3DClothPrimitive> >::resize(unsigned int);
