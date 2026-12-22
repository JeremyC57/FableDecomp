// C3DMeshFileRootChunk::FindFirstSubMesh() const -- the const first sub-chunk of type "SUBM" (C3DMeshFileSubMeshChunk) as a counted pointer: FindFirstSubChunkOfType's by-value result static-cast into a fresh pointer, returned by value
// Leaf: ?FindFirstSubMesh@C3DMeshFileRootChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileSubMeshChunk@@@@XZ
// Unit (Option S): this file also defines FindNextSubMesh() const 0x00A9B0C0, CountVertices() const 0x00A9B460 and CountTriangles() const 0x00A9B550, in the PDB member order;
//   their rows are thin and include it. Both counters keep the counted pointer's words in ebx/edi across the FindNextSubMesh call, which VC7.1 does only when it has seen the bodies of the two finders.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A9B030, 144 bytes, thiscall `ret 4` (hidden result); `this` stays in ecx for the call.
// Identity: the pushed literal "SUBM" @ 0x0129E06C is C3DMeshFileSubMeshChunk's chunk type (its constructor passes it); the mesh root TU (CountTriangles 0x00A9B550 calls the const pair) places the const getter of that sub-chunk in C3DMeshFileRootChunk, and the callee is the const (QBE) FindFirstSubChunkOfType. The PDB name sets hold the mangled name above.
//   Family F004 (57 byte-identical bodies): the manifest label (C3DMeshFileSubMeshChunk::FindFirstBone) is propagated.
// Callees: CChunkedFileSuperChunk::FindFirstSubChunkOfType(const char*) const @ 0x00AA7F40 (QBE, const; the Ego_r order QBE FindFirst, QBE FindNext,
//   QAE FindFirst, QAE FindNext matches retail 0x00AA7F40 / 0x00AA7FF0 / 0x00AA80E0 / 0x00AA8190), the count block's DeleteFunc
//   (`call [Info+4]`, Data in ecx), operator delete @ 0x00BFE9BC.
// Layout: CCountedPointer<T> {Data +0, Info +4}; count block {RefCount +0, DeleteFunc +4, Data +8}.
// Shape: `chunk; chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileSubMeshChunk::GetStaticChunkType())); return chunk;` (the landed C3DMeshFile::GetRoot 0x00AD1E80 shape):
//   the by-value temporary from the lookup, ShareData's `Info != info` test against the empty local (`xor`ed register pair), its add-ref, the temporary's
//   release, the copy into the hidden result (no NRVO in VC7.1) and the local's release (the add-ref and release fold into
//   `inc ; mov ; dec`). The counted pointer's destructor zeroes both words after the release (as the out-of-line
//   0x00CE1000 does); VC7.1 drops those stores as dead.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK_COUNTS
#define FABLE_RETAIL_C3DMESHFILEROOTCHUNK_COUNTS
#include "engine/CCountedPointer.h"
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFileRootChunk.h"

CCountedPointer<const C3DMeshFileSubMeshChunk> C3DMeshFileRootChunk::FindFirstSubMesh() const
{
    CCountedPointer<const C3DMeshFileSubMeshChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileSubMeshChunk::GetStaticChunkType()));
    return chunk;
}

CCountedPointer<const C3DMeshFileSubMeshChunk> C3DMeshFileRootChunk::FindNextSubMesh(const CCountedPointer<const C3DMeshFileSubMeshChunk>& previous) const
{
    CCountedPointer<const C3DMeshFileSubMeshChunk> chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}

unsigned long C3DMeshFileRootChunk::CountVertices() const
{
    unsigned long total = 0;
    CCountedPointer<const C3DMeshFileSubMeshChunk> submesh = FindFirstSubMesh();
    while (!submesh.IsNull()) {
        total += submesh->CountVertices();
        submesh = FindNextSubMesh(submesh);
    }
    return total;
}

unsigned long C3DMeshFileRootChunk::CountTriangles() const
{
    unsigned long total = 0;
    CCountedPointer<const C3DMeshFileSubMeshChunk> submesh = FindFirstSubMesh();
    while (!submesh.IsNull()) {
        total += submesh->CountTriangles();
        submesh = FindNextSubMesh(submesh);
    }
    return total;
}
