// C3DMeshFileHelperPointChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read Position, SubMeshIndex, BoneIndex and Name, then the sub-chunks
// Leaf: ?ReadFromFile@C3DMeshFileHelperPointChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail @ 0x00AA9BA0, 512 bytes (virtual, slot 7, ret 0Ch).
// Callees: CDataInputStream::GetPosition (vtable slot 2), CDataInputStream::ReadNullTerminatedString (vtable slot 6,
//   hidden CCharString result), CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CCharString::operator= 0x0099EFB0,
//   ~CCharString 0x0099EAE0, CChunkedFileSuperChunk::ReadFromFile 0x00AA8830 (base reader, given the bytes left).
// Shape: five inlined 4-byte stream reads through by-value ReadFloat()/ReadLong() helpers (their value lives in the
// dead stream-argument slot), the name through the stream's virtual string reader (its temporary reuses that same
// slot), then the base call with chunkSize - (GetPosition() - start) -- the stream model of the landed 0x00AA5370.
// Layout: retail C3DMeshFileChunk base is 0x2c bytes (PDB header 0x34); Position +0x2c, SubMeshIndex +0x38,
// BoneIndex +0x3c, Name +0x40 (same model as the landed ctor 0x00AA9B20), so the engine header is not used.
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CChunkedFileLoader;
class CCharString { public:
    void* m_pStringData;
    ~CCharString();                                       // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);     // 0x0099EFB0
};

class CDataInputStream { public:
    virtual void v0(); virtual void v1();
    virtual unsigned long GetPosition();                  // slot 2 (+0x08)
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual CCharString ReadNullTerminatedString();       // slot 6 (+0x18)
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
    FABLE_FORCEINLINE long ReadLong() { long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE float ReadFloat() { float value; Read(&value, sizeof(value)); return value; }
private:
    void ReadWithSrcChunkOverflow(unsigned char*, long);   // 0x00993CA0
};

class CChunkedFileSuperChunk { public:
    virtual void v0();
    unsigned char _base_body[0x28];        // +0x04 .. +0x2b (retail C3DMeshFileChunk size 0x2c)
    virtual void ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader);   // 0x00AA8830
};

#include "engine/C3DVector.h"
class C3DMeshFileHelperPointChunk : public CChunkedFileSuperChunk { public:
    C3DVector Position;                    // +0x2c (PDB +0x34)
    long SubMeshIndex;                     // +0x38
    long BoneIndex;                        // +0x3c
    CCharString Name;                      // +0x40
    virtual void ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader);
};

void C3DMeshFileHelperPointChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long start = in.GetPosition();
    Position.X = in.ReadFloat();
    Position.Y = in.ReadFloat();
    Position.Z = in.ReadFloat();
    SubMeshIndex = in.ReadLong();
    BoneIndex = in.ReadLong();
    Name = in.ReadNullTerminatedString();
    unsigned long headerSize = in.GetPosition() - start;
    CChunkedFileSuperChunk::ReadFromFile(in, chunkSize - headerSize, loader);
}