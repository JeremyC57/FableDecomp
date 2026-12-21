// QuadricOptimiserInternals::CVertexPairContraction::ContainsAllVertices(const CIndexList& vertices) -- true when every index in the list
//   is one of this contraction's sub-contraction vertices
// Leaf: ?ContainsAllVertices@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NABVCIndexList@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC7A90, 104 bytes (`ret 4`, +8 int3 padding).
// Identity: Ego_r.pdb / FableWin.pdb ?ContainsAllVertices@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NABVCIndexList@2@@Z; its
//   callee 0x00AC7990 is ?HasVertex@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NK@Z. The manifest labels are forge autonames.
// TU: Option S, one retail compiland with HasVertex 0x00AC7990 (both PDBs list the two in one object; retail calls HasVertex with ecx
//   never reloaded, which VC7.1 does only against a same-TU non-inline body). The body is in the owner row below; this row adds no code.
//   Was a local model (CArray / set node / iterator stand-ins) that defined HasVertex strongly under `#pragma auto_inline(off)`.
#include "../src/compiled/00/ac/QuadricOptimiserInternalsCVertexPairContraction_HasVertex_00ac7990.cpp"
