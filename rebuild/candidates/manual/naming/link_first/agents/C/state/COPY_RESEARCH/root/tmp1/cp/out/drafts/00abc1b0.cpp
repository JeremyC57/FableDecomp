// C3DMeshFileSubMeshChunk::CountTriangles() const -- total triangle count over every TRIS chunk of every primitive of the sub mesh
// Leaf: CountTriangles@C3DMeshFileSubMeshChunk
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail @ 0x00ABC1B0, 438 bytes (`ret`, unsigned long in eax; 8-byte aligned frame).
// Callees: C3DMeshFileSubMeshChunk::FindFirstPrimitive() const 0x00ABA980 / FindNextPrimitive(const CCountedPointer&)
//   const 0x00ABAA10, C3DMeshFilePrimitiveChunk::FindFirstTriangles() const 0x00ABB300 ("TRIS") / FindNextTriangles(const
//   CCountedPointer&) const 0x00ABB390 (all four labelled FindFirstBone/FindNextBone in the manifest: propagated),
//   CChunkedFileSuperChunk::FindFirstSubChunkOfType 0x00AA7F40 / FindNextSubChunk 0x00AA7FF0 (called by the stand-ins),
//   operator delete 0x00BFE9BC.
// Shape: two nested counted-pointer for-loops; each pass adds TriangleList.size() (6-byte C3DTriangle2: the
// `imul 2AAAAAABh` divide by 6). The four finders are same-TU callees: stand-in bodies sit above under
// auto_inline(off) as in the landed sibling CountVertices 0x00ABC080, so the inner pointer stays in edi/ebx.
// Layout: Ego_r.pdb C3DMeshFileTrianglesChunk TriangleList +0x34 -> retail +0x2c (C3DMeshFileChunk base 0x2c, not 0x34).
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"
class C3DTriangle2 { public: unsigned short Index[3]; };

class CChunkedFileChunk {
public:
    virtual ~CChunkedFileChunk();
};
class CChunkedFileSuperChunk : public CChunkedFileChunk {
public:
    const CCountedPointer<CChunkedFileChunk> FindFirstSubChunkOfType(const char* type) const;    // 0x00AA7F40
    const CCountedPointer<CChunkedFileChunk> FindNextSubChunkOfType(const CCountedPointer<const CChunkedFileChunk>& previous) const;   // 0x00AA7FF0
};

class C3DMeshFileTrianglesChunk : public CChunkedFileChunk {
public:
    static const char* FABLE_FASTCALL GetStaticChunkType() { return "TRIS"; }   // literal @ 0x0129DF28
    unsigned char _base_body[0x28];        // C3DMeshFileChunk (retail 0x2c)
    CArray<C3DTriangle2> TriangleList;     // +0x2c
};

class C3DMeshFilePrimitiveChunk : public CChunkedFileSuperChunk {
public:
    static const char* FABLE_FASTCALL GetStaticChunkType() { return "PRIM"; }   // literal @ 0x0129DEE4
    CCountedPointer<const C3DMeshFileTrianglesChunk> FindFirstTriangles() const;   // 0x00ABB300
    CCountedPointer<const C3DMeshFileTrianglesChunk> FindNextTriangles(const CCountedPointer<const C3DMeshFileTrianglesChunk>& previous) const;   // 0x00ABB390
};

class C3DMeshFileSubMeshChunk : public CChunkedFileSuperChunk {
public:
    CCountedPointer<const C3DMeshFilePrimitiveChunk> FindFirstPrimitive() const;   // 0x00ABA980
    CCountedPointer<const C3DMeshFilePrimitiveChunk> FindNextPrimitive(const CCountedPointer<const C3DMeshFilePrimitiveChunk>& previous) const;   // 0x00ABAA10
    unsigned long CountTriangles() const;
};

// The four finders are same-TU callees: the bodies are those of their own rows, kept out of line.
#pragma auto_inline(off)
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
#pragma auto_inline(on)

unsigned long C3DMeshFileSubMeshChunk::CountTriangles() const
{
    unsigned long count = 0;
    CCountedPointer<const C3DMeshFilePrimitiveChunk> primitive = FindFirstPrimitive();
    while (!primitive.IsNull()) {
        CCountedPointer<const C3DMeshFileTrianglesChunk> triangles = primitive->FindFirstTriangles();
        while (!triangles.IsNull()) {
            count += triangles->TriangleList.size();
            triangles = primitive->FindNextTriangles(triangles);
        }
        primitive = FindNextPrimitive(primitive);
    }
    return count;
}
