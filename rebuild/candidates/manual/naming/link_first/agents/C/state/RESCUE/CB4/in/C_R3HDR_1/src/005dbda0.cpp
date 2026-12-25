// CAnimComponentCombatFlourishTargetOffset::TransferBinaryIn(CMemoryDataInputStream&) -- reads the flag byte and the 2D target offset
// Leaf: ?TransferBinaryIn@CAnimComponentCombatFlourishTargetOffset@@UAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DBDA0, 130 bytes (virtual, `ret 4`).
// Name: Ego_r.pdb 0x0063B690, public virtual. Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) @ 0x00993CA0 (the
//   current chunk is used up), CDataInputStream::Read2DVector() @ 0x00995030 (hidden result pointer).
// Shape: the byte local is homed in the dead argument slot and is read even when the range check fails; the vector is assigned straight from
//   the call, so the copy reads through the returned pointer.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "engine/CAnimComponentCombatFlourishTargetOffset.h"

void CAnimComponentCombatFlourishTargetOffset::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    TargetOffset = stream.ReadEBOOL();
    TargetOffsetVector = stream.Read2DVector();
}
