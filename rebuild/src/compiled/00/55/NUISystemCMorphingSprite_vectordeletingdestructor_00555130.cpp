// NUISystem::CMorphingSprite::`vector deleting destructor'(unsigned int) adjustor thunk -- this-0x18 (the CActionParam subobject at +0x18; `sub ecx,18h ; jmp ??_G`)
// Leaf: ??_ECMorphingSprite@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail 0x00555130, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CMorphingSprite's CActionParam vtable 0x0124A46C (+0x18); it moves
// `this` back to the full object and jumps to the deleting destructor ??_G 0x00555140 (slot 0 of the primary vtable 0x0124A49C).
// VC7.1 names the slot-0 entry of a class with no array delete `??_E` and emits the thunks in the TU that defines the virtual
// destructor (precedent: CDraggableInto 0x00559020 / 0x00559030, CScrollingViewport 0x0053FC10 / 0x0053FC20), so this source
// is the destructor's TU: ~CMorphingSprite (0x005541E0, landed: delete every handle, clear the list, then the member dtors)
// makes the compiler emit ??_G and both thunks.
// Callees: ??_GCMorphingSprite@NUISystem@@UAEPAXI@Z 0x00555140.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the constructor 0x005545D0 ??0CMorphingSprite@NUISystem@@QAE@ABV01@@Z, which stores them; it is included below with no
//   code of its own here (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCMorphingSprite_CMorphingSprite_005545d0.cpp"
