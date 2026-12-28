// QuadricOptimiserInternals::COptimisedPrimitive::GetFaceNormal(const COptimisedFace& face) const -- unit normal of a face: (c - a) ^ (b - a) over its three vertices, fast-normalised unless (nearly) zero
// Leaf: ?GetFaceNormal@COptimisedPrimitive@QuadricOptimiserInternals@@ABE?AVC3DVector@@ABVCOptimisedFace@2@@Z
// Flags: /O2 /Oy /W3 /Gr
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC7CB0, 350 bytes, thiscall `ret 8` (hidden C3DVector result, face).
// Identity: Ego_r.pdb / FableWin.pdb (the leaf above, private const). Ego_d quadric optimiser TU: locals vertex_a, vertex_b, vertex_c
//   (const COptimisedVertex&) and normal (C3DVector) only -- no edge locals: the two differences are temporaries of one expression.
// Shape: the TU's opt-in set of the landed sibling COptimisedPrimitive::Initialise 0x00ACA830 (NORMALISE_NAMED_SQUARED,
//   SUBTRACT_NAMED_RESULT, CROSS_XZ_GROUP, MAGNITUDE_SQRTF). The draft's two named edges were the residue (IsNonZero sum order).
// Globals (inside the shared C3DVector inlines): DELTA_NOTIONAL_ZERO 0x0129BA3C, GFFastOneOverSqrt table 0x013CE558, 3.0f, 0.5f.
// Unit: the body is in the file of 0x00ACA830, which needs it visible; the row is that file. Bytes unchanged.
#include "../src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_Initialise_00aca830.cpp"
