// C3DMeshFileXAnimatedPrimitiveChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- bones per block, bones per vertex, then the super-chunk base
// Leaf: ?WriteToFile@C3DMeshFileXAnimatedPrimitiveChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA4CA0, length 48 bytes.
// Callees: 0x00993EA0 CDataOutputStream::WriteULONG x2, 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile (the base writer, called qualified).
// Header port (wfr3 C13, 2026-12-02): the row-local C3DMeshFileChunk / CChunkedFileChunk / CDataOutputStream stand-ins are replaced by
//   engine/C3DMeshFileXAnimatedPrimitiveChunk.h (FABLE_RETAIL_C3DMESHFILEXANIMATEDPRIMITIVECHUNK: CChunkedFileSuperChunk base, BonesPerBlock
//   +0x2C, BonesPerVertex +0x30, sizeof 0x34, the retail layout the old local model carried) and engine/CDataOutputStream.h, so the base
//   call is the PDB ?WriteToFile@CChunkedFileSuperChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z (Ego_r / FableWin).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEXANIMATEDPRIMITIVECHUNK
#include "engine/CDataOutputStream.h"
#include "engine/C3DMeshFileXAnimatedPrimitiveChunk.h"

void C3DMeshFileXAnimatedPrimitiveChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    out.WriteULONG(BonesPerBlock);
    out.WriteULONG(BonesPerVertex);
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
