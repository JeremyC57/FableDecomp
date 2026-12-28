// C3DMeshFileSubMeshChunk::CountVertices() const -- total vertex count over the sub mesh's primitives (each primitive's VERT chunk list size)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC080, 294 bytes (`ret`, unsigned long in eax).
// Ego_r.pdb: ?CountVertices@C3DMeshFileSubMeshChunk@@QBEKXZ.
// Callees: C3DMeshFileSubMeshChunk::FindFirstPrimitive() const 0x00ABA980 and FindNextPrimitive(const
// CCountedPointer<const C3DMeshFilePrimitiveChunk>&) const 0x00ABAA10, C3DMeshFilePrimitiveChunk::PeekVertices() const
// 0x00ABAFE0 (all three labelled "C3DMeshFileSubMeshChunk::FindFirstBone/FindNextBone" in the manifest: propagated),
// operator delete 0x00BFE9BC. Same TU: the bodies of the two finders are those of their own rows (over
// FindFirstSubChunkOfType 0x00AA7F40 and FindNextSubChunkOfType 0x00AA7FF0).
// Shape: `for (p = FindFirstPrimitive(); p; p = FindNextPrimitive(p)) count += p->PeekVertices()->VertexList.size();`
// with the zeroing counted-pointer dtor (its zero stores scheduled into the next call's argument setup).
// Layout: Ego_r.pdb C3DMeshFileVerticesChunk VertexList +0x10 (CArray<C3DVertex2>, 32-byte elements, retail 12-byte vector).
// Leaf: ?CountVertices@C3DMeshFileSubMeshChunk@@QBEKXZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"
class C3DVertex2 { public: unsigned char _body[0x20]; };

class CChunkedFileChunk {
public:
    virtual ~CChunkedFileChunk();
};
class CChunkedFileSuperChunk : public CChunkedFileChunk {
public:
    const CCountedPointer<CChunkedFileChunk> FindFirstSubChunkOfType(const char* type) const;    // 0x00AA7F40
    const CCountedPointer<CChunkedFileChunk> FindNextSubChunkOfType(const CCountedPointer<const CChunkedFileChunk>& previous) const;   // 0x00AA7FF0
};

class C3DMeshFileVerticesChunk : public CChunkedFileChunk {
public:
    unsigned char _base_body[0x0c];        // C3DMeshFileChunk (retail 0x10)
    CArray<C3DVertex2> VertexList;         // +0x10
};

class C3DMeshFilePrimitiveChunk : public CChunkedFileSuperChunk {
public:
    static const char* FABLE_FASTCALL GetStaticChunkType() { return "PRIM"; }   // literal @ 0x0129DEE4
    CCountedPointer<const C3DMeshFileVerticesChunk> PeekVertices() const;   // 0x00ABAFE0
};

class C3DMeshFileSubMeshChunk : public CChunkedFileSuperChunk {
public:
    CCountedPointer<const C3DMeshFilePrimitiveChunk> FindFirstPrimitive() const;   // 0x00ABA980
    CCountedPointer<const C3DMeshFilePrimitiveChunk> FindNextPrimitive(const CCountedPointer<const C3DMeshFilePrimitiveChunk>& previous) const;   // 0x00ABAA10
    unsigned long CountVertices() const;
};

// The two finders are same-TU callees: the bodies are those of their own rows.
inline CCountedPointer<const C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindFirstPrimitive() const
{
    CCountedPointer<const C3DMeshFilePrimitiveChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFilePrimitiveChunk::GetStaticChunkType()));
    return chunk;
}
inline CCountedPointer<const C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindNextPrimitive(const CCountedPointer<const C3DMeshFilePrimitiveChunk>& previous) const
{
    CCountedPointer<const C3DMeshFilePrimitiveChunk> chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}

unsigned long C3DMeshFileSubMeshChunk::CountVertices() const
{
    unsigned long count = 0;
    for (CCountedPointer<const C3DMeshFilePrimitiveChunk> primitive = FindFirstPrimitive(); !primitive.IsNull(); primitive = FindNextPrimitive(primitive))
        count += primitive->PeekVertices()->VertexList.size();
    return count;
}