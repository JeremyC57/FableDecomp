// CEngineSurfaceCompositionManager::CalcColourDifference(const CRGBColour& a, const CRGBColour& b) -- Euclidean distance between two 8-bit RGBA colours (all four channels)
// Leaf: ?CalcColourDifference@CEngineSurfaceCompositionManager@@AAEMABVCRGBColour@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2AF50, length 115 bytes, `ret 8` (`this` unused), the float in st(0).
// Signature from Ego_r.pdb: ?CalcColourDifference@CEngineSurfaceCompositionManager@@AAEMABVCRGBColour@@0@Z (private).
//   Callers: CEngineSurfaceCompositionManager::IsNearlyIdentical @ 0x00B2B050 (two calls per blend, the manager in ecx).
// Callees: none (the square root is the inline fsqrt intrinsic).
// Layout: CRGBColour is the D3DCOLOR byte order B +0, G +1, R +2, A +3 (Ego_r.pdb CRGBColour union).
// Label: the catalog's `$E2` is a propagated initialiser name -- this is CalcColourDifference.
// TU: VC7.1 emits ?CalcColourDifference@CEngineSurfaceCompositionManager@@AAEMABVCRGBColour@@0@Z as a pick-any COMDAT in the landed row 0x00B2B050 (CEngineSurfaceCompositionManager_IsNearlyIdentical_00b2b050.cpp), whose own TU
//   defines the body in place as `inline`; included below with no code of its own (the 0x004FB310 precedent). Owner rule 3
//   (2026-12-18, strong local copies) in its tested in-place form; the owner described the header-body form. Option S: one
//   retail compiland.
#include "../src/compiled/00/b2/CEngineSurfaceCompositionManager_IsNearlyIdentical_00b2b050.cpp"
