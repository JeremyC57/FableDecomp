// CAnimComponentStrikeSpeedMultiplier::TransferBinaryIn(CMemoryDataInputStream& stream) -- read AnimationSpeedMultiplier (one inlined 4-byte float read)
// Leaf: ?TransferBinaryIn@CAnimComponentStrikeSpeedMultiplier@@UAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DBEE0, 108 bytes, thiscall `ret 4`; vtable 0x01255800 slot 6.
// NF562 (2026-12-01, NF554 slot-named row): was the non-virtual ?TransferBinaryIn@CAnimComponentStrikeSpeedMultiplier@@QAEXAAVCDataInputStream@@@Z on
//   row-local CDataInputStream / component models; now the virtual override of engine/CAnimComponentStrikeSpeedMultiplier.h on the retail
//   stream headers (FABLE_RETAIL_CDATAINPUTSTREAM / CMEMORYDATAINPUTSTREAM: the inline ReadFloat). Self = the slot label, Ego_r.pdb / FableWin.pdb.
//   NF542-2: Ego_r 0x0063B870 (98 bytes, `ret 4` twice) inlines the same chunk read and calls only ReadWithSrcChunkOverflow, as retail
//   (0x00993CA0); FableWin 0x01F9CFE0 calls ?ReadFloat@CDataInputStream@@QAEMXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CAnimationEntry.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"

void CAnimComponentStrikeSpeedMultiplier::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    AnimationSpeedMultiplier = stream.ReadFloat();
}
