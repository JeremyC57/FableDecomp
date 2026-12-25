// NUISystem::CScrollingComponent::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CScrollingComponent destructor and free the control when bit 0 is set
// Leaf: ??_GCScrollingComponent@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00547260, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CScrollingComponent's three vtables 0x012482CC / 0x012482A8 / 0x012482A0 (RTTI .?AVCScrollingComponent@NUISystem@@; the
//   CUIInterface, CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0; it
//   is slot 0 of the primary vtable and the target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CChangingStateComponent::~CChangingStateComponent() 0x0052CCF0, operator delete 0x00BFE9BC.
// Shape (family M126, representative 0x00546F00): the compiler-generated virtual `??_G` with CScrollingComponent's empty inline destructor
//   (the three vptr stores, then the base destructor).
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00546F40 ??0CScrollingComponent@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCScrollingComponent_CScrollingComponent_00546f40.cpp"
