// C3DMeshFileRootChunk::CountTriangles() const -- sum CountTriangles() over every SUBM sub-mesh chunk
// Leaf: ?CountTriangles@C3DMeshFileRootChunk@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A9B550, length 240 bytes.
// Callees: C3DMeshFileRootChunk::FindFirstSubMesh @ 0x00A9B030 (FindFirstSubChunkOfType("SUBM") cast, by value;
// catalog "C3DMeshFileSubMeshChunk::FindFirstBone"), FindNextSubMesh(const CCountedPointer&) @ 0x00A9B0C0 (by value;
// catalog "FindNextBone"; both defined in the unit owner), C3DMeshFileSubMeshChunk::CountTriangles @ 0x00ABC1B0, operator delete @ 0x00BFE9BC.
// Shape: the sub-mesh CCountedPointer local is reassigned from the by-value GetNext temporary each pass
// (inline operator= reads the source's count and object into locals first, then skips when the count blocks
// match, else releases, copies and add-refs; then the temporary's
// destructor re-reads its escaped count word); the frame is 8-byte aligned (`and esp,-8`).
// Option S thin row: the function is defined in the unit owner 0x00A9B030, included below; no code of its own.
#include "../src/compiled/00/a9/C3DMeshFileRootChunk_FindFirstSubMesh_00a9b030.cpp"
