// Leaf: ?FindNextSubMesh@C3DMeshFileRootChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileSubMeshChunk@@@@ABV2@@Z
// Option S unit for C3DMeshFileRootChunk: owner 0x00A9B030 FindFirstSubMesh() const, thin rows 0x00A9B0C0 FindNextSubMesh() const,
// 0x00A9B460 CountVertices and 0x00A9B550 CountTriangles (one class, one object, PDB member order).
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
