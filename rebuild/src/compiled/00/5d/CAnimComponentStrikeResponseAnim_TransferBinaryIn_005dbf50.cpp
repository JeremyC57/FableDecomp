// CAnimComponentStrikeResponseAnim::TransferBinaryIn(CMemoryDataInputStream& stream) -- read the response animation name (length, then the string)
// Leaf: ?TransferBinaryIn@CAnimComponentStrikeResponseAnim@@UAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DBF50, 128 bytes, thiscall `ret 4`; vtable 0x01255828 slot 6.
// NF562 (2026-12-01, NF554 slot-named row): was the non-virtual ?TransferBinaryIn@CAnimComponentStrikeResponseAnim@@QAEXAAVCDataInputStream@@@Z on
//   row-local models; now the virtual override of engine/CAnimComponentStrikeResponseAnim.h (FABLE_RETAIL_ANIMCOMPONENT) on the retail
//   stream headers (inline ReadULONG; ReadString 0x00996BE0 out of line). Self = the slot label, Ego_r.pdb / FableWin.pdb.
//   NF542-2: Ego_r 0x0063B930 calls ReadWithSrcChunkOverflow, ReadString, CCharString::operator= in that order, as retail; FableWin
//   0x01F9D160 calls ReadULONG, ReadString, operator=.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READSTRING
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "fable_string.h"
#include "engine/CAnimationEntry.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CAnimComponentStrikeResponseAnim.h"

void CAnimComponentStrikeResponseAnim::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long length = stream.ReadULONG();
    if (length > 0)
        ResponseAnimName = stream.ReadString(length);
}
