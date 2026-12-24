// public: class CCountedPointer<class NShape::CShape> & __thiscall CCountedPointer<class NShape::CShape>::operator=(class CCountedPointer<class NShape::CShape> const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00764400.
// CCountedPointer<T>::operator=(const CCountedPointer<T>&) @ 0x009A9BF0
// Leaf: ??4?$CCountedPointer@VCShape@NShape@@@@QAEAAV0@ABV0@@Z
//
// Genuine C++ reconstruction (no inline assembly). Releases this object's
// current reference (decrementing the shared refcount block and, on the
// count reaching zero, invoking the masked destroy-thunk followed by
// ::operator delete on the control block), then copies rhs's object
// pointer + refcount block pointer into this and increments the new
// block's refcount (unless the rhs block is null). If this and rhs
// already share the same block, the whole release/copy/increment
// sequence is skipped (self/same-block assignment).
//
// Block layout matches the already-landed sibling _Dest_val<CCountedPointer<T>>
// at 0x009A9BB0: RefBlock{ int count; void(__fastcall*dtor)(void*); void* ptr; }.
#include "engine/CCountedPointer.h"
namespace NShape { class CShape; }
template CCountedPointer<NShape::CShape>& CCountedPointer<NShape::CShape>::operator=(const CCountedPointer<NShape::CShape>& other);
