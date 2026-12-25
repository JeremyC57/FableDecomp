// C3DAnimation2::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GC3DAnimation2@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A555C0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c672): slot 0 of RTTI vtable 0x0129D548 (rtti-vtables.tsv).
// Callees: C3DAnimation2::~C3DAnimation2 0x00A4EEC0 (??1C3DAnimation2@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the C3DAnimation2::ScalarDeletingDestructor (member stand-in)
//   calling C3DAnimation2::Dtor(); re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
// TU: VC7.1 emits this function beside the vtables, in the units whose code stores them; 0x00A4EEC0
//   (??1C3DAnimation2@@UAE@XZ) is such a unit and is included below, with no code of its own (the thin-row pattern of 0x00B2AB10).
#include "../src/compiled/00/a4/C3DAnimation2_C3DAnimation2_00a4eec0.cpp"
