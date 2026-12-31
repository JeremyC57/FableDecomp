// Leaf: ?LoadBinary@CStaticBlock@N3DPrimitive@@QAEXAAVCMemoryDataInputStream@@@Z
// CStaticBlock::LoadBinary(CMemoryDataInputStream* stream) -- load the base block, then the material index (one inlined 4-byte stream read)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A8EA70, 145 bytes; `ret 4`. Callees: CBaseBlock::LoadBinary @ 0x00A8E8A0,
//          CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Layout: Ego_r.pdb CStaticBlock (0x20): the 12-byte CBaseBlock base, texture fix-ups and pointers, MaterialIndex +0x1c.
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CBASEBLOCK_LOADBINARY_ONE
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADBINARY_PASS27
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/N3DPrimitive_CStaticBlock.h"

void N3DPrimitive::CStaticBlock::LoadBinary(CMemoryDataInputStream& is)
{
    CBaseBlock::LoadBinary(is);
    MaterialIndex = is.ReadSLONG();
}
