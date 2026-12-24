// CShaderPointLight::CShaderPointLight(const C3DVector& position, const CRGBFloatColour& colour, float intensity, const CShaderLightAttenuation& attenuation) -- constructor: CBase, then position, colour, intensity and attenuation (the direction is left unset)
// Leaf: ??0CShaderPointLight@@QAE@ABVC3DVector@@ABVCRGBFloatColour@@MABVCShaderLightAttenuation@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B49320, length 106 bytes.
// Label correction: the catalog calls this a CShaderDirectionalLight ctor; the vtable it stores (0x012A2114)
// is CShaderPointLight (rtti-vtables.tsv), and the argument list matches its PDB layout.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0.
// Shape: initialiser list in declaration order; C3DVector has the engine's memberwise user copy ctor
// (three direct dword stores), CRGBFloatColour and CShaderLightAttenuation copy implicitly (destination
// re-based with `lea ecx,[esi+N]`). `ret 10h`.
// Layout: PDB CShaderPointLight (0x40 bytes): Direction +4, Position +0x10, Colour +0x1c, Intensity +0x2c,
// Attenuation +0x30 (Attenuation0/1/2, AttenuationBase).
// The code stands in the file of 0x00B492C0; retail has the three constructors in engine_lighting.obj (FableWin.pdb).
#include "../src/compiled/00/b4/CShaderLight_CShaderLight_00b492c0.cpp"
