// NUISystem::CListArrow::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CListArrow destructor and free the control when bit 0 is set
// Leaf: ??_GCListArrow@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054C360, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CListArrow's three vtables 0x01248F94 / 0x01248F6C / 0x01248F64 (RTTI .?AVCListArrow@NUISystem@@; the
//   CUIInterface, CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CSprite::~CSprite 0x0041AB40; it
//   is slot 0 of the primary vtable and the target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CSprite::~CSprite() 0x0041AB40, operator delete 0x00BFE9BC.
// Shape (family M126, representative 0x00546F00): the compiler-generated virtual `??_G` with CListArrow's empty inline destructor
//   (the three vptr stores, then the base destructor).
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x0054C1D0 ??0CListArrow@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCListArrow_CListArrow_0054c1d0.cpp"
