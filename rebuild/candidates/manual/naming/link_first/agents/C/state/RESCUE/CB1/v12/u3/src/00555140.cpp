// NUISystem::CMorphingSprite::`scalar deleting destructor'(unsigned int flags) -- run ~CMorphingSprite, free the control when bit 0 is set
// Leaf: ??_GCMorphingSprite@NUISystem@@UAEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00555140, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of CMorphingSprite's primary vtable 0x0124A49C (RTTI .?AVCMorphingSprite@NUISystem@@); it calls
//   ~CMorphingSprite 0x005541E0 and operator delete 0x00BFE9BC; the matched adjustor thunks 0x00555120 (+4) / 0x00555130 (+0x18) jump to
//   it. VC7.1 emits the function as ??_G and the vtable / thunk entry ??_ECMorphingSprite@NUISystem@@UAEPAXI@Z (Ego_r.pdb's slot-0 name,
//   0x005CE2B0) as a weak alias of it (objdump -t: scl 105; no array new in the TU).
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the constructor 0x005545D0 ??0CMorphingSprite@NUISystem@@QAE@ABV01@@Z, which stores them; it is included below with no
//   code of its own here (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCMorphingSprite_CMorphingSprite_005545d0.cpp"
