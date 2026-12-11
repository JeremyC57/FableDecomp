// Leaf: ?CreateDegenerateTriangleIndexBuffer@C3DPrimitive2@@AAE_NXZ
// Retail: Fable.exe 0x00A90260, 496 bytes.
// Flags: /O2 /Oy /W3
// FableWin 032FC840 and Ego_r 00BD28A0, lib_3d_primitive_2.obj.
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#define FABLE_RETAIL_C3DPRIMITIVE2_UPLOADTOINDEXBUFFER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_C3DPRIMITIVE2_INDEXBUFFER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "engine/EPrimitiveType.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EIndexBufferPool.h"
#define FABLE_RETAIL_C3DPRIMITIVE_INDEXBUFFER_ENUMS_PASS32
#include "engine/CArray.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/C3DVertex2.h"
#include "engine/C3DTriangle2.h"
#include <string.h>
#include "engine/C3DPrimitive2.h"

bool C3DPrimitive2::CreateDegenerateTriangleIndexBuffer()
{
    unsigned long total_indices = IndexBuffer->GetSize() / sizeof(unsigned short);
    CArray<unsigned long> index_counts(StaticBlockCount);
    {
        for (unsigned long c_block = 0; c_block < StaticBlockCount; ++c_block) {
            N3DPrimitive::CStaticBlock& block_info = StaticBlocks[c_block];
            unsigned long count;
            if (c_block + 1 < StaticBlockCount) {
                N3DPrimitive::CStaticBlock& next_block_info = StaticBlocks[c_block + 1];
                count = next_block_info.StartIndex - block_info.StartIndex;
            } else
                count = total_indices - block_info.StartIndex;
            index_counts[c_block] = count;
        }
    }
    unsigned long degenerate_indices = 0;
    {
        for (unsigned long c_block = 0; c_block < StaticBlockCount; ++c_block) {
            N3DPrimitive::CStaticBlock& block_info = StaticBlocks[c_block];
            if (block_info.DegenerateTriangles)
                degenerate_indices += index_counts[c_block];
        }
    }
    boost::scoped_ptr<CIndexBuffer> new_index_buffer;
    if (degenerate_indices > 0) {
        new_index_buffer.reset(new CIndexBuffer);
        unsigned long new_byte_size = degenerate_indices * sizeof(unsigned short);
        if (!InitIndexBuffer(*new_index_buffer, new_byte_size, InitFlags))
            return false;
        const unsigned short* src_indices = (const unsigned short*)IndexBuffer->Lock(0, 0, total_indices * sizeof(unsigned short));
        unsigned short* dest_indices = (unsigned short*)new_index_buffer->Lock(0, 0, new_byte_size);
        unsigned long src_offset = 0;
        unsigned long dest_offset = 0;
        for (unsigned long c_block = 0; c_block < StaticBlockCount; ++c_block) {
            N3DPrimitive::CStaticBlock& block_info = StaticBlocks[c_block];
            unsigned long count = index_counts[c_block];
            if (block_info.DegenerateTriangles) {
                block_info.StartIndex = dest_offset;
                memcpy(dest_indices + dest_offset, src_indices + src_offset, count * sizeof(unsigned short));
                dest_offset += count;
            }
            src_offset += count;
        }
        new_index_buffer->Unlock();
        IndexBuffer->Unlock();
    }
    {
        for (unsigned long c_block = 0; c_block < StaticBlockCount; ++c_block) {
            N3DPrimitive::CStaticBlock& block_info = StaticBlocks[c_block];
            if (!block_info.DegenerateTriangles) {
                block_info.StartIndex = 0;
                block_info.PrimitiveCount = 0;
            }
        }
    }
    IndexBuffer.swap(new_index_buffer);
    new_index_buffer.reset();
    return true;
}
