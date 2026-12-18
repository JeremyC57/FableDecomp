// Leaf: ?GetModifierScalingType@CAppearanceModifierDef@@ABE?AW4EAppearanceModifierScalingType@@XZ
// CAppearanceModifierDef::GetModifierScalingType() -- a modifier that is not part of a clothing suit maps the single
// body-area flag it covers to a scaling type (0x10 -> 1, 0x80 -> 2, 0x100 -> 3); anything else scales as type 0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A43E, length 41 bytes. No callees.
// Layout: the retail CAppearanceModifierDef is the PDB layout minus 8 (the HideMaterials vector at +0x28 and the
// vector inside MorphGraphics are 12 bytes each, not 16): CoversBodyAreaFlags +0x40 (PDB 72), SuitPart +0x50
// (PDB 84). Size-optimised TU (`push 3 ; pop eax`); the sparse three-case switch lowers to the subtract chain.
// TU: VC7.1 emits ?GetModifierScalingType@CAppearanceModifierDef@@ABE?AW4EAppearanceModifierScalingType@@XZ as a pick-any COMDAT in the landed row 0x0057FB86 (CAppearanceModifierDef_GetTypeBalancedAttractiveness_0057fb86.cpp), whose own TU
//   defines the body in place as `inline`; included below with no code of its own (the 0x004FB310 precedent). Owner rule 3
//   (2026-12-18, strong local copies) in its tested in-place form; the owner described the header-body form. Option S: one
//   retail compiland.
#include "../src/compiled/00/57/CAppearanceModifierDef_GetTypeBalancedAttractiveness_0057fb86.cpp"
