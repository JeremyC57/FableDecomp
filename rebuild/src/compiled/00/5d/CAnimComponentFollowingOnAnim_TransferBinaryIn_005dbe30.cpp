// CAnimComponentFollowingOnAnim::TransferBinaryIn(CMemoryDataInputStream& stream) -- reads the name of the animation that follows
// Leaf: ?TransferBinaryIn@CAnimComponentFollowingOnAnim@@UAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DBE30, 8 bytes: `add ecx,8 ; jmp 0x0044FC00`; slot 6 of the class table 0x01255788.
// Name: Ego_r.pdb and FableWin.pdb. The row was an allocator's _Cons_val, a label carried over from equal bytes elsewhere.
// Callee: CDefString::TransferBinaryIn @ 0x0044FC00, as in 0x005DBED0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CAnimComponentFollowingOnAnim.h"

void CAnimComponentFollowingOnAnim::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    NextAnimName.TransferBinaryIn(stream);
}
