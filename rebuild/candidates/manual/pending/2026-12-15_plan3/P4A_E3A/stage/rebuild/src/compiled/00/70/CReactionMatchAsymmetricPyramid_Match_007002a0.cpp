// CReactionMatch_AsymmetricPyramid::Match(const COpinionSet& opinions) -- the larger of the two pyramid distances along the X and Y opinion axes, as 1 - distance
// Leaf: ?Match@CReactionMatch_AsymmetricPyramid@@UAEMABVCOpinionSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007002A0, length 123 bytes (vtable 0x0125B718 slot 1). No callees.
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?Match@CReactionMatch_AsymmetricPyramid@@UAEMABVCOpinionSet@@@Z (slot 1 of
//   0x0125B718 and of the derived tables that inherit it; retail RTTI .?AVCReactionMatch_AsymmetricPyramid@@; Ego_r + FableWin name sets), the
//   virtual of engine/CReactionMatch_AsymmetricPyramid.h (was the row-local model CReactionMatch_AsymmetricPyramidRetail, self
//   ?Match@CReactionMatch_AsymmetricPyramidRetail@@QAEMABVCOpinionSet@@@Z).
// TU: retail compiles this body and 0x00700320 CReactionMatch_MRPyramid::Match (the next function) in one translation unit: 0x00700320 keeps
//   `this` in ecx across its call here, which VC7.1 does only for a callee whose body is in the TU. So this function is produced by that
//   unit, included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern).
#include "../src/compiled/00/70/CReactionMatchMRPyramid_Match_00700320.cpp"
