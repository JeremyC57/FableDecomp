// CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size) -- points the stream at an in-memory buffer as one chunk
// Retail: Fable.exe @ 0x00994570, 31 bytes, `ret 8`; Ego_r.pdb ?OpenMemorySource@CMemoryDataInputStream@@QAEXPBXK@Z. Resets the
// stream position (+0x04) and chunk stream position (+0x10) to 0, sets the current source pointer (+0x0c) and StreamSource
// (+0x18) to the buffer, and the stream size (+0x08) and chunk bytes remaining (+0x14) to size. Ego_r.pdb CDataInputStream
// names these StreamPos, StreamSize, CurrentSourcePtr, SourceChunkStreamPos, SourceChunkBytesRemaining.
// Layout: engine/CMemoryDataInputStream.h (its retail-only long names for the CDataInputStream base members).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00589402/respell/00994570 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?OpenMemorySource@CMemoryDataInputStream@@QAEXPBXK@Z
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_MEMORY_SOURCE_PASS33
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"

#include "engine/CMemoryDataInputStream.h"

void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)
{
    StreamPos = 0;
    SourceChunkStreamPos = 0;
    CurrentSourcePtr = static_cast<const unsigned char*>(source);
    StreamSize = size;
    SourceChunkBytesRemaining = size;
    StreamSource = static_cast<const unsigned char*>(source);
}
