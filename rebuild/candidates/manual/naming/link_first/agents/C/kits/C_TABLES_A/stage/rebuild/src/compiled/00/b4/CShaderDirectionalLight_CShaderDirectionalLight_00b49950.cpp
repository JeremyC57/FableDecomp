// CShaderDirectionalLight::CShaderDirectionalLight(const C3DVector& direction, const CRGBFloatColour& colour, const CRGBFloatColour& backColour) -- constructor: CBase, then direction, colour and back colour (the position is left unset)
// Leaf: ??0CShaderDirectionalLight@@QAE@ABVC3DVector@@ABVCRGBFloatColour@@1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B49950, length 112 bytes (99 + int3 padding).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0.
// Vtable: 0x012A221C (CShaderDirectionalLight, rtti-vtables.tsv).
// Shape: initialiser list in declaration order; C3DVector has the engine's memberwise user copy ctor
// (three direct dword stores), the two CRGBFloatColour members copy implicitly (destination re-based with
// `lea`). `ret 0Ch`.
// Layout: PDB CShaderDirectionalLight (60 bytes): Direction +4, Position +0x10, Colour +0x1c, BackColour +0x2c
// (as the landed ConvertToGenericLight 0x00F39D40).
// The code stands in the file of 0x00B492C0; retail has the three constructors in engine_lighting.obj (FableWin.pdb).
#include "../src/compiled/00/b4/CShaderLight_CShaderLight_00b492c0.cpp"
