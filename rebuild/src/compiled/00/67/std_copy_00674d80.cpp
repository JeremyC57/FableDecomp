// CRandomAppearanceMorph::CBodyPartMesh * std::__copy<CRandomAppearanceMorph::CBodyPartMesh const *, CRandomAppearanceMorph::CBodyPartMesh *, int>(CRandomAppearanceMorph::CBodyPar... -- STLport counted forward copy of body-part meshes (memberwise assignment, the texture-morph map through its vector's operator=), returns the end of the output
//   Was the stand-in label: std::__copy(CBodyPartMesh* first, CBodyPartMesh* last, CBodyPartMesh* result, const random_access_iterator_tag&, int*) -- STLport counted forward copy of body-part mes...
// Leaf: ??$__copy@PBVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@H@std@@YIPAVCBodyPartMesh@CRandomAppearanceMorph@@PBV12@0PAV12@ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
// Compiled with /Gr, as 0x006755E0, whose file this row includes.
//
// Retail 0x00674D80, 87 bytes (+ int3 padding to 96), `ret 0Ch` (/Gr: first in ecx, last in edx; result, the tag
//   reference and the _Distance* tag on the stack).
// Callee: vector<pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> >::operator= @ 0x006741E0 (the entry vector of
//   the CVectorMap at +8; landed CRandomAppearanceMorph::operator= 0x00675B60 calls it for GeneralTextureMorphs).
// Identity: element = Ego_r.pdb CRandomAppearanceMorph::CBodyPartMesh { long MeshIndex; long Priority;
//   CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> TextureMorphs; } -- PDB 28 bytes, retail 24 (STLport
//   vector 12 + empty compare +0x14 + Dirty +0x15), the only type holding that map besides CRandomAppearanceMorph.
//   Callers 0x0067503C / 0x006756A4 / 0x006756CD are the CArray<CBodyPartMesh> copy paths.  The catalog's
//   "_Move<CEngineTextureMorph*,CEngineTextureMorph*>" is a propagated Dinkumware label.
// TU: VC7.1 emits ??$__copy@PBVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@H@std@@YIPAVCBodyPartMesh@CRandomAppearanceMorph@@PBV12@0PAV12@ABUrandom_access_iterator_tag@0@PAH@Z as a pick-any COMDAT in the landed row 0x006755E0 (stdvectorCRandomAppearanceMorphCBodyPartMesh_operator_006755e0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/67/stdvectorCRandomAppearanceMorphCBodyPartMesh_operator_006755e0.cpp"
