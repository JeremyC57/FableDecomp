// C3DAnimFileRootChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read LoopFlag (a byte normalised to bool) and Duration, then the sub-chunks
// Leaf: ?ReadFromFile@C3DAnimFileRootChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A98AF0, length 240 bytes (virtual, slot 7).
// Callees: CDataInputStream::GetPosition (vtable slot 2), CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0,
// CChunkedFileSuperChunk::ReadFromFile @ 0x00AA8830 (the base reader, given the bytes left after the header; called qualified).
// Shape (headerSize named local keeps retail load order): start position, the inline 1-byte ReadEBOOL and 4-byte ReadFloat of the shared
// CDataInputStream model, then the base call with chunkSize - (GetPosition() - start).
// Header port (wfr3 C13, 2026-12-02): the row-local CDataInputStream / CChunkedFileSuperChunk (non-virtual QAE ReadFromFile) / C3DAnimFileRootChunk
//   stand-ins are replaced by engine/C3DAnimFileRootChunk.h (LoopFlag +0x2c, Duration +0x30 over the retail CChunkedFileSuperChunk) and
//   engine/CDataInputStream.h (FABLE_RETAIL_CDATAINPUTSTREAM), so the base call is the PDB virtual
//   ?ReadFromFile@CChunkedFileSuperChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CDataInputStream.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DAnimFileRootChunk.h"

void C3DAnimFileRootChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long start = in.GetPosition();
    LoopFlag = in.ReadEBOOL();
    Duration = in.ReadFloat();
    unsigned long headerSize = in.GetPosition() - start;
    CChunkedFileSuperChunk::ReadFromFile(in, chunkSize - headerSize, loader);
}
