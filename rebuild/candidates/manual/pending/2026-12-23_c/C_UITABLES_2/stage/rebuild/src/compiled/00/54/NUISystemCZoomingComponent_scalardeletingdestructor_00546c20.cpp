// NUISystem::CZoomingComponent::`scalar deleting destructor'(unsigned int flags) -- runs ~CZoomingComponent (inlined) and frees the object when bit 0 of flags is set
// Leaf: ??_GCZoomingComponent@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00546C20, 69 bytes, `ret 4`. NUISystem::CZoomingComponent vtable 0x01247DC4 slot 0
//   (RTTI); the two thunks 0x00546C00 / 0x00546C10 (vtables 0x01247DA0 / 0x01247D98) adjust `this` and jump here.
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2, CObservable slot 5 (+0x14, RemoveObserver), ~CChangingStateComponent
//   0x0052CCF0, operator delete 0x00BFE9BC.
// Shape: VC7.1 expands the user destructor ~CZoomingComponent (defined out of line in this file, 0x00546660) inside the
//   compiler-generated ??_G: the three vtable stores, the RemoveObserver call, the base destructor call, then
//   `test byte ptr [esp+0Ch],1` and `operator delete(this)`; `this` is returned in eax.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00546B00 ??0CZoomingComponent@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCZoomingComponent_CZoomingComponent_00546b00.cpp"
