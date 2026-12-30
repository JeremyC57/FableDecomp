// C3DPrimitive2::SaveBinary(CDataOutputStream&) const -- write the primitive header, static/animated blocks, the vertex buffer (format block + raw data), the index buffer and every cloth primitive
// Leaf: ?SaveBinary@C3DPrimitive2@@QAEXAAVCDataOutputStream@@@Z
// NF552 (2026-11-30; F548-5 / item 2, binder respell, R522-7 rename inside the row-local model): the CDataOutputStream model's 1-byte writer
//   0x00993E50 is WriteUBYTE, the landed self ?WriteUBYTE@CDataOutputStream@@QAEXE@Z (Ego_r.pdb / FableWin.pdb; was the stand-in
//   ?WriteUChar@CDataOutputStream@@QAEXE@Z, in no PDB set). Bytes unchanged.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A8FD40, 528 bytes (ret 4).
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0, Write3DVector 0x00993FD0, WriteFloat 0x00993EE0, WriteULong 0x00993EA0,
//   WriteBool 0x00993E30, WriteUChar 0x00993E50, WriteData (vtable slot 4), WriteBuffer 0x00996610 (compressed block),
//   CAnimatedBlock::SaveBinary 0x00A8E770, CVertexBufferWin32::Lock 0x00AC20A0 / Unlock 0x00AC20B0,
//   C3DPrimitive2::UploadToIndexBuffer 0x00A8F9E0, CIndexBuffer::Lock 0x00AC1FB0 / Unlock 0x00AC1F00,
//   C3DClothPrimitive::SaveBinary 0x00AC3B00.
// Layout: retail C3DPrimitive2 is 0xA0 bytes (PDB 0xAC: each CArray is 12 bytes, not 16), so everything from
// Data on sits 4 below its Ego_r.pdb offset: ClothPrimitives +0x20, VertexBuffer +0x30, IndexBuffer +0x34,
// StaticBlockCount +0x40, AnimatedBlockCount +0x48, VertexCount +0x58, IndexCount +0x60, InitFlags +0x68.
// Shape: the header fields go out in declaration order, the two block counts are written twice (header, then
// in front of their loops); the static-block loop steps a byte offset kept in the dead stream-argument slot;
// the repeat count is max(RepeatingMeshReps, 1); the vertex buffer's 32-byte compression params are block-copied
// to a local before the virtual WriteData.
#include "engine/C3DVector.h"
// NF149 (q4552 / q4559 / q4560): the vertex buffer is the shared retail CVertexBufferWin32 (engine/CVertexBufferWin32.h, which brings
// engine/CVertexCompressionParams.h; Ego_r.pdb + FableWin.pdb CVertexBufferBase::Lock / Unlock 0x00AC20A0 / 0x00AC20B0); was a local
// CVertexBufferWin32 model (binding ?Lock@CVertexBufferWin32@@QAEPAXKKK@Z / ?Unlock@CVertexBufferWin32@@QAEXXZ) and a local
// CVertexCompressionParams model.
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#include "engine/CVertexBufferWin32.h"

class CDataOutputStream { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void WriteData(const void* data, unsigned long size);   // slot 4 (+0x10)
    void WriteUBYTE(unsigned char value);               // 0x00993E50
    void WriteFloat(float value);                       // 0x00993EE0
    void Write3DVector(const C3DVector& value);         // 0x00993FD0
    void WriteCompressed(const void* data, long size);      // 0x00996610 (compressed block); NF299: PDB name, was WriteBuffer
public:
    void WriteEBOOL(bool);   // 0x00993E30
    void WriteSLONG(long);   // 0x00993EB0
    void WriteULONG(unsigned long);   // 0x00993EA0
};

class CIndexBuffer { public:
    unsigned char* Lock(unsigned long offset, unsigned long size, unsigned long flags);   // 0x00AC1FB0
    void Unlock();                                      // 0x00AC1F00
};
class C3DClothPrimitive { public:
    void SaveBinary(CDataOutputStream& out) const;      // 0x00AC3B00
};
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"

struct CStaticBlock {                                   // 0x20 bytes
    unsigned long StartIndex;                           // +0x00
    unsigned long PrimitiveCount;                       // +0x04
    bool DiffuseFlag;                                   // +0x08
    bool BumpFlag;                                      // +0x09
    unsigned char TextureStage;                         // +0x0A
    unsigned char _0b[0x11];
    long MaterialIndex;                                 // +0x1C
};
namespace N3DPrimitive { struct CAnimatedBlock {                                 // 0x30 bytes
    unsigned char _body[0x30];
    void SaveBinary(CDataOutputStream& out);      // 0x00A8E770
}; } using N3DPrimitive::CAnimatedBlock;

class C3DPrimitive2 { public:
    virtual void v00();
    long MaterialIndex;                                 // +0x04
    long RepeatingMeshReps;                             // +0x08
    C3DVector BoundingCenter;                           // +0x0C
    float BoundingRadius;                               // +0x18
    float AverageTextureStretch;                        // +0x1C
    CArray<CCountedPointer<C3DClothPrimitive> > ClothPrimitives;   // +0x20
    void* Data;                                         // +0x2C
    CVertexBufferWin32* VertexBuffer;                   // +0x30
    CIndexBuffer* IndexBuffer;                          // +0x34
    unsigned long VertexBufferStatus;                   // +0x38
    unsigned long IndexBufferStatus;                    // +0x3C
    unsigned long StaticBlockCount;                     // +0x40
    CStaticBlock* StaticBlocks;                         // +0x44
    unsigned long AnimatedBlockCount;                   // +0x48
    CAnimatedBlock* AnimatedBlocks;                     // +0x4C
    unsigned long AnimatedBlocksStatus;                 // +0x50
    unsigned long RepeatedBlocksStatus;                 // +0x54
    unsigned long VertexCount;                          // +0x58
    unsigned long TriangleCount;                        // +0x5C
    unsigned long IndexCount;                           // +0x60
    bool UploadedFlag;                                  // +0x64
    unsigned char VertexStreamFlags;                    // +0x65
    unsigned long InitFlags;                            // +0x68
    private: bool UploadToIndexBuffer(unsigned long flags); public:      // 0x00A8F9E0
    void SaveBinary(CDataOutputStream& out);
};

void C3DPrimitive2::SaveBinary(CDataOutputStream& out)
{
    out.WriteSLONG(MaterialIndex);
    out.WriteSLONG(RepeatingMeshReps);
    out.Write3DVector(BoundingCenter);
    out.WriteFloat(BoundingRadius);
    out.WriteFloat(AverageTextureStretch);
    out.WriteULONG(StaticBlockCount);
    out.WriteULONG(AnimatedBlockCount);
    out.WriteULONG(VertexCount);
    out.WriteULONG(TriangleCount);
    out.WriteULONG(IndexCount);
    out.WriteULONG(InitFlags);
    out.WriteULONG(StaticBlockCount);
    out.WriteULONG(AnimatedBlockCount);
    for (unsigned long i = 0; i < StaticBlockCount; ++i) {
        const CStaticBlock& block = StaticBlocks[i];
        out.WriteULONG(block.StartIndex);
        out.WriteULONG(block.PrimitiveCount);
        out.WriteEBOOL(block.DiffuseFlag);
        out.WriteUBYTE(block.TextureStage);
        out.WriteEBOOL(block.BumpFlag);
        out.WriteSLONG(block.MaterialIndex);
    }
    for (unsigned long j = 0; j < AnimatedBlockCount; ++j)
        AnimatedBlocks[j].SaveBinary(out);

    long reps = RepeatingMeshReps;
    if (reps <= 1)
        reps = 1;

    CVertexBufferWin32* vb = VertexBuffer;
    CVertexCompressionParams params = vb->CompressionParams;
    out.WriteData(&params, sizeof(params));
    out.WriteULONG(vb->Stride);
    out.WriteULONG(vb->Type);
    void* vertices = vb->Lock(0, 0, 0);
    out.WriteCompressed(vertices, vb->Length);
    vb->Unlock();

    UploadToIndexBuffer(0);
    CIndexBuffer* ib = IndexBuffer;
    unsigned char* indices = ib->Lock(0, 0, 0);
    out.WriteCompressed(indices, IndexCount * reps * sizeof(unsigned short));
    ib->Unlock();

    unsigned long clothCount = ClothPrimitives.size();
    out.WriteULONG(clothCount);
    for (unsigned long c = 0; c < clothCount; ++c)
        ClothPrimitives[c].Data->SaveBinary(out);
}