// QuadricOptimiserInternals::COptimisedPrimitive::PerformSubContraction(const CSubContraction&, const CVertexPairContraction&) -- merge vertex Index2 into vertex Index1: remap and cull vertex2's faces, take the union face list, move vertex2's pair contractions onto vertex1, blend position / texture / normal / error / groups, recost, kill vertex2
// Leaf: ?PerformSubContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXABVCSubContraction@2@ABVCVertexPairContraction@2@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ACCBF0, 1264 bytes, thiscall `ret 8`, lib_3d_quadric_optimiser_internals.cpp.
// Source forms: FableWin.pdb 0x034C9C80 (statement order, callees, `for` loops behind the VC6 for-scope idiom) and its local records
//   (index1 / index2, vertex1 / vertex2, affected_faces = vertex2.FaceList, face_itr and itr at function scope, f / face, facelist,
//   face_index, next_itr / contr_pair / other_index / other_vertex / local_contraction / merged_contraction, weight1 / weight2).
//   The three loops are spelt `if (false) {} else for (...)` (FableWin's `xor ecx,ecx ; je ; jmp` before each loop, GOTCHAS
//   hand3c): byte-required here (plain `for`: 349 masked differences).
// Headers: the same-TU opt-ins of the landed COptimisedPrimitive::Initialise 0x00ACA830 (/Gr) and DetectFoldOver 0x00ACD0E0 (CArray At,
//   C3DVector Normalise as FableWin's GFSqr sum, IsNonZero as FableWin 0x01B4F100's Y, X, Z sum), and the overlay opt-in
//   FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION (typed PairContractions, the declarations retail calls; CContractionReference keeps
//   its implicit copy assignment (FableWin.pdb TPI: CContractionReference::operator= `public compiler-generated`), which retail calls
//   out of line at 0x00ACCE49 = 0x00AD1FC0: c2 sees it does not keep the address
//   of contr_pair, so the pair's words stay in registers across the RefCount / Exists stores).
//   The STLport _tree.c hinted insert_unique and _M_insert bodies are visible (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY,
//   FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY) so the emitted map<unsigned long, CContractionReference>::operator[] copy is retail's
//   0x00AD64C0 (the value_type temporary is only read: `dec [esi] ; jne` release, no reloads).
//   FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 / _DECREMENT_SIZE_BODY (header scaffolding, as in 9 / 15 landed rows) make
//   the emitted _Rb_global<bool>::_M_increment / _M_decrement pick-any copies equal their /Os owners 0x004292C0 / 0x004294E2.
// Unit: 0x00AC6E80 (CQuadric::operator+=) and 0x00AC6F50 (COptimisedFace::RemapIndex) stand in the same file (retail
//   TU-mates, GOTCHAS nf96a): retail calls IsDegenerate straight after RemapIndex with ecx left from it (0x00ACCCAB / 0x00ACCCB0) and
//   operator*= straight after operator+= (0x00ACD06A / 0x00ACD07B); VC7.1 knows a callee leaves ecx alone only from an already-compiled
//   same-TU definition (declaration only: `mov ecx,esi` / `lea ebp` + `mov ecx,ebp` reloads). Measured minimal set: without the +=
//   body 8 masked differences, without RemapIndex 4; a body of operator*= (0x00AC6EF0) changes nothing and is left out.
// Unit: the body is in the file of 0x00AC92C0, whose neighbours operator+= and RemapIndex it calls and needs visible; the row is that file. Bytes unchanged.
#include "../src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_ComputeContraction_00ac92c0.cpp"
