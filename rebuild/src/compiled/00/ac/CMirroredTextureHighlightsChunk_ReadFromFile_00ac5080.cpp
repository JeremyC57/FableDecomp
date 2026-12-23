// CMirroredTextureHighlightsChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the index count, size TriangleVertexIndexList, then one unsigned long per index
// Leaf: ?ReadFromFile@CMirroredTextureHighlightsChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC5080, 233 bytes (`ret 0Ch`, virtual).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0; CArray<unsigned long>::resize(n, const unsigned long&)
// 0x00464931 (manifest label "push_back" is wrong; landed family shape).
// Layout: engine/CMirroredTextureHighlightsChunk.h puts TriangleVertexIndexList (CArray<unsigned long>) at +0x10 behind the
// 0x10 CChunkedFileChunk base, but flattens the vptr into a member and gives the CArray the PDB's 0x10 bytes; retail CArray
// is begin/end/capacity (12 bytes), so this local model keeps the header's offset with the retail CArray.
// Shape: the twin of the landed C3DAnimFileBoneMaskChunk::ReadFromFile 0x00AB0790 with 4-byte elements: an inlined by-value
// ReadULong() for the count (ebx), `resize(count, 0)` with the zero temporary in the dead stream-argument slot, then a loop
// of inlined ReadULong() reads stored through `*(begin() + i)`; the array address is kept in the frame.
// NF48 (round 7): CArray<unsigned long> is the shared engine/CArray.h (a public STLport 4.6.2 std::vector<unsigned long>,
// a local begin/end/capacity model before); resize(n, const unsigned long&) is vector<unsigned long>::resize 0x00464931
// (?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z), kept out of line by FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // only declared here: vector::resize 0x00464931
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CArray.h"
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CChunkedFileLoader;
// CDataInputStream (retail CMemoryDataInputStream layout, as in the landed 0x00701990 / 0x007AD7F0):
// +4 read position, +0xC current chunk read pointer, +0x14 bytes left in the chunk.
class CDataInputStream { public:
    virtual void v0(); virtual void v1();
    virtual unsigned long GetPosition();               // slot 2 (+0x08)
    unsigned long m_position;              // +4
    long StreamSize;
    const unsigned char* m_pData;          // +0xC
    long SourceChunkStreamPos;
    long m_remaining;                      // +0x14
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(m_position + size);
        if (!IsValidPosition(newPosition))
            return;
        if (m_remaining >= size) {
            memcpy(buffer, m_pData, size);
            m_pData += size;
            m_remaining -= size;
            m_position += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
    // The typed readers return by value: their locals live in dead argument slots, and an unused result
    // (a skipped version word) loses its fast-path copy entirely.
    FABLE_FORCEINLINE unsigned long ReadULong() { unsigned long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE long ReadLong() { long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE float ReadFloat() { float value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE bool ReadBool() { unsigned char value; Read(&value, sizeof(value)); return value != 0; }
private:
    void ReadWithSrcChunkOverflow(unsigned char*, long);   // 0x00993CA0
};


class CMirroredTextureHighlightsChunk { public:
    virtual void v0();
    unsigned char _base_body[0x0c];        // CChunkedFileChunk: ChunkType[5] + pad + Parent
    CArray<unsigned long> TriangleVertexIndexList;      // +0x10
    virtual void ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader);
};

void CMirroredTextureHighlightsChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long count = in.ReadULong();
    TriangleVertexIndexList.resize(count, 0);
    for (unsigned long i = 0; i < count; ++i)
        TriangleVertexIndexList[i] = in.ReadULong();
}