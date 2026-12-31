// Leaf: ?LoadBinary@CBaseBlock@N3DPrimitive@@QAEXAAVCMemoryDataInputStream@@@Z
// CBaseBlock::LoadBinary(CMemoryDataInputStream* stream) -- read the base mesh block: two words, the strip flag, the change-flags byte and the degenerate-triangles flag
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A8E8A0, 452 bytes; `ret 4`. Callee: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Layout: Ego_r.pdb CBaseBlock (12 bytes), as in the landed siblings CBaseBlock::SaveBinary 0x00A8E6C0 and
//         CStaticBlock::LoadBinary 0x00A8EA70: PrimitiveCount +0, StartIndex +4, IsStrip +8, DegenerateTriangles +9, ChangeFlags +0xA.
// CBaseBlock::LoadBinary(CMemoryDataInputStream& is): the stream's Read functions are the shared header's.
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CBASEBLOCK_LOADBINARY_ONE
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/N3DPrimitive_CStaticBlock.h"

void N3DPrimitive::CBaseBlock::LoadBinary(CMemoryDataInputStream& is)
{
    PrimitiveCount = is.ReadULONG();
    StartIndex = is.ReadULONG();
    IsStrip = is.ReadEBOOL();
    ChangeFlags = is.ReadUBYTE();
    DegenerateTriangles = is.ReadEBOOL();
}
