// NUISystem::CMesh::`vector deleting destructor'(unsigned int) adjustor thunk -- this-0x18 (the CActionParam subobject at +0x18; `sub ecx,18h ; jmp ??_G`)
// Leaf: ??_ECMesh@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail 0x00550C20, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CMesh's CActionParam vtable 0x01249F6C (+0x18); it moves
// `this` back to the full object and jumps to the deleting destructor ??_G 0x00550C30. VC7.1 names the slot-0 entry of a
// class with no array delete `??_E` and emits the thunk in the TU that defines the virtual destructor (precedent:
// CScrollingViewport 0x0053FC10 / 0x0053FC20), so this source is the destructor's TU: ~CMesh (0x00550230, landed: the
// user body is `Handle.Clear();`) makes the compiler emit ??_G and both thunks.
// Callees: ??_GCMesh@NUISystem@@UAEPAXI@Z 0x00550C30.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x00550230 ??1CMesh@NUISystem@@UAE@XZ, which stores them; it is included below with no code of its
//   own here (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCMesh_CMesh_00550230.cpp"
