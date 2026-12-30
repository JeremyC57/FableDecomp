// C3DMeshFileGroupChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the bone index and the (vertex, weight) blend list, merging repeated vertices
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABCC80, length 560 bytes (virtual, chunk reader slot, ret 0Ch).
// Callees: CDataInputStream::GetPosition (vtable slot 2) x2, CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0,
//          vector<C3DVertexBlend2>::_M_insert_overflow @ 0x00ABEB40 (push_back growth path),
//          CChunkedFileSuperChunk::ReadFromFile @ 0x00AA8830 (the base reader, given the bytes left).
// Shape: start = GetPosition(); BoneIndex; the list is cleared with the inline STLport erase(begin, end) (copy of
// the empty tail, then finish = first); count; per entry a ushort vertex index and a float weight -- when the
// list's last entry has the same vertex its weight is accumulated, otherwise the blend is push_back'ed
// (placement copy with the null test, or _M_insert_overflow(pos, x, __true_type, 1, true)); then the base reader
// with chunkSize - (GetPosition() - start).
// Layout: retail C3DMeshFileChunk base is 0x2c bytes (PDB 0x34, landed 0x00AA9BA0 / 0x00ABA170 model), so
// BoneIndex +0x2c and VertexList +0x30 as a 12-byte STLport vector (PDB header +0x34/+0x38 with a 16-byte CArray);
// the engine header is not used.
// Leaf: ?ReadFromFile@C3DMeshFileGroupChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"

class CChunkedFileLoader;
class CDataInputStream { public:
    virtual void v0(); virtual void v1();
    virtual unsigned long GetPosition();                  // slot 2 (+0x08)
    unsigned long m_position;              // +4
    long m_08;
    const unsigned char* m_pData;          // +0xC
    long m_10;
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
    FABLE_FORCEINLINE long ReadLong() { long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE unsigned long ReadULong() { unsigned long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE unsigned short ReadUShort() { unsigned short value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE float ReadFloat() { float value; Read(&value, sizeof(value)); return value; }
private:
    void ReadWithSrcChunkOverflow(unsigned char*, long);   // 0x00993CA0
};

class C3DVertexBlend2 { public:
    long VertexIndex;
    float Weight;
};
class CChunkedFileSuperChunk { public:
    virtual void v0();
    unsigned char _base_body[0x28];        // +0x04 .. +0x2b (retail C3DMeshFileChunk size 0x2c)
    virtual void ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader);   // 0x00AA8830
};
class C3DMeshFileGroupChunk : public CChunkedFileSuperChunk { public:
    long BoneIndex;                        // +0x2c (PDB +0x34)
    std::vector<C3DVertexBlend2> VertexList;         // +0x30
    virtual void ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader);
};


void C3DMeshFileGroupChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long start = in.GetPosition();
    BoneIndex = in.ReadLong();
    VertexList.clear();
    unsigned long count = in.ReadULong();
    for (unsigned long i = 0; i < count; ++i) {
        C3DVertexBlend2 blend;
        blend.VertexIndex = in.ReadUShort();
        blend.Weight = in.ReadFloat();
        if (!VertexList.empty() && VertexList.back().VertexIndex == blend.VertexIndex)
            VertexList.back().Weight += blend.Weight;
        else
            VertexList.push_back(blend);
    }
    unsigned long headerSize = in.GetPosition() - start;
    CChunkedFileSuperChunk::ReadFromFile(in, chunkSize - headerSize, loader);
}