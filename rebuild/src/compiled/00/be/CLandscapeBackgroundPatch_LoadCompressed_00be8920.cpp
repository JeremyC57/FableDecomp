// CLandscapeBackgroundPatch::LoadCompressed(CMemoryDataInputStream& stream, float minz, float maxz) -- read the uncompressed and compressed
// sizes, LZO-decompress the patch data into a temporary buffer and load the patch from a memory stream over it
// Leaf: ?LoadCompressed@CLandscapeBackgroundPatch@@QAE_NAAVCMemoryDataInputStream@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE8920, 365 bytes (`ret 0Ch`).
// Names: self ?LoadCompressed@CLandscapeBackgroundPatch@@QAE_NAAVCMemoryDataInputStream@@MM@Z (Ego_r.pdb 009caa80, FableWin.pdb 02cdf170);
//   parameters and locals from FableWin.pdb (stream, minz, maxz; uncompressed_size, compressed_size, temp_buffer, output_size, sub_stream).
// FableWin debug body 02cdf170 gives the statement order: ReadSLONG x2, CTemporaryBuffer(uncompressed_size + 3,
//   GetMemoryManager()->GetVirtualMemPool(), &GScratchBuffer), output_size = uncompressed_size + 3, lzo1x_decompress_asm_fast(
//   stream.ReadConstData(compressed_size), compressed_size, temp_buffer.GetBuffer(), &output_size, 0), a debug-only assert (absent in
//   retail), CMemoryDataInputStream sub_stream(temp_buffer.GetBuffer(), uncompressed_size), return Load(sub_stream, minz, maxz).
//   The renderer / manager accessors are spelled as the members they return (the landed ClearTextures 0x00BE5C30 shape).
// Callees: ReadWithSrcChunkOverflow 0x00993CA0, SetPositionAssumeWithinSourceChunk 0x00993C10 (inline ReadSLONG / ReadConstData),
//   CTemporaryBuffer ctor 0x00A98860 / dtor 0x00A98910, lzo1x_decompress_asm_fast 0x00C069D0, CMemoryDataInputStream(const void*, unsigned
//   long) 0x00994930, CLandscapeBackgroundPatch::Load 0x00BE7D70, ~CDataStream 0x00993B10; globals NEngineInternal::GPLandscapeRenderer
//   0x01436EA8 (MemoryManager +0x6B0, VirtualMemPool +0x08) and the scratch buffer 0x013CB498.
// CTemporaryBuffer has no shared header: modelled locally as the landed 0x00A9AD80 / 0x00BDE860 rows do (Ego_r.pdb layout, 0x18 bytes),
//   with FableWin's inline ?GetBuffer@CTemporaryBuffer@@QAEPAXXZ. The scratch buffer keeps the landed spelling g_ScratchBuffer (the PDB
//   name is GScratchBuffer: NAME_FIXES.tsv).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_LOAD
#include "engine/CMemoryDataInputStream.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CLandscapeBackgroundPatch.h"

extern "C" int lzo1x_decompress_asm_fast(const unsigned char* src, unsigned long src_len,
                                         unsigned char* dst, unsigned long* dst_len, void* wrkmem);   // 0x00C069D0

class CScratchBuffer;
extern CScratchBuffer g_ScratchBuffer;               // 0x013CB498
struct CTemporaryBuffer {                            // 0x18 bytes (Ego_r.pdb)
    CTemporaryBuffer(unsigned long size, CHandleBasedMemoryPool* pool, CScratchBuffer* scratch);   // 0x00A98860
    virtual ~CTemporaryBuffer();                     // 0x00A98910
    void* GetBuffer() { return Data; }
    void*                   Data;                    // +0x04
    CHandleBasedMemoryPool* MemoryPool;              // +0x08
    long                    MemoryHandle;            // +0x0c
    CScratchBuffer*         ScratchBuffer;           // +0x10
    long                    AllocateType;            // +0x14
};

bool CLandscapeBackgroundPatch::LoadCompressed(CMemoryDataInputStream& stream, float minz, float maxz)
{
    long uncompressed_size = stream.ReadSLONG();
    long compressed_size = stream.ReadSLONG();
    CTemporaryBuffer temp_buffer(uncompressed_size + 3,
                                 NEngineInternal::GPLandscapeRenderer->MemoryManager->VirtualMemPool, &g_ScratchBuffer);
    unsigned long output_size = uncompressed_size + 3;
    lzo1x_decompress_asm_fast(stream.ReadConstData(compressed_size), compressed_size,
                              (unsigned char*)temp_buffer.GetBuffer(), &output_size, 0);
    CMemoryDataInputStream sub_stream(temp_buffer.GetBuffer(), uncompressed_size);
    return Load(sub_stream, minz, maxz);
}
