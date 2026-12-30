// C3DMeshMaterial::`scalar deleting destructor'(unsigned int) -- own vtable stored, the counted Filenames at +0x2c released and nulled, the
//   Name string at +8 destroyed, CBaseClass::~CBaseClass, operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GC3DMeshMaterial@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABFAA0, length 70 bytes, thiscall, `ret 4`; reached only through vtable 0x0129EDC0 slot 0.
// Callees: CCharString::~CCharString @ 0x0099EAE0, CBaseClass::~CBaseClass @ 0x0099A2E0, operator delete @ 0x00BFE9BC.
// The catalog label "CThingHolySite::vector_deleting_destructor" is propagated: the only reference is slot 0 of the C3DMeshMaterial vtable.
// TU: VC7.1 emits ??_GC3DMeshMaterial@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. 0x00ABF7B0
//   ??0C3DMeshMaterial@@QAE@XZ stores vftable 0x0129EDC0, so this function is produced by that translation unit, included below with no code
//   of its own (the thin-row pattern). The destructor is the inline one of engine/C3DMeshMaterial.h.
#include "../src/compiled/00/ab/C3DMeshMaterial_C3DMeshMaterial_00abf7b0.cpp"
