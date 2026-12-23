// CWaterSeaGenerator::LoadSea(CMemoryDataInputStream* stream, CVertexBufferWin32* vertexBuffer, long* vertexCount, CIndexBuffer* indexBuffer, long* polyCount) -- load the background sea mesh: drop both buffers, read the vertex and index counts, then create each buffer and range-decompress its compressed block straight into the locked memory (12-byte vertices, 16-bit indices)
// Leaf: ?LoadSea@CWaterSeaGenerator@@QAEXAAVCMemoryDataInputStream@@AAVCVertexBufferWin32@@AAJAAVCIndexBuffer@@2@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE91E0, length 655 bytes, `ret 0x14` (this unused).
// Callees: CVertexBufferWin32::Uninitialise 0x00A63200 / Initialise 0x00A63150 / Lock 0x00AC20A0 / Unlock 0x00AC20B0;
//   CIndexBuffer::Uninitialise 0x00AC1EE0 / Initialise 0x00AC1F70 / Lock 0x00AC1FB0 / Unlock 0x00AC1F00; resource manager
//   @ 0x01436E98: GetVertexBufferUsage 0x00B3B030, GetIndexBufferUsage 0x00B3B060, the pool getter 0x00B3B0A0 (returns 1);
//   CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, SetPositionAssumeWithinSourceChunk 0x00993C10,
//   CRangeCompressor::Decompress 0x00F39ED0. Caller: the landed CEngineWaterRenderer::LoadSea 0x00B6D420.
// Layout: the landed CEngineWaterRenderer::LoadCompressedBuffer 0x00B6D940 stream model (PDB CDataInputStream offsets,
//   virtual GetPosition slot 2), reused verbatim; the generator itself holds no state used here.
// Shape: that function twice over (vertex block, then index block) with one function-scope range compressor; the counts
//   are written through the out-pointers and re-read from them.
// Naming (NF491 sr491): self ?LoadSea@CWaterSeaGenerator@@QAEXPAVCMemoryDataInputStream@@PAVCVertexBufferWin32@@PAJPAVCIndexBuffer@@2@Z -> ?LoadSea@CWaterSeaGenerator@@QAEXAAVCMemoryDataInputStream@@AAVCVertexBufferWin32@@AAJAAVCIndexBuffer@@2@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// Naming (NF491 sr491): self ?LoadSea@CWaterSeaGenerator@@QAEXPAVCMemoryDataInputStream@@PAVCVertexBufferWin32@@PAJPAVCIndexBuffer@@2@Z -> ?LoadSea@CWaterSeaGenerator@@QAEXAAVCMemoryDataInputStream@@AAVCVertexBufferWin32@@AAJAAVCIndexBuffer@@2@Z (ptr2ref p1; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// Naming (NF491 sr491): self ?LoadSea@CWaterSeaGenerator@@QAEXPAVCMemoryDataInputStream@@PAVCVertexBufferWin32@@PAJPAVCIndexBuffer@@2@Z -> ?LoadSea@CWaterSeaGenerator@@QAEXAAVCMemoryDataInputStream@@AAVCVertexBufferWin32@@AAJAAVCIndexBuffer@@2@Z (ptr2ref p2; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// Naming (NF491 sr491): self ?LoadSea@CWaterSeaGenerator@@QAEXPAVCMemoryDataInputStream@@PAVCVertexBufferWin32@@PAJPAVCIndexBuffer@@2@Z -> ?LoadSea@CWaterSeaGenerator@@QAEXAAVCMemoryDataInputStream@@AAVCVertexBufferWin32@@AAJAAVCIndexBuffer@@2@Z (ptr2ref p3; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// Naming (NF491 sr491): self ?LoadSea@CWaterSeaGenerator@@QAEXPAVCMemoryDataInputStream@@PAVCVertexBufferWin32@@PAJPAVCIndexBuffer@@2@Z -> ?LoadSea@CWaterSeaGenerator@@QAEXAAVCMemoryDataInputStream@@AAVCVertexBufferWin32@@AAJAAVCIndexBuffer@@2@Z (ptr2ref p4; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

class CDataInputStream {                                // Ego_r.pdb, 24 bytes
public:
    virtual void v00();
    virtual void v01();
    virtual unsigned long GetPosition();                // slot 2
protected:
    unsigned long StreamPos;                            // +0x04
    long StreamSize;                                    // +0x08
    const unsigned char* CurrentSourcePtr;              // +0x0c
    unsigned long SourceChunkStreamPos;                 // +0x10
    long SourceChunkBytesRemaining;                     // +0x14
    void SetPositionAssumeWithinSourceChunk(unsigned long position);  // 0x00993C10 (protected: Ego_r IAE)
public:
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 p) { return p >= 0 && p <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* dst, long size)
    {
        __int64 np = (__int64)(StreamPos + size);
        if (!IsValidPosition(np))
            return;
        if (SourceChunkBytesRemaining >= size) {
            memcpy(dst, CurrentSourcePtr, size);
            CurrentSourcePtr += size;
            SourceChunkBytesRemaining -= size;
            StreamPos += size;
        } else {
            ReadWithSrcChunkOverflow((unsigned char*)dst, size);
        }
    }
    FABLE_FORCEINLINE long ReadLong()
    {
        long value;
        Read(&value, 4);
        return value;
    }
private:
    void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);   // 0x00993CA0 (private: Ego_r ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z)
};
class CMemoryDataInputStream : public CDataInputStream {
    const unsigned char* StreamSource;                  // +0x18
public:
    FABLE_FORCEINLINE const unsigned char* GetDataAndSkip(long size)
    {
        unsigned long position = GetPosition();
        __int64 np = (__int64)(position + size);
        const unsigned char* data;
        if (IsValidPosition(np)) {
            data = StreamSource + position;
            SetPositionAssumeWithinSourceChunk(position + size);
        } else {
            data = 0;
        }
        return data;
    }
};

// NF149 (q4552 / q4555..q4560): the buffers are the shared retail classes (engine/CVertexBufferWin32.h, engine/CIndexBuffer.h; Ego_r.pdb +
// FableWin.pdb CVertexBufferBase::Lock / Unlock 0x00AC20A0 / 0x00AC20B0, CIndexBuffer::Lock / Unlock 0x00AC1FB0 / 0x00AC1F00) with the
// shared buffer enums; were declaration-only local CVertexBufferWin32 / CIndexBuffer models (binding ?Lock@CVertexBufferWin32@@... /
// ?Unlock@CVertexBufferWin32@@QAEXXZ for the vertex buffer).
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#include "engine/EVertexType.h"
#include "engine/EVertexBufferPool.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EIndexBufferPool.h"
#include "engine/EPrimitiveType.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"


class CEngineResourceManager { public:
    unsigned long GetVertexBufferUsage();          // 0x00B3B030
    unsigned long GetIndexBufferUsage();           // 0x00B3B060
    // nf149 landing (NF152 NAME_FIXES, q4563): Ego_r.pdb 0x009D96D0 + FableWin.pdb 0x02DD4440 ?GetIndexBufferMemPool@CEngineResourceManager@@QAE?AW4EIndexBufferPool@@XZ.
    EIndexBufferPool GetIndexBufferMemPool();      // 0x00B3B0A0 (returns IB_POOL_MANAGED)
};
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

struct CRangeCompressor {
    void Decompress(const unsigned char* source, long count, long stride, void* destination);   // 0x00F39ED0
};

class CWaterSeaGenerator { public:
    long m_state;
    void LoadSea(CMemoryDataInputStream& stream, CVertexBufferWin32& vertexBuffer, long& vertexCount,
                 CIndexBuffer& indexBuffer, long& polyCount);
};

void CWaterSeaGenerator::LoadSea(CMemoryDataInputStream& stream, CVertexBufferWin32& vertexBuffer, long& vertexCount,
                                 CIndexBuffer& indexBuffer, long& polyCount)
{
    CRangeCompressor compressor;
    vertexBuffer.Uninitialise();
    indexBuffer.Uninitialise();
    vertexCount = stream.ReadLong();
    polyCount = stream.ReadLong();
    if (vertexCount) {
        vertexBuffer.Initialise(VERTEX_NULL, vertexCount, 0xc, NEngineInternal::GPResourceManager->GetVertexBufferUsage(), VB_POOL_MANAGED);
        unsigned char* data = vertexBuffer.Lock(0, 0, 0);
        long compressedSize = stream.ReadLong();
        if (compressedSize > 0)
            compressor.Decompress(stream.GetDataAndSkip(compressedSize), vertexCount, 0xc, data);
        vertexBuffer.Unlock();
    }
    if (polyCount) {
        indexBuffer.Initialise(polyCount * 2, NEngineInternal::GPResourceManager->GetIndexBufferUsage(), IB_FORMAT_16,
                                NEngineInternal::GPResourceManager->GetIndexBufferMemPool(), PT_TRIANGLE_STRIP);
        unsigned char* data = indexBuffer.Lock(0, 0, 0);
        long compressedSize = stream.ReadLong();
        if (compressedSize > 0)
            compressor.Decompress(stream.GetDataAndSkip(compressedSize), polyCount, 2, data);
        indexBuffer.Unlock();
    }
}