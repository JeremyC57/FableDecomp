// C3DMeshFileRootChunk::FindNextSubMesh(const CCountedPointer<const C3DMeshFileSubMeshChunk>& previous) const -- the const next C3DMeshFileSubMeshChunk after `previous` (same chunk type) as a counted pointer: `previous` converted to a CCountedPointer<const CChunkedFileChunk> temporary, FindNextSubChunkOfType's by-value result static-cast into a fresh pointer, returned by value
// Leaf: ?FindNextSubMesh@C3DMeshFileRootChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileSubMeshChunk@@@@ABV2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A9B0C0, 224 bytes, thiscall `ret 8` (hidden result + previous); `this` stays in ecx for the call.
// Identity: no literal in the body (the type comes from `previous`); it sits right after its FindFirst twin 0x00A9B030 of the same constness in the mesh root TU (CountTriangles 0x00A9B550 calls the const pair) (Ego_r order FindFirstX, FindNextX per constness), and the callee is the const (QBE) FindNextSubChunkOfType. The PDB name sets hold the mangled name above.
//   Family F006 (33 byte-identical bodies): the manifest label (C3DMeshFileSubMeshChunk::FindNextBone) is propagated.
// Callees: CChunkedFileSuperChunk::FindNextSubChunkOfType(const CCountedPointer<const CChunkedFileChunk>&) const @ 0x00AA7FF0 (QBE, const; the Ego_r order QBE FindFirst, QBE FindNext,
//   QAE FindFirst, QAE FindNext matches retail 0x00AA7F40 / 0x00AA7FF0 / 0x00AA80E0 / 0x00AA8190), the count block's DeleteFunc
//   (`call [Info+4]`, Data in ecx), operator delete @ 0x00BFE9BC.
// Layout: CCountedPointer<T> {Data +0, Info +4}; count block {RefCount +0, DeleteFunc +4, Data +8}.
// Shape: `chunk; chunk.SetStaticCast(FindNextSubChunkOfType(previous)); return chunk;` (the landed C3DMeshFile::GetRoot 0x00AD1E80 shape):
//   the converted `previous` temporary (template converting constructor, add-ref), the by-value temporary from the lookup, ShareData's `Info != info` test against the empty local (`xor`ed register pair), its add-ref, the temporary's
//   release, the copy into the hidden result (no NRVO in VC7.1) and the local's release (the add-ref and release fold into
//   `inc ; mov ; dec`). The counted pointer's destructor zeroes both words after the release (as the out-of-line
//   0x00CE1000 does); VC7.1 drops those stores as dead except for the lookup temporary, whose zero stores survive because the converted argument's release (a call) follows them.
// Option S thin row: the function is defined in the unit owner 0x00A9B030, included below; no code of its own.
#include "../src/compiled/00/a9/C3DMeshFileRootChunk_FindFirstSubMesh_00a9b030.cpp"
