// CEngineInternalPrimitiveText::`scalar deleting destructor'(unsigned int) -- has the compiler-made ~CEngineInternalPrimitiveText expanded (the CWideString member at +0x60, then the root base), then deletes when bit 0 of the flags is set
// Leaf: ??_GCEngineInternalPrimitiveText@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC7AB0.
// Identity: 0x00BC7AB0 is slot 0 of the vftable 0x012A676C, which RTTI gives to CEngineInternalPrimitiveText, and stands nowhere else in the image; both FableWin.pdb and Ego_d name the class.
// Option S thin row: the landed unit 0x00BC68B0 constructs the class, stores its vftable and emits this destructor as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/bc/CEnginePrimitiveManagerText_CreateInternalPrimitive_00bc68b0.cpp"
