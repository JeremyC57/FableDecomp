// C3DPrimitive2::LoadVertexBuffer(CMemoryDataInputStream&, unsigned long, unsigned long, unsigned long, CVertexCompressionParams&) -- read the vertices into the vertex buffer; another format than the file's goes through a buffer and is converted
// Leaf: ?LoadVertexBuffer@C3DPrimitive2@@AAEXAAVCMemoryDataInputStream@@KKKAAVCVertexCompressionParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A91560, 211 bytes.
// Callees: Lock, CArray<unsigned char>(size) 0x00520670, CMemoryDataInputStream::ReadCompressed (virtual), ConvertAnimatedVBFormat 0x00A90FC0, ConvertStaticVBFormat 0x00A91390, free 0x00BFEA14, Unlock.
#define FABLE_RETAIL_C3DPRIMITIVE2_VBFORMAT_ONE
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADBINARY_PASS27
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#define FABLE_RETAIL_CANIMATEDBLOCK_DATA
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE
#include "engine/EPrimitiveType.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EIndexBufferPool.h"
#include "engine/EVertexType.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CVertexCompressionParams.h"
#include "engine/CIndexBuffer.h"
#include "engine/C3DPrimitive2.h"
void C3DPrimitive2::LoadVertexBuffer(CMemoryDataInputStream& is, unsigned long, unsigned long vertex_size, unsigned long file_flags,
                                     CVertexCompressionParams& params)
{
    long reps = RepeatingMeshReps;
    if (reps <= 1)
        reps = 1;
    unsigned long vertex_count = VertexCount * reps;
    unsigned long byte_count = vertex_count * vertex_size;
    void* dest = VertexBuffer->Lock(0, 0, 0);
    if (file_flags != InitFlags && RepeatingMeshReps <= 0) {
        CArray<unsigned char> buffer(byte_count);
        unsigned char* source = buffer.GetAsCArray();
        is.ReadCompressed(source, byte_count);
        if (AnimatedBlockCount > 0)
            ConvertAnimatedVBFormat(source, file_flags, dest, InitFlags, vertex_count, params);
        else
            ConvertStaticVBFormat(source, file_flags, dest, InitFlags, vertex_count, params);
    }
    else
        is.ReadCompressed(dest, byte_count);
    VertexBuffer->Unlock();
    VertexBuffer->CompressionParams = params;
}
