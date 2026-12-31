// Leaf: ?LoadBinary@CAnimatedBlock@N3DPrimitive@@QAEXAAVCMemoryDataInputStream@@@Z
// CAnimatedBlock::LoadBinary(CMemoryDataInputStream* stream) -- read the skinned mesh block: the base block, the vertex count, bones per vertex, the paletted flag, the group count and the raw group bytes
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A8EB10, 463 bytes; `ret 4`. Callees: CBaseBlock::LoadBinary @ 0x00A8E8A0,
//          CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Layout: Ego_r.pdb CAnimatedBlock, as in the landed CAnimatedBlock::SaveBinary 0x00A8E770: 12-byte base block,
//         BoneConstantsFixupOffset +0x0C, VertexCount +0x10, BonesPerVertex +0x14 (ushort), PalettedFlag +0x16,
//         GroupCount +0x17, Groups[18] +0x18.
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CBASEBLOCK_LOADBINARY_ONE
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADBINARY_PASS27
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/C3DPrimitive2.h"

void N3DPrimitive::CAnimatedBlock::LoadBinary(CMemoryDataInputStream& is)
{
    CBaseBlock::LoadBinary(is);
    VertexCount = is.ReadULONG();
    BonesPerVertex = is.ReadUWORD();
    PalettedFlag = is.ReadEBOOL();
    GroupCount = is.ReadUBYTE();
    is.Read(Groups, GroupCount);
}
