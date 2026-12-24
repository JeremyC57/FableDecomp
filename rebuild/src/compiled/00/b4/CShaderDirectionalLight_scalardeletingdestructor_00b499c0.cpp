// CShaderDirectionalLight::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CShaderDirectionalLight, then operator
//   delete when bit 0 of flags is set; returns this
// Leaf: ??_GCShaderDirectionalLight@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B499C0, 30 bytes, thiscall, `ret 4`; vftable 0x012A221C slot 0.
// Identity (NF424, S1 header port): retail RTTI .?AV of the vftable plus the FableWin / Ego_r name sets (round-1 histogram).
//   Was ?CShaderDirectionalLight_scalar_deleting_destructor@@YIPAXPAUCShaderDirectionalLight@@HI@Z.
// TU: VC7.1 emits this function as a pick-any COMDAT beside the class table, in the object whose code stores that table. The constructor 0x00B49950 does it
//   (one unit with the two other light constructors, as in retail's engine_lighting.obj), so the row only includes the file of that unit.
#include "../src/compiled/00/b4/CShaderLight_CShaderLight_00b492c0.cpp"
