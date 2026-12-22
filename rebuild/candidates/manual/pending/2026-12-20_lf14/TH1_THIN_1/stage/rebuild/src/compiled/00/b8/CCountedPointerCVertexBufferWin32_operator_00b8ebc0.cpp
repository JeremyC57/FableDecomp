// CCountedPointer<T>::operator=(const CCountedPointer<T>&) @ 0x009A9BF0
// Leaf: ??4?$CCountedPointer@VCVertexBufferWin32@@@@QAEAAV0@ABV0@@Z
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
// TU: VC7.1 emits ??4?$CCountedPointer@VCVertexBufferWin32@@@@QAEAAV0@ABV0@@Z as a pick-any COMDAT in the landed row 0x00B8DCD0 (CEngineOcclusionManager_SelectFlareTestVertexBuffer_00b8dcd0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/b8/CEngineOcclusionManager_SelectFlareTestVertexBuffer_00b8dcd0.cpp"
