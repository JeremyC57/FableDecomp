// C3DMeshFileSubMeshChunk::FindFirstPrimitive() const -- the first "PRIM" child as a counted pointer, null when there is none
// Leaf: ?FindFirstPrimitive@C3DMeshFileSubMeshChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFilePrimitiveChunk@@@@XZ
// Retail: Fable.exe @ 0x00ABA980; lib_3d_mesh_file_submesh.cpp lines 160 to 164 (FableWin.pdb).
// This file holds 9 functions of lib_3d_mesh_file_submesh.cpp in the order of their source lines:
//   0x00ABA980 lines 160 to 164 C3DMeshFileSubMeshChunk::FindFirstPrimitive() const
//   0x00ABAA10 lines 170 to 174 C3DMeshFileSubMeshChunk::FindNextPrimitive(previous) const
//   0x00ABC080 lines 220 to 229 C3DMeshFileSubMeshChunk::CountVertices() const
//   0x00ABC1B0 lines 235 to 249 C3DMeshFileSubMeshChunk::CountTriangles() const
//   0x00ABAFE0 lines 697 to 702 C3DMeshFilePrimitiveChunk::PeekVertices() const
//   0x00ABB300 lines 750 to 754 C3DMeshFilePrimitiveChunk::FindFirstTriangles() const
//   0x00ABB390 lines 760 to 764 C3DMeshFilePrimitiveChunk::FindNextTriangles(previous) const
//   0x00ABA360 lines 1004 to 1006 C3DMeshFileVerticesChunk::GetCount() const
//   0x00ABA370 lines 1125 to 1127 C3DMeshFileTrianglesChunk::GetCount() const
// The finders stand in the same file as the two counting functions, so these call them; GetCount of the vertices and of the triangles
// stands below them and is expanded in both.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK_COUNTS
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK_STATICCHUNKTYPE
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_STATICCHUNKTYPE
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_ACCESSORS
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"

CCountedPointer<const C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindFirstPrimitive() const
{
    CCountedPointer<const C3DMeshFilePrimitiveChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFilePrimitiveChunk::GetStaticChunkType()));
    return chunk;
}

CCountedPointer<const C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindNextPrimitive(const CCountedPointer<const C3DMeshFilePrimitiveChunk>& previous) const
{
    CCountedPointer<const C3DMeshFilePrimitiveChunk> chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}

unsigned long C3DMeshFileSubMeshChunk::CountVertices() const
{
    unsigned long count = 0;
    for (CCountedPointer<const C3DMeshFilePrimitiveChunk> primitive = FindFirstPrimitive(); primitive.Data; primitive = FindNextPrimitive(primitive))
        count += primitive->PeekVertices()->GetCount();
    return count;
}

unsigned long C3DMeshFileSubMeshChunk::CountTriangles() const
{
    unsigned long count = 0;
    CCountedPointer<const C3DMeshFilePrimitiveChunk> primitive = FindFirstPrimitive();
    while (primitive.Data) {
        CCountedPointer<const C3DMeshFileTrianglesChunk> triangles = primitive->FindFirstTriangles();
        while (triangles.Data) {
            count += triangles->GetCount();
            triangles = primitive->FindNextTriangles(triangles);
        }
        primitive = FindNextPrimitive(primitive);
    }
    return count;
}

CCountedPointer<const C3DMeshFileVerticesChunk> C3DMeshFilePrimitiveChunk::PeekVertices() const
{
    CCountedPointer<const C3DMeshFileVerticesChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileVerticesChunk::GetStaticChunkType()));
    return chunk;
}

CCountedPointer<const C3DMeshFileTrianglesChunk> C3DMeshFilePrimitiveChunk::FindFirstTriangles() const
{
    CCountedPointer<const C3DMeshFileTrianglesChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileTrianglesChunk::GetStaticChunkType()));
    return chunk;
}

CCountedPointer<const C3DMeshFileTrianglesChunk> C3DMeshFilePrimitiveChunk::FindNextTriangles(const CCountedPointer<const C3DMeshFileTrianglesChunk>& previous) const
{
    CCountedPointer<const C3DMeshFileTrianglesChunk> chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}

unsigned long C3DMeshFileVerticesChunk::GetCount() const
{
    return VertexList.empty() ? 0 : 7;
}

unsigned long C3DMeshFileTrianglesChunk::GetCount() const
{
    return TriangleList.size();
}
